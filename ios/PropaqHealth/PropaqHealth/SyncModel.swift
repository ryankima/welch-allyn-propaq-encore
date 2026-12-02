import Foundation
import SwiftUI

@MainActor
final class SyncModel: ObservableObject {
    enum Trigger { case launch, foreground, manual, retry, background }

    @Published private(set) var access: HealthWriter.Access = .notDetermined
    @Published private(set) var folderName: String?
    @Published private(set) var isSyncing = false
    @Published private(set) var status: String?
    @Published private(set) var lastSync: Date?
    @Published private(set) var downloading: [String] = []
    @Published private(set) var history: [ImportLedger.Entry] = []

    private let writer = HealthWriter()
    private let ledger = ImportLedger()
    private var retriesLeft = 0

    init() {
        history = ledger.history
        folderName = OutboxFolder.resolve()?.lastPathComponent
        access = writer.access()
    }

    var hasFolder: Bool { folderName != nil }

    // MARK: Health access

    func requestAccess() async {
        do {
            try await writer.requestAccess()
        } catch {
            status = "Health permission request failed: \(error.localizedDescription)"
        }
        access = writer.access()
    }

    // MARK: Folder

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
        downloading = []
    }

    func resetLedger() {
        ledger.reset()
        history = []
        status = "Import history cleared. The next sync offers every file to Health again (no duplicates are created)."
    }

    // MARK: Sync

    /// Imports every new reading from the outbox folder.
    func sync(_ trigger: Trigger) async {
        guard !isSyncing else { return }
        access = writer.access()
        guard access != .unavailable else { status = "Health isn't available on this device."; return }
        guard let folder = OutboxFolder.resolve() else { return }
        if access == .notDetermined {
            // never pop the permission sheet from the background
            guard trigger != .background else { return }
            await requestAccess()
        }
        guard access == .authorized || access == .partial else {
            status = "Allow Health access first (Settings > Health > Data Access & Devices > Propaq Health)."
            return
        }

        isSyncing = true
        defer { isSyncing = false }
        if trigger != .retry { retriesLeft = 12 }

        let scan = await Task.detached(priority: .userInitiated) { OutboxScanner.scan(folder: folder) }.value
        var summary = Summary()
        summary.errors += scan.errors
        for file in scan.files {
            if let stop = await importFile(name: file.name, data: file.data, into: &summary) {
                summary.errors.append(stop)
                break
            }
        }
        downloading = scan.downloading
        lastSync = Date()
        status = summary.text(downloading: scan.downloading.count)

        // iCloud downloads finish in the background; look again shortly while the app is open
        if !scan.downloading.isEmpty, trigger != .background, retriesLeft > 0 {
            retriesLeft -= 1
            Task {
                try? await Task.sleep(nanoseconds: 5_000_000_000)
                await self.sync(.retry)
            }
        }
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
        for url in urls {
            let result = await Task.detached(priority: .userInitiated) { OutboxScanner.read(file: url) }.value
            switch result {
            case .success(let data):
                if let stop = await importFile(name: url.lastPathComponent, data: data, into: &summary) {
                    summary.errors.append(stop)
                }
            case .failure(let e):
                summary.errors.append("\(url.lastPathComponent): \(e.localizedDescription)")
            }
        }
        status = summary.text(downloading: 0)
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

    /// Returns a message if importing has to stop (locked phone, access revoked).
    private func importFile(name: String, data: Data, into summary: inout Summary) async -> String? {
        let plan: ImportPlan
        do {
            plan = ImportPlan(try PropaqExport.decode(data))
        } catch {
            summary.errors.append("\(name): \(error.localizedDescription)")
            return nil
        }

        let new = plan.allLedgerKeys.filter { !ledger.keys.contains($0) }
        guard !new.isEmpty else { return nil }   // already in Health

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
        return outcome.stoppedEarly
    }
}
