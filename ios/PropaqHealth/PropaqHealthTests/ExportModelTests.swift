import XCTest
@testable import PropaqHealth

/// sample_export.json is produced by the PC exporter itself
/// (propaq_monitor: `UPDATE_IOS_FIXTURE=1 cargo test`), and the Rust test fails if the
/// two drift apart, so these tests check the real wire format.
final class ExportModelTests: XCTestCase {
    private func fixture() throws -> Data {
        if let url = Bundle(for: Self.self).url(forResource: "sample_export", withExtension: "json") {
            return try Data(contentsOf: url)
        }
        // outside the Xcode test bundle (e.g. the Linux check): next to this file
        let here = URL(fileURLWithPath: #filePath).deletingLastPathComponent()
        return try Data(contentsOf: here.appendingPathComponent("sample_export.json"))
    }

    private func date(_ s: String) -> Date { RFC3339.parse(s)! }

    func testDecodesExporterOutput() throws {
        let plan = ImportPlan(try PropaqExport.decode(fixture()))

        XCTAssertEqual(plan.session, "2026-12-01_22-03-00")
        XCTAssertEqual(plan.patient, PatientRef(id: "3f1c2a9e-5b7d-4e2a-9c1b-0d8e6f4a2b17", name: "Test Patient"))
        XCTAssertEqual(plan.syncVersion, 1)
        XCTAssertEqual(plan.device.manufacturer, "Welch Allyn")
        XCTAssertEqual(plan.skipped, [])

        let hr = plan.quantities.filter { $0.kind == .heartRate }
        XCTAssertEqual(hr.map(\.value), [63, 70])
        XCTAssertEqual(hr[0].start, date("2026-12-02T06:03:10Z"))
        XCTAssertEqual(hr[0].end, date("2026-12-02T06:03:40Z"))
        XCTAssertEqual(hr[0].syncIdentifier, "851f6232-de52-5366-ba57-1923e6e6c701")

        let spo2 = plan.quantities.filter { $0.kind == .oxygenSaturation }
        XCTAssertEqual(spo2.map(\.value), [0.96])

        XCTAssertEqual(plan.bloodPressures.count, 1)
        let bp = plan.bloodPressures[0]
        XCTAssertEqual(bp.systolic, 135)
        XCTAssertEqual(bp.diastolic, 87)
        XCTAssertEqual(bp.meanMmHg, 105)
        XCTAssertEqual(bp.pulse, 62)
        XCTAssertEqual(bp.start.timeIntervalSince(date("2026-12-02T06:03:31Z")), 0.8, accuracy: 1e-6)

        XCTAssertEqual(Set(plan.allLedgerKeys).count, 4)
        XCTAssertTrue(plan.allLedgerKeys.allSatisfy { $0.hasSuffix("@1") })
    }

    func testFractionalSeconds() {
        XCTAssertEqual(date("2026-12-01T22:03:31.123456789-08:00").timeIntervalSince(date("2026-12-02T06:03:31Z")),
                       0.123456789, accuracy: 1e-6)
        XCTAssertEqual(date("2026-12-02T06:03:31.5Z").timeIntervalSince(date("2026-12-02T06:03:31Z")), 0.5, accuracy: 1e-9)
        XCTAssertNil(RFC3339.parse("2026-12-02T06:03:31.Z"))
        XCTAssertNil(RFC3339.parse("yesterday"))
    }

    func testRejectsOtherFormats() {
        let other = #"{"format":"something-else","session":"x","samples":[],"correlations":[]}"#
        XCTAssertThrowsError(try PropaqExport.decode(Data(other.utf8))) { error in
            XCTAssertEqual(error as? ExportError, .unsupportedFormat("something-else"))
        }
        XCTAssertThrowsError(try PropaqExport.decode(Data("not json".utf8)))
    }

    func testSkipsBadRecordsButKeepsGoodOnes() throws {
        let json = #"""
        {"format":"propaq-healthkit-v1","session":"s","metadata":{"sync_version":2},
         "samples":[
          {"type":"HKQuantityTypeIdentifierHeartRate","unit":"count/min","value":72,"start":"2026-12-01T10:00:00Z","end":"2026-12-01T10:00:30Z","sync_identifier":"a"},
          {"type":"HKQuantityTypeIdentifierHeartRate","unit":"count/min","value":900,"start":"2026-12-01T10:01:00Z","end":"2026-12-01T10:01:30Z","sync_identifier":"b"},
          {"type":"HKQuantityTypeIdentifierOxygenSaturation","unit":"%","value":97,"start":"2026-12-01T10:00:00Z","end":"2026-12-01T10:00:30Z","sync_identifier":"c"},
          {"type":"HKQuantityTypeIdentifierBodyTemperature","unit":"degC","value":37,"start":"2026-12-01T10:00:00Z","end":"2026-12-01T10:00:30Z","sync_identifier":"d"},
          {"type":"HKQuantityTypeIdentifierHeartRate","unit":"count/min","value":70,"start":"2026-12-01T10:02:30Z","end":"2026-12-01T10:02:00Z","sync_identifier":"e"}
         ],
         "correlations":[
          {"type":"HKCorrelationTypeIdentifierBloodPressure","start":"2026-12-01T10:00:00Z","end":"2026-12-01T10:00:00Z","sync_identifier":"f",
           "mean_mmHg":null,"pulse":null,
           "objects":[{"type":"HKQuantityTypeIdentifierBloodPressureSystolic","unit":"mmHg","value":80},
                      {"type":"HKQuantityTypeIdentifierBloodPressureDiastolic","unit":"mmHg","value":120}]}
         ]}
        """#
        let plan = ImportPlan(try PropaqExport.decode(Data(json.utf8)))
        XCTAssertEqual(plan.quantities.map(\.syncIdentifier), ["a"])
        XCTAssertTrue(plan.bloodPressures.isEmpty)
        XCTAssertEqual(plan.skipped.count, 5)   // b range, c percent-not-fraction, d type, e end<start, f sys<dia
        XCTAssertEqual(plan.allLedgerKeys, ["a@2"])
        XCTAssertNil(plan.patient)   // no patient in the file: unassigned
    }

    func testOnlyTheOwnersSessionsGoToHealth() {
        XCTAssertTrue(HealthPolicy.belongsInHealth(patientID: "me", owner: "me"))
        XCTAssertFalse(HealthPolicy.belongsInHealth(patientID: "dad", owner: "me"))
        XCTAssertFalse(HealthPolicy.belongsInHealth(patientID: nil, owner: "me"))      // unassigned
        XCTAssertFalse(HealthPolicy.belongsInHealth(patientID: "me", owner: nil))      // no owner chosen
        XCTAssertFalse(HealthPolicy.belongsInHealth(patientID: "", owner: ""))
    }

    func testBlankPatientIsUnassigned() throws {
        let json = #"{"format":"propaq-healthkit-v1","session":"s","patient":{"id":"  ","name":"X"},"samples":[],"correlations":[]}"#
        XCTAssertNil(ImportPlan(try PropaqExport.decode(Data(json.utf8))).patient)
    }

    func testStoreKeepsReassignmentAcrossReExport() throws {
        let dir = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
        defer { try? FileManager.default.removeItem(at: dir) }
        let data = try fixture()
        let plan = ImportPlan(try PropaqExport.decode(data))

        let store = SessionStore(directory: dir)
        XCTAssertEqual(store.ingest(data: data, plan: plan), .new)
        XCTAssertEqual(store.session(plan.session)?.patientID, plan.patient?.id)
        XCTAssertEqual(store.session(plan.session)?.heartRate, 2)
        XCTAssertEqual(store.ingest(data: data, plan: plan), .unchanged)

        store.update(plan.session) { $0.patientID = "someone-else"; $0.inHealth = true }
        var changed = data
        changed.append(contentsOf: Array("\n".utf8))
        XCTAssertEqual(store.ingest(data: changed, plan: plan), .updated)
        XCTAssertEqual(store.session(plan.session)?.patientID, "someone-else")   // assignment kept
        XCTAssertEqual(store.session(plan.session)?.inHealth, false)              // re-checked against the policy
        XCTAssertEqual(store.session(plan.session)?.hasHealthData, true)          // ...but still removed from Health

        // survives a relaunch
        let reopened = SessionStore(directory: dir)
        XCTAssertEqual(reopened.session(plan.session)?.patientID, "someone-else")
        XCTAssertEqual(reopened.patients.map(\.name), ["Test Patient"])
        XCTAssertNotNil(reopened.rawExport(plan.session))
    }
}
