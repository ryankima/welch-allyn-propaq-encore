import Foundation

/// One recording session the app has received, whoever it belongs to.
struct SessionRecord: Codable, Identifiable {
    /// The PC's session name, e.g. "2026-12-01_22-03-00".
    var id: String
    /// The patient the PC recorded it for (nil = unassigned on the PC).
    var recordedPatient: PatientRef?
    /// The patient it is assigned to now. Starts as recordedPatient's id; changed by review or reassignment.
    var patientID: String?
    /// Whether its readings are currently saved in Apple Health.
    var inHealth = false
    /// Set before any write to Health and cleared only once a removal succeeds, so a write that
    /// stopped partway (phone locked, crash) or a re-export still counts as "may have readings in
    /// Health" and is removed if the session stops belonging there. Optional so older index files decode.
    var mayBeInHealth: Bool?
    /// Reading categories (HealthWriter.Category raw values) that may have been written to
    /// Health. Removal only touches these, so a type the user never allowed doesn't block it.
    var healthCategories: [String]?
    /// Set when some readings were left out because their type was turned off in Health: the
    /// allowed categories at that time. A different set later means a write is retried.
    var writtenWithAccess: String?
    var importedAt: Date
    var start: Date?
    var end: Date?
    var heartRate = 0
    var oxygenSaturation = 0
    var bloodPressure = 0
    var skipped = 0
    /// The last problem writing to or removing from Health, if any.
    var lastError: String?

    var readingCount: Int { heartRate + oxygenSaturation + bloodPressure }

    /// Some or all of its readings may be in Apple Health and must be removed if it leaves the owner.
    var hasHealthData: Bool { inHealth || mayBeInHealth == true }
}

/// Every session the app has received, kept on the phone so it can be charted, reviewed and
/// reassigned. The raw export of each session is stored next to the index.
/// Lives in Application Support, protected until the phone's first unlock after boot.
final class SessionStore {
    private struct Index: Codable {
        var ownerID: String?
        var patients: [String: String] = [:]   // id -> latest name
        var sessions: [SessionRecord] = []
    }

    enum IngestResult { case new, updated, unchanged }

    private let dir: URL
    private var index = Index()

    init(directory: URL? = nil) {
        let support = FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask)[0]
        dir = directory ?? support.appendingPathComponent("Sessions", isDirectory: true)
        try? FileManager.default.createDirectory(at: dir, withIntermediateDirectories: true)
        if let data = try? Data(contentsOf: indexURL), let decoded = try? JSONDecoder().decode(Index.self, from: data) {
            index = decoded
        }
    }

    private var indexURL: URL { dir.appendingPathComponent("index.json") }

    private func fileURL(_ id: String) -> URL {
        let safe = id.unicodeScalars.map { CharacterSet.alphanumerics.contains($0) && $0.isASCII || "-_.".unicodeScalars.contains($0) ? Character($0) : "_" }
        return dir.appendingPathComponent(String(safe) + ".json")
    }

    // MARK: Reading

    var ownerID: String? { index.ownerID }

    /// Newest first.
    var sessions: [SessionRecord] {
        index.sessions.sorted { ($0.start ?? $0.importedAt) > ($1.start ?? $1.importedAt) }
    }

    var patients: [PatientRef] {
        index.patients.map { PatientRef(id: $0.key, name: $0.value) }
            .sorted { $0.name.localizedCaseInsensitiveCompare($1.name) == .orderedAscending }
    }

    func patientName(_ id: String?) -> String? {
        guard let id else { return nil }
        return index.patients[id]
    }

    func session(_ id: String) -> SessionRecord? {
        index.sessions.first { $0.id == id }
    }

    func rawExport(_ id: String) -> Data? {
        try? Data(contentsOf: fileURL(id))
    }

    // MARK: Writing

    /// Stores a decoded export. A changed re-export of a known session keeps the current
    /// patient assignment and is marked for re-writing to Health.
    func ingest(data: Data, plan: ImportPlan) -> IngestResult {
        if let p = plan.patient { index.patients[p.id] = p.name }
        let existing = index.sessions.firstIndex { $0.id == plan.session }
        if existing != nil, rawExport(plan.session) == data {
            persist()   // patient names may have changed
            return .unchanged
        }
        try? data.write(to: fileURL(plan.session), options: [.atomic, .completeFileProtectionUntilFirstUserAuthentication])

        var record = existing.map { index.sessions[$0] }
            ?? SessionRecord(id: plan.session, recordedPatient: plan.patient, patientID: plan.patient?.id, importedAt: Date())
        record.recordedPatient = plan.patient
        record.start = plan.span?.lowerBound
        record.end = plan.span?.upperBound
        record.heartRate = plan.quantities.filter { $0.kind == .heartRate }.count
        record.oxygenSaturation = plan.quantities.filter { $0.kind == .oxygenSaturation }.count
        record.bloodPressure = plan.bloodPressures.count
        record.skipped = plan.skipped.count
        // HealthKit's sync identifiers make the re-write update in place. Whatever is
        // already in Health stays tracked, so it is still removed if the session isn't the owner's.
        if record.inHealth { record.mayBeInHealth = true }
        record.inHealth = false
        record.lastError = nil

        if let existing {
            index.sessions[existing] = record
        } else {
            index.sessions.append(record)
        }
        persist()
        return existing == nil ? .new : .updated
    }

    func update(_ id: String, _ change: (inout SessionRecord) -> Void) {
        guard let i = index.sessions.firstIndex(where: { $0.id == id }) else { return }
        change(&index.sessions[i])
        persist()
    }

    func setOwner(_ id: String?) {
        index.ownerID = id
        persist()
    }

    /// Removes the session from the app (its Health data must be removed first).
    func delete(_ id: String) {
        index.sessions.removeAll { $0.id == id }
        try? FileManager.default.removeItem(at: fileURL(id))
        persist()
    }

    private func persist() {
        guard let data = try? JSONEncoder().encode(index) else { return }
        try? data.write(to: indexURL, options: [.atomic, .completeFileProtectionUntilFirstUserAuthentication])
    }
}
