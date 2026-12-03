import Foundation
import HealthKit

/// Turns an ImportPlan into HealthKit samples and saves them.
///
/// Every sample carries HKMetadataKeySyncIdentifier + HKMetadataKeySyncVersion from
/// the export, so saving the same reading twice updates it instead of duplicating it,
/// and the PropaqSession metadata key, so a session can be taken out of Health again.
final class HealthWriter {
    enum Access: Equatable {
        case unavailable      // iPad without Health, or a restricted device
        case notDetermined    // never asked
        case authorized
        case partial          // some types allowed
        case denied
    }

    /// A kind of reading as the user sees it. Blood pressure needs both of its component types.
    enum Category: String, CaseIterable {
        case heartRate, oxygenSaturation, bloodPressure

        var label: String {
            switch self {
            case .heartRate: return "heart rate"
            case .oxygenSaturation: return "SpO₂"
            case .bloodPressure: return "blood pressure"
            }
        }

        var kinds: [HealthKind] {
            switch self {
            case .heartRate: return [.heartRate]
            case .oxygenSaturation: return [.oxygenSaturation]
            case .bloodPressure: return [.systolic, .diastolic]
            }
        }
    }

    struct Outcome {
        var savedKeys: [String] = []
        var heartRate = 0
        var oxygenSaturation = 0
        var bloodPressure = 0
        var failures: [String] = []
        /// Readings left out because the user turned their type off in Health, per category.
        var notAllowed: [Category: Int] = [:]
        /// The phone was locked (Health data is encrypted then), or access was revoked.
        /// The rest is left for the next sync.
        var stoppedEarly: String?

        var savedCount: Int { heartRate + oxygenSaturation + bloodPressure }

        var notAllowedText: String? {
            guard !notAllowed.isEmpty else { return nil }
            let parts = Category.allCases.compactMap { c in notAllowed[c].map { "\($0) \(c.label)" } }
            return "Not saved, turned off in Health: " + parts.joined(separator: ", ") + "."
        }
    }
    private struct Pending { let key: String; let object: HKObject; let category: Category }

    private let store = HKHealthStore()

    static var isAvailable: Bool { HKHealthStore.isHealthDataAvailable() }

    private static func quantityType(_ kind: HealthKind) -> HKQuantityType {
        switch kind {
        case .heartRate: return HKQuantityType(.heartRate)
        case .oxygenSaturation: return HKQuantityType(.oxygenSaturation)
        case .systolic: return HKQuantityType(.bloodPressureSystolic)
        case .diastolic: return HKQuantityType(.bloodPressureDiastolic)
        }
    }

    private static func unit(_ kind: HealthKind) -> HKUnit {
        switch kind {
        case .heartRate: return HKUnit.count().unitDivided(by: .minute())
        case .oxygenSaturation: return .percent()
        case .systolic, .diastolic: return .millimeterOfMercury()
        }
    }

    /// Blood pressure is shared through its two component types; HealthKit does not
    /// accept the correlation type itself in an authorization request.
    private static var shareTypes: Set<HKSampleType> {
        Set(HealthKind.allCases.map { quantityType($0) as HKSampleType })
    }

    /// The categories present in a session's readings.
    static func categories(in plan: ImportPlan) -> Set<Category> {
        var out = Set<Category>()
        for q in plan.quantities { out.insert(q.kind == .heartRate ? .heartRate : .oxygenSaturation) }
        if !plan.bloodPressures.isEmpty { out.insert(.bloodPressure) }
        return out
    }

    // MARK: Authorization

    private func canShare(_ kind: HealthKind) -> Bool {
        store.authorizationStatus(for: Self.quantityType(kind)) == .sharingAuthorized
    }

    /// The categories the user currently lets this app write.
    func allowedCategories() -> Set<Category> {
        guard Self.isAvailable else { return [] }
        return Set(Category.allCases.filter { $0.kinds.allSatisfy(canShare) })
    }

    func access() -> Access {
        guard Self.isAvailable else { return .unavailable }
        let states = HealthKind.allCases.map { store.authorizationStatus(for: Self.quantityType($0)) }
        if states.allSatisfy({ $0 == .sharingAuthorized }) { return .authorized }
        if states.contains(.notDetermined) { return .notDetermined }
        if states.contains(.sharingAuthorized) { return .partial }
        return .denied
    }

    /// Shows Apple's permission sheet the first time. After that it returns at once
    /// and the user changes access in Settings > Health > Data Access & Devices.
    func requestAccess() async throws {
        guard Self.isAvailable else { return }
        try await store.requestAuthorization(toShare: Self.shareTypes, read: [])
    }

    // MARK: Writing

    static let sessionKey = "PropaqSession"

    /// Saves the plan's readings of the `allowed` categories. The rest are counted in
    /// `notAllowed`: saving a type the user turned off fails, and HealthKit reports that
    /// with the same error as access being off entirely, which would stop the whole write.
    func write(_ plan: ImportPlan, allowed: Set<Category>) async -> Outcome {
        var outcome = Outcome()
        let device = HKDevice(
            name: plan.device.name ?? "Propaq Encore",
            manufacturer: plan.device.manufacturer ?? "Welch Allyn",
            model: plan.device.model ?? "Propaq Encore",
            hardwareVersion: nil, firmwareVersion: nil, softwareVersion: nil,
            localIdentifier: nil, udiDeviceIdentifier: nil
        )

        func metadata(_ syncIdentifier: String) -> [String: Any] {
            [
                HKMetadataKeySyncIdentifier: syncIdentifier,
                HKMetadataKeySyncVersion: NSNumber(value: plan.syncVersion),
                HKMetadataKeyWasUserEntered: NSNumber(value: false),
                Self.sessionKey: plan.session,
            ]
        }

        func sample(_ kind: HealthKind, _ value: Double, _ start: Date, _ end: Date, _ md: [String: Any]) -> HKQuantitySample {
            HKQuantitySample(type: Self.quantityType(kind), quantity: HKQuantity(unit: Self.unit(kind), doubleValue: value),
                             start: start, end: end, device: device, metadata: md)
        }

        var pending: [Pending] = []
        for q in plan.quantities {
            let category: Category = q.kind == .heartRate ? .heartRate : .oxygenSaturation
            guard allowed.contains(category) else { outcome.notAllowed[category, default: 0] += 1; continue }
            let key = plan.ledgerKey(q.syncIdentifier)
            let s = sample(q.kind, q.value, q.start, q.end, metadata(q.syncIdentifier))
            pending.append(Pending(key: key, object: s, category: category))
        }
        for bp in plan.bloodPressures {
            guard allowed.contains(.bloodPressure) else { outcome.notAllowed[.bloodPressure, default: 0] += 1; continue }
            let key = plan.ledgerKey(bp.syncIdentifier)
            // components get their own derived sync ids so they are deduplicated too
            let sys = sample(.systolic, bp.systolic, bp.start, bp.end, metadata(bp.syncIdentifier + "/systolic"))
            let dia = sample(.diastolic, bp.diastolic, bp.start, bp.end, metadata(bp.syncIdentifier + "/diastolic"))
            var md = metadata(bp.syncIdentifier)
            if let map = bp.meanMmHg { md["PropaqMeanArterialPressure"] = NSNumber(value: map) }
            if let pulse = bp.pulse { md["PropaqPulse"] = NSNumber(value: pulse) }
            let correlation = HKCorrelation(type: HKCorrelationType(.bloodPressure), start: bp.start, end: bp.end,
                                            objects: [sys, dia], device: device, metadata: md)
            pending.append(Pending(key: key, object: correlation, category: .bloodPressure))
        }

        var index = 0
        while index < pending.count {
            let batch = Array(pending[index..<min(index + 200, pending.count)])
            index += batch.count
            do {
                try await store.save(batch.map(\.object))
                batch.forEach { record($0, in: &outcome) }
            } catch {
                if let stop = Self.fatalReason(error) {
                    outcome.stoppedEarly = stop
                    return outcome
                }
                // one bad object fails the whole batch: retry singly to find it
                for p in batch {
                    do {
                        try await store.save(p.object)
                        record(p, in: &outcome)
                    } catch {
                        if let stop = Self.fatalReason(error) {
                            outcome.stoppedEarly = stop
                            return outcome
                        }
                        outcome.failures.append("\(p.key): \(error.localizedDescription)")
                    }
                }
            }
        }
        return outcome
    }

    /// Removes everything this app saved for a session. HealthKit lets an app delete
    /// only samples it wrote itself, so nothing else in Health can be touched.
    /// `categories` are the ones that may have been written (nil: all). Every category is
    /// tried even if one fails, and the failures are thrown together at the end.
    /// Returns the number of objects deleted.
    @discardableResult
    func deleteSession(_ session: String, categories: Set<Category>? = nil) async throws -> Int {
        let predicate = HKQuery.predicateForObjects(withMetadataKey: Self.sessionKey, allowedValues: [session])
        let wanted = categories ?? Set(Category.allCases)
        var deleted = 0
        var problems: [String] = []
        // the correlation first, then its components (deleting the correlation may not cascade)
        if wanted.contains(.bloodPressure) {
            do {
                deleted += try await deleteObjects(of: HKCorrelationType(.bloodPressure), predicate: predicate)
            } catch {
                if let stop = Self.stopsEverything(error) { throw DeleteError(message: stop, stopsAll: true) }
                // some OS versions refuse correlation deletes; the components below still go
            }
        }
        for category in Category.allCases where wanted.contains(category) {
            for kind in category.kinds {
                do {
                    deleted += try await deleteObjects(of: Self.quantityType(kind), predicate: predicate)
                } catch {
                    if let stop = Self.stopsEverything(error) { throw DeleteError(message: stop, stopsAll: true) }
                    let problem = canShare(kind)
                        ? "\(category.label): \(error.localizedDescription)"
                        : "\(category.label) is turned off in Health, so those readings can't be removed. Turn it back on in Settings › Health › Data Access & Devices › Propaq Health, or delete them in the Health app."
                    if !problems.contains(problem) { problems.append(problem) }
                }
            }
        }
        if !problems.isEmpty { throw DeleteError(message: problems.joined(separator: " ")) }
        return deleted
    }

    private func deleteObjects(of type: HKObjectType, predicate: NSPredicate) async throws -> Int {
        try await withCheckedThrowingContinuation { (cont: CheckedContinuation<Int, Error>) in
            store.deleteObjects(of: type, predicate: predicate) { _, count, error in
                if let error { cont.resume(throwing: error) } else { cont.resume(returning: count) }
            }
        }
    }

    struct DeleteError: LocalizedError {
        let message: String
        /// The phone is locked or Health is unavailable: every other removal fails too.
        var stopsAll = false
        var errorDescription: String? { message }
    }

    private func record(_ p: Pending, in outcome: inout Outcome) {
        outcome.savedKeys.append(p.key)
        switch p.category {
        case .heartRate: outcome.heartRate += 1
        case .oxygenSaturation: outcome.oxygenSaturation += 1
        case .bloodPressure: outcome.bloodPressure += 1
        }
    }

    /// Errors that will fail every other delete too. Authorization errors are per type, so not these.
    private static func stopsEverything(_ error: Error) -> String? {
        guard let hk = error as? HKError else { return nil }
        switch hk.code {
        case .errorDatabaseInaccessible, .errorHealthDataUnavailable: return fatalReason(error)
        default: return nil
        }
    }

    /// Errors that will fail every remaining save too.
    private static func fatalReason(_ error: Error) -> String? {
        guard let hk = error as? HKError else { return nil }
        switch hk.code {
        case .errorDatabaseInaccessible: return "iPhone is locked; Health data can only be written while it is unlocked."
        case .errorAuthorizationDenied, .errorAuthorizationNotDetermined: return "Health access is off for this app."
        case .errorHealthDataUnavailable: return "Health is not available on this device."
        default: return nil
        }
    }
}
