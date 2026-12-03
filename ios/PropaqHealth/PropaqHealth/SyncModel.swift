import Foundation
import SwiftUI

/// App state.
///
/// A sync has two steps:
/// 1. Ingest: new exports from the server and/or folder are stored on the phone.
///    Each server copy is deleted once it is stored.
/// 2. Reconcile: Apple Health is brought in line with HealthPolicy. Sessions of the
///    phone's owner are written; any other session that is in Health (after a
///    reassignment or an owner change) is removed from it.
@MainActor
final class SyncModel: ObservableObject {
    enum Trigger { case foreground, manual, retry, background }

    @Published private(set) var access: HealthWriter.Access = .notDetermined
    @Published private(set) var serverURL: String?
    @Published private(set) var folderName: String?
    @Published private(set) var isSyncing = false
    @Published private(set) var status: String?
    @Published private(set) var lastSync: Date?

    @Published private(set) var sessions: [SessionRecord] = []
    @Published private(set) var patients: [PatientRef] = []
    @Published private(set) var ownerID: String?

    private let writer = HealthWriter()
    private let store = SessionStore()
    private var plans: [String: ImportPlan] = [:]
    private var retriesLeft = 0

    init() {
        serverURL = RelaySettings.client() != nil ? RelaySettings.url : nil
        folderName = OutboxFolder.resolve()?.lastPathComponent
        access = writer.access()
        refresh()
    }

    private func refresh() {
        sessions = store.sessions
        patients = store.patients
        ownerID = store.ownerID
    }

    var hasServer: Bool { serverURL != nil }
    var hasFolder: Bool { folderName != nil }
    var hasSource: Bool { hasServer || hasFolder }
    var reviewQueue: [SessionRecord] { sessions.filter { $0.patientID == nil } }

    func patientName(_ id: String?) -> String {
        guard let id else { return "Unassigned" }
        return store.patientName(id) ?? "Unknown patient"
    }

    func sessions(of patientID: String) -> [SessionRecord] {
        sessions.filter { $0.patientID == patientID }
    }

    /// The decoded readings of a session, cached.
    func plan(_ id: String) -> ImportPlan? {
        if let p = plans[id] { return p }
        guard let data = store.rawExport(id), let export = try? PropaqExport.decode(data) else { return nil }
        let p = ImportPlan(export)
        plans[id] = p
        return p
    }

    func belongsInHealth(_ s: SessionRecord) -> Bool {
        HealthPolicy.belongsInHealth(patientID: s.patientID, owner: ownerID)
    }

    // MARK: Health access

    func requestAccess() async {
        do {
            try await writer.requestAccess()
        } catch {
            status = "Health permission request failed: \(error.localizedDescription)"
        }
        access = writer.access()
    }

    // MARK: Patients and review

    /// Sessions currently in Health that would be removed if `id` became the owner.
    func sessionsLeavingHealth(ifOwnerBecomes id: String?) -> Int {
        sessions.filter { $0.hasHealthData && !HealthPolicy.belongsInHealth(patientID: $0.patientID, owner: id) }.count
    }

    func setOwner(_ id: String?) async {
        store.setOwner(id)
        refresh()
        await reconcileNow()
    }

    func assign(_ sessionID: String, to patientID: String?) async {
        store.update(sessionID) { $0.patientID = patientID }
        refresh()
        await reconcileNow()
    }

    /// Removes the session from Health (if it is there) and from the app.
    func discard(_ sessionID: String) async {
        // never while a sync might be writing this session to Health
        await waitUntilIdle()
        isSyncing = true
        defer { isSyncing = false }
        if let s = store.session(sessionID), s.hasHealthData {
            do {
                try await writer.deleteSession(sessionID, categories: Self.categories(s))
            } catch {
                status = "Couldn't remove it from Health: \(error.localizedDescription). Nothing was deleted."
                return
            }
        }
        store.delete(sessionID)
        plans[sessionID] = nil
        refresh()
    }

    /// Waits for a running sync to finish. Skipping instead would leave a reassignment or
    /// owner change unapplied to Health until the next sync.
    private func waitUntilIdle() async {
        while isSyncing {
            try? await Task.sleep(nanoseconds: 100_000_000)
        }
    }

    private func reconcileNow() async {
        await waitUntilIdle()
        isSyncing = true
        defer { isSyncing = false }
        var summary = Summary()
        await reconcile(into: &summary)
        status = summary.text(downloading: 0)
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

    // MARK: Sync

    func sync(_ trigger: Trigger) async {
        guard !isSyncing else { return }
        access = writer.access()
        if access == .notDetermined, trigger != .background {
            await requestAccess()   // never prompt from the background
        }

        isSyncing = true
        defer { isSyncing = false }
        if trigger != .retry { retriesLeft = 12 }

        var summary = Summary()
        if let client = RelaySettings.client() {
            await ingestServer(client, into: &summary)
        }
        var downloading: [String] = []
        if let folder = OutboxFolder.resolve() {
            let scan = await Task.detached(priority: .userInitiated) { OutboxScanner.scan(folder: folder) }.value
            summary.errors += scan.errors
            downloading = scan.downloading
            for file in scan.files {
                _ = ingest(name: file.name, data: file.data, into: &summary)
            }
        }
        await reconcile(into: &summary)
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

    /// Files handed to the app directly (Files picker, AirDrop, "Open in").
    func importFiles(_ urls: [URL]) async {
        guard !isSyncing else { return }
        isSyncing = true
        defer { isSyncing = false }
        var summary = Summary()
        for url in urls {
            let result = await Task.detached(priority: .userInitiated) { OutboxScanner.read(file: url) }.value
            switch result {
            case .success(let data): _ = ingest(name: url.lastPathComponent, data: data, into: &summary)
            case .failure(let e): summary.errors.append("\(url.lastPathComponent): \(e.localizedDescription)")
            }
        }
        await reconcile(into: &summary)
        status = summary.text(downloading: 0)
    }

    private func ingestServer(_ client: RelayClient, into summary: inout Summary) async {
        let items: [RelayClient.Item]
        do {
            items = try await client.list()
        } catch {
            summary.errors.append("Server: \(error.localizedDescription)")
            return
        }
        for item in items where Self.isSafeName(item.name) {
            let data: Data
            do {
                data = try await client.download(item.name)
            } catch {
                summary.errors.append("Server: \(item.name): \(error.localizedDescription)")
                continue
            }
            // Stored on the phone now (or unreadable and reported), so the server copy has done its job.
            // An unreadable file stays on the server for a newer app version.
            guard ingest(name: item.name, data: data, into: &summary) else { continue }
            do {
                try await client.delete(item.name)
            } catch {
                summary.errors.append("Server: couldn't remove \(item.name) (\(error.localizedDescription)).")
            }
        }
    }

    private static func isSafeName(_ name: String) -> Bool {
        !name.hasPrefix(".") && name.hasSuffix(".json") && name.count <= 130
            && name.unicodeScalars.allSatisfy { CharacterSet.alphanumerics.contains($0) && $0.isASCII || "._-".unicodeScalars.contains($0) }
    }

    /// Stores one export on the phone. Returns false if it couldn't be read.
    private func ingest(name: String, data: Data, into summary: inout Summary) -> Bool {
        let plan: ImportPlan
        do {
            plan = ImportPlan(try PropaqExport.decode(data))
        } catch {
            summary.errors.append("\(name): \(error.localizedDescription)")
            return false
        }
        switch store.ingest(data: data, plan: plan) {
        case .new:
            summary.received += 1
            if plan.patient == nil { summary.needReview += 1 }
        case .updated:
            summary.received += 1
        case .unchanged:
            break
        }
        plans[plan.session] = plan
        refresh()
        return true
    }

    /// Makes Health match HealthPolicy for every session.
    private func reconcile(into summary: inout Summary) async {
        access = writer.access()
        let canWrite = access == .authorized || access == .partial
        let allowed = writer.allowedCategories()
        let signature = allowed.map(\.rawValue).sorted().joined(separator: ",")
        var leftOut = false
        for listed in store.sessions {
            // re-read: an earlier await may have let the user reassign or delete it
            guard let s = store.session(listed.id) else { continue }
            let should = belongsInHealth(s)
            // written, but with some types turned off: try again once access is different
            let accessChanged = s.writtenWithAccess.map { $0 != signature } ?? false
            if should && (!s.inHealth || accessChanged) {
                guard canWrite else {
                    summary.errors.append("Allow Health access (Settings › Health › Data Access & Devices › Propaq Health) to save \(patientName(s.patientID))'s readings.")
                    break
                }
                guard let sessionPlan = self.plan(s.id) else { continue }
                // recorded before writing, so a write that stops partway is still removable
                let writing = HealthWriter.categories(in: sessionPlan).intersection(allowed).map(\.rawValue)
                store.update(s.id) {
                    $0.mayBeInHealth = true
                    $0.healthCategories = Array(Set(($0.healthCategories ?? []) + writing)).sorted()
                }
                let outcome = await writer.write(sessionPlan, allowed: allowed)
                summary.saved += outcome.savedCount
                let complete = outcome.failures.isEmpty && outcome.stoppedEarly == nil
                store.update(s.id) {
                    $0.inHealth = complete
                    $0.writtenWithAccess = complete && !outcome.notAllowed.isEmpty ? signature : nil
                    $0.lastError = outcome.stoppedEarly ?? outcome.failures.first ?? outcome.notAllowedText
                }
                if !outcome.notAllowed.isEmpty { leftOut = true }
                if !outcome.failures.isEmpty {
                    summary.errors.append("\(s.id): \(outcome.failures.count) reading(s) were refused by Health.")
                }
                if let stop = outcome.stoppedEarly {
                    summary.errors.append(stop)
                    break
                }
            } else if !should && s.hasHealthData {
                do {
                    try await writer.deleteSession(s.id, categories: Self.categories(s))
                    summary.removed += 1
                    store.update(s.id) {
                        $0.inHealth = false; $0.mayBeInHealth = nil
                        $0.healthCategories = nil; $0.writtenWithAccess = nil; $0.lastError = nil
                    }
                } catch {
                    store.update(s.id) { $0.lastError = "Couldn't remove from Health: \(error.localizedDescription)" }
                    summary.errors.append("\(s.id): couldn't remove from Health (\(error.localizedDescription)).")
                    // a type turned off only blocks this session; a locked phone blocks them all
                    if (error as? HealthWriter.DeleteError)?.stopsAll ?? true { break }
                }
            }
        }
        if leftOut {
            summary.errors.append("Some readings weren't saved because their type is turned off in Settings › Health › Data Access & Devices › Propaq Health. They're saved once you turn it on.")
        }
        refresh()
    }

    /// The categories of a session that may be in Health (nil: unknown, so all).
    private static func categories(_ s: SessionRecord) -> Set<HealthWriter.Category>? {
        s.healthCategories.map { Set($0.compactMap(HealthWriter.Category.init(rawValue:))) }
    }

    private struct Summary {
        var received = 0
        var needReview = 0
        var saved = 0
        var removed = 0
        var errors: [String] = []

        func text(downloading: Int) -> String {
            var parts: [String] = []
            if received > 0 { parts.append("Received \(received) session\(received == 1 ? "" : "s").") }
            if needReview > 0 { parts.append("\(needReview) need\(needReview == 1 ? "s" : "") a patient (see Review).") }
            if saved > 0 { parts.append("Saved \(saved) reading\(saved == 1 ? "" : "s") to Health.") }
            if removed > 0 { parts.append("Removed \(removed) session\(removed == 1 ? "" : "s") from Health.") }
            if downloading > 0 { parts.append("\(downloading) file\(downloading == 1 ? "" : "s") still downloading from iCloud.") }
            if parts.isEmpty && errors.isEmpty { parts.append("Up to date.") }
            return (parts + errors).joined(separator: "\n")
        }
    }
}
