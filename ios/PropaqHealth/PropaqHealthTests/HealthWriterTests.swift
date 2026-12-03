import XCTest
@testable import PropaqHealth

/// HealthKit-side logic that needs no Health store. Xcode only (not in the Linux check).
final class HealthWriterTests: XCTestCase {
    func testReadingCategoriesForPartialHealthAccess() throws {
        let plan = ImportPlan(try PropaqExport.decode(Data(contentsOf: XCTUnwrap(Bundle(for: Self.self).url(forResource: "sample_export", withExtension: "json")))))
        XCTAssertEqual(HealthWriter.categories(in: plan), [.heartRate, .oxygenSaturation, .bloodPressure])
        XCTAssertEqual(HealthWriter.Category.bloodPressure.kinds, [.systolic, .diastolic])

        var outcome = HealthWriter.Outcome()
        XCTAssertNil(outcome.notAllowedText)
        outcome.notAllowed = [.bloodPressure: 1, .heartRate: 2]
        XCTAssertEqual(outcome.notAllowedText, "Not saved, turned off in Health: 2 heart rate, 1 blood pressure.")
    }
}
