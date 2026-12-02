import Foundation
import SwiftUI

/// App state. A sync pulls from every configured source: your server (the relay) and/or
/// an outbox folder (iCloud Drive or any Files location).
@MainActor
final class SyncModel: ObservableObject {
    enum Trigger { case foreground, manual, retry, background }

    @Published private(set) var access: HealthWriter.Access = .notDetermined
    @Published private(set) var serverURL: String?
    @Published private(set) var folderName: String?
    @Published private(set) var isSyncing = false
    @Published private(set) var status: String?
    @Published private(set) var lastSync: Date?
    @Published private(set) var history: [ImportLedger.Entry] = []

    private let writer = HealthWriter()
    private let ledger = ImportLedger()
    private var retriesLeft = 0

    init() {
        history = ledger.history
        serverURL = RelaySettings.client() != nil ? RelaySettings.url : nil
        folderName = OutboxFolder.resolve()?.lastPathComponent
        access = writer.access()
    }

    var hasServer: Bool { serverURL != nil }
    var hasFolder: Bool { folderName != nil }
    var hasSource: Bool { hasServer || hasFolder }

    // MARK: Health access

    func requestAccess() async {
        do {
            try await writer.requestAccess()
        } catch {
            status = "Health permission request failed: \(error.localizedDescription)"
        }
        access = writer.access()
    }

    // MARK: Sources

    /// Checks the address and token against the server before saving them.
    /// Returns an error message, or nil on success.
    func saveServer(url: String, token: String) async -> String? {
        let client: RelayClient
        do {
            client = try RelayClient(baseURL: url, token: token)
            try await client.ping()
        } catch {
            return error.localizedDescription
        }
        RelaySettings.url = client.base.absoluteString
        RelaySettings.token = client.token
        serverURL = client.base.absoluteString
        Task { await sync(.manual) }
        return nil
    }

    func forgetServer() {
        RelaySettings.clear()
        serverURL = nil
    }

    func setFolder(_ url: URL) {
        do {
            try OutboxFolder.save(url)
            folderName = url.lastPathComponent
            status = nil
            Task { await sync(.manual) }
        } catch {
            status = "Couldn't remember that folder: \(error.localizedDescription)"
        }
    }

    func forgetFolder() {
        OutboxFolder.clear()
        folderName = nil
    }

    func resetLedger() {
        ledger.reset()
        history = []
        status = "Import history cleared. Files still on the server or in the folder are offered to Health again; nothing is duplicated."
    }

    // MARK: Sync

    func sync(_ trigger: Trigger) async {
        guard !isSyncing, hasSource else { return }
        access = writer.access()
        guard access != .unavailable else { status = "Health isn't available on this device."; return }
        if access == .notDetermined {
            guard trigger != .background else { return }   // never prompt from the background
            await requestAccess()
        }
        guard access == .authorized || access == .partial else {
            status = "Allow Health access first (Settings › Health › Data Access & Devices › Propaq Health)."
            return
        }

        isSyncing = true
        defer { isSyncing = false }
        if trigger != .retry { retriesLeft = 12 }

        var summary = Summary()
        var stopped = false
        if let client = RelaySettings.client() {
            stopped = await syncServer(client, into: &summary)
        }
        var downloading: [String] = []
        if !stopped, let folder = OutboxFolder.resolve() {
            let scan = await Task.detached(priority: .userInitiated) { OutboxScanner.scan(folder: folder) }.value
            summary.errors += scan.errors
            downloading = scan.downloading
            for file in scan.files {
                let r = await importFile(name: file.name, data: file.data, into: &summary)
                if case .stop = r { break }
            }
        }
        lastSync = Date()
        status = summary.text(downloading: downloading.count)

        // iCloud downloads finish on their own; look again shortly while the app is open
        if !downloading.isEmpty, trigger != .background, retriesLeft > 0 {
            retriesLeft -= 1
            Task {
                try? await Task.sleep(nanoseconds: 5_000_000_000)
                await self.sync(.retry)
            }
        }
    }

    /// Returns true if importing has to stop (locked phone, access revoked).
    private func syncServer(_ client: RelayClient, into summary: inout Summary) async -> Bool {
        let items: [RelayClient.Item]
        do {
            items = try await client.list()
        } catch {
            summary.errors.append("Server: \(error.localizedDescription)")
            return false
        }
        for item in items where Self.isSafeName(item.name) {
            let data: Data
            do {
                data = try await client.download(item.name)
            } catch {
                summary.errors.append("Server: \(item.name): \(error.localizedDescription)")
                continue
            }
            let result = await importFile(name: item.name, data: data, into: &summary)
            switch result {
            case .complete:
                // everything is in Health: the server copy has done its job
                do { try await client.delete(item.name) } catch {
                    summary.errors.append("Server: couldn't remove \(item.name) (\(error.localizedDescription)); it will be skipped next time.")
                }
            case .incomplete:
                break   // keep it on the server and retry next sync
            case .stop:
                return true
            }
        }
        return false
    }

    private static func isSafeName(_ name: String) -> Bool {
        !name.hasPrefix(".") && name.hasSuffix(".json") && name.count <= 130
            && name.unicodeScalars.allSatisfy { CharacterSet.alphanumerics.contains($0) && $0.isASCII || "._-".unicodeScalars.contains($0) }
    }

    /// Files handed to the app directly (Files picker, AirDrop, "Open in").
    func importFiles(_ urls: [URL]) async {
        if access == .notDetermined { await requestAccess() }
        guard access == .authorized || access == .partial else {
            status = "Allow Health access first."
            return
        }
        isSyncing = true
        defer { isSyncing = false }
        var summary = Summary()
        files: for url in urls {
            let result = await Task.detached(priority: .userInitiated) { OutboxScanner.read(file: url) }.value
            switch result {
            case .success(let data):
                let r = await importFile(name: url.lastPathComponent, data: data, into: &summary)
                if case .stop = r { break files }
            case .failure(let e):
                summary.errors.append("\(url.lastPathComponent): \(e.localizedDescription)")
            }
        }
        status = summary.text(downloading: 0)
    }

    // MARK: Importing one file

    private enum FileResult {
        /// Every reading in the file is in Health (now or from before).
        case complete
        /// Unreadable file, or some readings were refused: keep the file around.
        case incomplete
        /// Stop the whole sync (message already added to the summary).
        case stop
    }

    private struct Summary {
        var files = 0
        var saved = 0
        var errors: [String] = []

        func text(downloading: Int) -> String {
            var parts: [String] = []
            parts.append(saved > 0 ? "Saved \(saved) reading\(saved == 1 ? "" : "s") from \(files) file\(files == 1 ? "" : "s")." : "Up to date.")
            if downloading > 0 { parts.append("\(downloading) file\(downloading == 1 ? "" : "s") still downloading from iCloud.") }
            parts += errors
            return parts.joined(separator: "\n")
        }
    }

    private func importFile(name: String, data: Data, into summary: inout Summary) async -> FileResult {
        let plan: ImportPlan
        do {
            plan = ImportPlan(try PropaqExport.decode(data))
        } catch {
            summary.errors.append("\(name): \(error.localizedDescription)")
            return .incomplete
        }

        let new = plan.allLedgerKeys.filter { !ledger.keys.contains($0) }
        guard !new.isEmpty else { return .complete }   // already in Health

        let outcome = await writer.write(plan, skipping: ledger.keys)
        let entry = ImportLedger.Entry(
            date: Date(), file: name, session: plan.session,
            heartRate: outcome.heartRate, oxygenSaturation: outcome.oxygenSaturation, bloodPressure: outcome.bloodPressure,
            skipped: plan.skipped.count, failed: outcome.failures.count,
            note: (outcome.failures + plan.skipped).first
        )
        ledger.add(keys: outcome.savedKeys, entry: outcome.savedCount > 0 || !outcome.failures.isEmpty ? entry : nil)
        history = ledger.history

        if outcome.savedCount > 0 { summary.files += 1 }
        summary.saved += outcome.savedCount
        if !outcome.failures.isEmpty {
            summary.errors.append("\(name): \(outcome.failures.count) reading(s) were refused by Health.")
        }
        if let stop = outcome.stoppedEarly {
            summary.errors.append(stop)
            return .stop
        }
        // skipped (invalid) records never become valid, so they don't hold the file back
        return outcome.failures.isEmpty ? .complete : .incomplete
    }
}
