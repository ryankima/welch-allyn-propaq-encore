import Foundation

// The `propaq-healthkit-v1` file written by propaq_monitor/src/health.rs, and the
// validated plan of what to save. Foundation only: no HealthKit types here, so this
// is the part the unit tests cover.

/// The HealthKit types this app writes. Anything else in a file is skipped and
/// reported. It is never handed to HealthKit, which raises an Objective-C exception
/// (a crash, not a thrown error) on an unknown type or unit string.
enum HealthKind: String, CaseIterable {
    case heartRate = "HKQuantityTypeIdentifierHeartRate"
    case oxygenSaturation = "HKQuantityTypeIdentifierOxygenSaturation"
    case systolic = "HKQuantityTypeIdentifierBloodPressureSystolic"
    case diastolic = "HKQuantityTypeIdentifierBloodPressureDiastolic"

    /// The unit string the exporter uses for this type.
    var unit: String {
        switch self {
        case .heartRate: return "count/min"
        case .oxygenSaturation: return "%"
        case .systolic, .diastolic: return "mmHg"
        }
    }

    /// Physiologically plausible values. Anything outside is treated as a decode
    /// error on the PC side, not as a reading.
    var validRange: ClosedRange<Double> {
        switch self {
        case .heartRate: return 20...300
        case .oxygenSaturation: return 0.5...1.0   // HealthKit percent is a 0..1 fraction
        case .systolic: return 40...300
        case .diastolic: return 15...250
        }
    }
}

let bloodPressureCorrelationType = "HKCorrelationTypeIdentifierBloodPressure"

// MARK: - Patients

/// Who a session belongs to, as set in Propaq Monitor on the PC. The id is stable
/// across renames and is what the app matches on.
struct PatientRef: Codable, Hashable, Identifiable {
    var id: String
    var name: String
}

/// The one rule that keeps other people's readings out of your Health data:
/// a session goes to Apple Health only if it is assigned to the patient who owns this phone.
/// Unassigned sessions and other patients' sessions are kept in the app only.
enum HealthPolicy {
    static func belongsInHealth(patientID: String?, owner: String?) -> Bool {
        guard let patientID, let owner, !owner.isEmpty else { return false }
        return patientID == owner
    }
}

// MARK: - File format

struct PropaqExport: Decodable {
    static let supportedFormat = "propaq-healthkit-v1"

    struct SourceDevice: Decodable, Equatable {
        var name: String?
        var manufacturer: String?
        var model: String?
    }

    struct Patient: Decodable {
        var id: String?
        var name: String?
    }

    struct Metadata: Decodable {
        var syncVersion: Int?
        enum CodingKeys: String, CodingKey { case syncVersion = "sync_version" }
    }

    struct Sample: Decodable {
        var type: String
        var unit: String
        var value: Double
        var start: String
        var end: String
        var syncIdentifier: String
        enum CodingKeys: String, CodingKey { case type, unit, value, start, end, syncIdentifier = "sync_identifier" }
    }

    struct Component: Decodable {
        var type: String
        var unit: String
        var value: Double
    }

    struct Correlation: Decodable {
        var type: String
        var start: String
        var end: String
        var syncIdentifier: String
        var meanMmHg: Double?
        var pulse: Double?
        var objects: [Component]
        enum CodingKeys: String, CodingKey {
            case type, start, end, pulse, objects
            case syncIdentifier = "sync_identifier", meanMmHg = "mean_mmHg"
        }
    }

    var format: String
    var session: String
    var sourceDevice: SourceDevice?
    /// null/absent for sessions recorded without a patient (or by older PC versions)
    var patient: Patient?
    var metadata: Metadata?
    var samples: [Sample]?
    var correlations: [Correlation]?

    // Explicit keys, not .convertFromSnakeCase: that strategy turns "mean_mmHg" into
    // "meanMmhg", which silently never matches.
    enum CodingKeys: String, CodingKey {
        case format, session, patient, metadata, samples, correlations
        case sourceDevice = "source_device"
    }

    static func decode(_ data: Data) throws -> PropaqExport {
        let decoder = JSONDecoder()
        let export: PropaqExport
        do {
            export = try decoder.decode(PropaqExport.self, from: data)
        } catch {
            throw ExportError.unreadable(String(describing: error))
        }
        guard export.format == supportedFormat else {
            throw ExportError.unsupportedFormat(export.format)
        }
        return export
    }
}

enum ExportError: LocalizedError, Equatable {
    case unreadable(String)
    case unsupportedFormat(String)

    var errorDescription: String? {
        switch self {
        case .unreadable(let why): return "Not a Propaq export: \(why)"
        case .unsupportedFormat(let f): return "Unsupported export format \"\(f)\". Update the app."
        }
    }
}

// MARK: - Validated plan

struct PlannedQuantity: Equatable {
    var kind: HealthKind
    var value: Double
    var start: Date
    var end: Date
    var syncIdentifier: String
}

struct PlannedBloodPressure: Equatable {
    var systolic: Double
    var diastolic: Double
    var start: Date
    var end: Date
    var syncIdentifier: String
    var meanMmHg: Double?
    var pulse: Double?
}

struct ImportPlan {
    var session: String
    var syncVersion: Int
    var device: PropaqExport.SourceDevice
    var patient: PatientRef?
    var quantities: [PlannedQuantity] = []
    var bloodPressures: [PlannedBloodPressure] = []
    /// Records that were left out, with the reason.
    var skipped: [String] = []

    /// The key the import ledger stores. It includes the version, so a future
    /// exporter that bumps sync_version re-imports and HealthKit replaces the old samples.
    func ledgerKey(_ syncIdentifier: String) -> String { "\(syncIdentifier)@\(syncVersion)" }

    var allLedgerKeys: [String] {
        quantities.map { ledgerKey($0.syncIdentifier) } + bloodPressures.map { ledgerKey($0.syncIdentifier) }
    }

    var isEmpty: Bool { quantities.isEmpty && bloodPressures.isEmpty }

    /// First and last reading time, for listing and charting.
    var span: ClosedRange<Date>? {
        let times = quantities.flatMap { [$0.start, $0.end] } + bloodPressures.flatMap { [$0.start, $0.end] }
        guard let lo = times.min(), let hi = times.max() else { return nil }
        return lo...hi
    }

    init(session: String, syncVersion: Int, device: PropaqExport.SourceDevice) {
        self.session = session
        self.syncVersion = syncVersion
        self.device = device
    }

    init(_ export: PropaqExport) {
        self.init(
            session: export.session,
            syncVersion: max(1, export.metadata?.syncVersion ?? 1),
            device: export.sourceDevice ?? .init(name: "Propaq Encore", manufacturer: "Welch Allyn", model: "Propaq Encore")
        )
        if let id = export.patient?.id?.trimmingCharacters(in: .whitespaces), !id.isEmpty {
            let name = export.patient?.name?.trimmingCharacters(in: .whitespaces) ?? ""
            patient = PatientRef(id: id, name: name.isEmpty ? "Unnamed" : name)
        }

        for s in export.samples ?? [] {
            let label = "\(shortName(s.type)) \(s.start)"
            guard let kind = HealthKind(rawValue: s.type), kind == .heartRate || kind == .oxygenSaturation else {
                skipped.append("\(label): unsupported sample type"); continue
            }
            guard s.unit == kind.unit else { skipped.append("\(label): unit \(s.unit), expected \(kind.unit)"); continue }
            guard kind.validRange.contains(s.value) else { skipped.append("\(label): value \(s.value) out of range"); continue }
            guard let span = interval(s.start, s.end) else { skipped.append("\(label): bad timestamps"); continue }
            guard !s.syncIdentifier.isEmpty else { skipped.append("\(label): no sync identifier"); continue }
            quantities.append(.init(kind: kind, value: s.value, start: span.start, end: span.end, syncIdentifier: s.syncIdentifier))
        }

        for c in export.correlations ?? [] {
            let label = "BP \(c.start)"
            guard c.type == bloodPressureCorrelationType else { skipped.append("\(label): unsupported correlation \(c.type)"); continue }
            func component(_ kind: HealthKind) -> Double? {
                let matches = c.objects.filter { $0.type == kind.rawValue }
                guard matches.count == 1, let m = matches.first, m.unit == kind.unit, kind.validRange.contains(m.value) else { return nil }
                return m.value
            }
            guard let sys = component(.systolic), let dia = component(.diastolic) else {
                skipped.append("\(label): systolic/diastolic missing or out of range"); continue
            }
            guard sys > dia else { skipped.append("\(label): systolic \(sys) not above diastolic \(dia)"); continue }
            guard let span = interval(c.start, c.end) else { skipped.append("\(label): bad timestamps"); continue }
            guard !c.syncIdentifier.isEmpty else { skipped.append("\(label): no sync identifier"); continue }
            bloodPressures.append(.init(systolic: sys, diastolic: dia, start: span.start, end: span.end,
                                        syncIdentifier: c.syncIdentifier, meanMmHg: c.meanMmHg, pulse: c.pulse))
        }
    }

    private func interval(_ a: String, _ b: String) -> (start: Date, end: Date)? {
        guard let start = RFC3339.parse(a), let end = RFC3339.parse(b), end >= start else { return nil }
        return (start: start, end: end)
    }

    private func shortName(_ type: String) -> String {
        type.replacingOccurrences(of: "HKQuantityTypeIdentifier", with: "")
    }
}

// MARK: - Dates

/// RFC 3339 timestamps as chrono writes them: an offset or Z, and 0 to 9 fractional
/// digits. ISO8601DateFormatter only reads up to 3 fractional digits on some OS
/// versions, so the fraction is split off and added back by hand.
enum RFC3339 {
    private static let formatter: ISO8601DateFormatter = {
        let f = ISO8601DateFormatter()
        f.formatOptions = [.withInternetDateTime]
        return f
    }()

    static func parse(_ text: String) -> Date? {
        var base = text
        var fraction = 0.0
        if let dot = text.firstIndex(of: ".") {
            var end = text.index(after: dot)
            while end < text.endIndex, let c = text[end].asciiValue, (48...57).contains(c) {
                end = text.index(after: end)
            }
            guard end > text.index(after: dot) else { return nil }
            fraction = Double("0" + String(text[dot..<end])) ?? 0
            base = String(text[..<dot]) + String(text[end...])
        }
        return formatter.date(from: base).map { $0.addingTimeInterval(fraction) }
    }
}
