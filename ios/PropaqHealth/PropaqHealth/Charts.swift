import Charts
import SwiftUI
import UIKit

// Trend charts for HR, SpO2 and blood pressure: one measure per chart, never a second
// y-axis. One series per chart, so the title names it (no legend). Each chart has a
// numeric readout (latest, or the touched point) because two of the light-mode colors
// are below 3:1 against the background.

enum SeriesColor {
    // Categorical slots 1-3 of the validated palette, light/dark steps.
    static let heartRate = dynamic(light: 0x257DE0, dark: 0x338CED)
    static let oxygen = dynamic(light: 0xF47230, dark: 0xE76624)
    static let pressure = dynamic(light: 0x00B894, dark: 0x00A888)

    private static func dynamic(light: UInt32, dark: UInt32) -> Color {
        func ui(_ hex: UInt32) -> UIColor {
            UIColor(red: CGFloat((hex >> 16) & 0xFF) / 255, green: CGFloat((hex >> 8) & 0xFF) / 255,
                    blue: CGFloat(hex & 0xFF) / 255, alpha: 1)
        }
        return Color(UIColor { $0.userInterfaceStyle == .dark ? ui(dark) : ui(light) })
    }
}

struct TrendPoint: Identifiable {
    let id: String
    let session: String
    let time: Date
    let value: Double
}

struct PressurePoint: Identifiable {
    let id: String
    let time: Date
    let systolic: Double
    let diastolic: Double
}

/// Readings of several sessions, flattened for charting.
struct ChartData {
    var heartRate: [TrendPoint] = []
    var oxygen: [TrendPoint] = []
    var pressure: [PressurePoint] = []

    var isEmpty: Bool { heartRate.isEmpty && oxygen.isEmpty && pressure.isEmpty }

    init(plans: [ImportPlan], in range: ClosedRange<Date>? = nil) {
        for plan in plans {
            for q in plan.quantities {
                let t = q.start.addingTimeInterval(q.end.timeIntervalSince(q.start) / 2)
                if let range, !range.contains(t) { continue }
                let point = TrendPoint(id: q.syncIdentifier, session: plan.session, time: t,
                                       value: q.kind == .oxygenSaturation ? q.value * 100 : q.value)
                if q.kind == .heartRate { heartRate.append(point) } else { oxygen.append(point) }
            }
            for bp in plan.bloodPressures {
                if let range, !range.contains(bp.start) { continue }
                pressure.append(PressurePoint(id: bp.syncIdentifier, time: bp.start, systolic: bp.systolic, diastolic: bp.diastolic))
            }
        }
        heartRate.sort { $0.time < $1.time }
        oxygen.sort { $0.time < $1.time }
        pressure.sort { $0.time < $1.time }
    }
}

/// Shared frame: title, value readout, chart, and touch-to-inspect.
private struct ChartCard<Content: View>: View {
    let title: String
    let readout: String
    let caption: String
    @ViewBuilder var content: Content

    var body: some View {
        VStack(alignment: .leading, spacing: 6) {
            HStack(alignment: .firstTextBaseline) {
                Text(title).font(.subheadline.weight(.semibold))
                Spacer()
                VStack(alignment: .trailing, spacing: 0) {
                    Text(readout).font(.subheadline.monospacedDigit().weight(.semibold))
                    Text(caption).font(.caption2).foregroundStyle(.secondary)
                }
            }
            content.frame(height: 160)
        }
        .padding(.vertical, 4)
    }
}

private func nearest<T>(_ items: [T], to date: Date, time: (T) -> Date) -> T? {
    items.min { abs(time($0).timeIntervalSince(date)) < abs(time($1).timeIntervalSince(date)) }
}

private func timeLabel(_ d: Date) -> String {
    d.formatted(.dateTime.month(.abbreviated).day().hour().minute())
}

/// Adds touch-and-drag inspection to a chart (iOS 16 compatible).
private struct Inspect: ViewModifier {
    @Binding var selected: Date?

    func body(content: Content) -> some View {
        content.chartOverlay { proxy in
            GeometryReader { geo in
                Rectangle().fill(.clear).contentShape(Rectangle())
                    .gesture(
                        DragGesture(minimumDistance: 0)
                            .onChanged { v in
                                let origin = geo[proxy.plotAreaFrame].origin
                                selected = proxy.value(atX: v.location.x - origin.x, as: Date.self)
                            }
                            .onEnded { _ in selected = nil }
                    )
            }
        }
    }
}

struct LineTrendChart: View {
    let title: String
    let unit: String
    let points: [TrendPoint]
    let color: Color
    let yDomain: ClosedRange<Double>
    let xDomain: ClosedRange<Date>?
    let format: (Double) -> String

    @State private var selected: Date?

    private var focus: TrendPoint? {
        selected.flatMap { s in nearest(points, to: s) { $0.time } } ?? points.last
    }

    var body: some View {
        ChartCard(
            title: title,
            readout: focus.map { "\(format($0.value)) \(unit)" } ?? "–",
            caption: focus.map { (selected == nil ? "latest · " : "") + timeLabel($0.time) } ?? "no readings"
        ) {
            Chart {
                ForEach(points) { p in
                    LineMark(x: .value("Time", p.time), y: .value(title, p.value), series: .value("Session", p.session))
                        .foregroundStyle(color)
                        .lineStyle(StrokeStyle(lineWidth: 2, lineCap: .round, lineJoin: .round))
                        .interpolationMethod(.monotone)
                }
                if points.count < 40 {
                    // few points: show them, a line alone hides single-minute sessions
                    ForEach(points) { p in
                        PointMark(x: .value("Time", p.time), y: .value(title, p.value))
                            .foregroundStyle(color)
                            .symbolSize(30)
                    }
                }
                if let f = focus, selected != nil {
                    RuleMark(x: .value("Selected", f.time)).foregroundStyle(Color.secondary.opacity(0.5))
                    PointMark(x: .value("Time", f.time), y: .value(title, f.value))
                        .foregroundStyle(color)
                        .symbolSize(90)
                }
            }
            .chartYScale(domain: yDomain)
            .modifier(XDomain(domain: xDomain))
            .chartYAxis { AxisMarks(position: .leading) { _ in AxisGridLine().foregroundStyle(.quaternary); AxisValueLabel() } }
            .modifier(Inspect(selected: $selected))
            .accessibilityLabel(title)
            .accessibilityValue(focus.map { "latest \(format($0.value)) \(unit)" } ?? "no readings")
        }
    }
}

struct PressureChart: View {
    let points: [PressurePoint]
    let xDomain: ClosedRange<Date>?

    @State private var selected: Date?

    private var focus: PressurePoint? {
        selected.flatMap { s in nearest(points, to: s) { $0.time } } ?? points.last
    }

    var body: some View {
        ChartCard(
            title: "Blood pressure",
            readout: focus.map { "\(Int($0.systolic))/\(Int($0.diastolic)) mmHg" } ?? "–",
            caption: focus.map { (selected == nil ? "latest · " : "") + timeLabel($0.time) } ?? "no readings"
        ) {
            Chart {
                ForEach(points) { p in
                    // one bar per reading, from diastolic up to systolic
                    RuleMark(x: .value("Time", p.time), yStart: .value("Diastolic", p.diastolic), yEnd: .value("Systolic", p.systolic))
                        .foregroundStyle(SeriesColor.pressure.opacity(focus?.id == p.id && selected != nil ? 1 : 0.75))
                        .lineStyle(StrokeStyle(lineWidth: 6, lineCap: .round))
                }
                if let f = focus, selected != nil {
                    RuleMark(x: .value("Selected", f.time)).foregroundStyle(Color.secondary.opacity(0.5))
                }
            }
            .chartYScale(domain: 40...200)
            .modifier(XDomain(domain: xDomain))
            .chartYAxis { AxisMarks(position: .leading) { _ in AxisGridLine().foregroundStyle(.quaternary); AxisValueLabel() } }
            .modifier(Inspect(selected: $selected))
            .accessibilityLabel("Blood pressure")
            .accessibilityValue(focus.map { "latest \(Int($0.systolic)) over \(Int($0.diastolic))" } ?? "no readings")
        }
    }
}

private struct XDomain: ViewModifier {
    let domain: ClosedRange<Date>?
    func body(content: Content) -> some View {
        if let domain {
            content.chartXScale(domain: domain)
        } else {
            content
        }
    }
}

/// The three charts for a set of readings. Empty measures are left out.
struct VitalsCharts: View {
    let data: ChartData
    let xDomain: ClosedRange<Date>?

    var body: some View {
        if !data.heartRate.isEmpty {
            LineTrendChart(title: "Heart rate", unit: "bpm", points: data.heartRate, color: SeriesColor.heartRate,
                           yDomain: Self.domain(data.heartRate.map(\.value), floor: 40, ceiling: 140, pad: 10),
                           xDomain: xDomain, format: { String(Int($0.rounded())) })
        }
        if !data.oxygen.isEmpty {
            LineTrendChart(title: "SpO₂", unit: "%", points: data.oxygen, color: SeriesColor.oxygen,
                           yDomain: Self.domain(data.oxygen.map(\.value), floor: 85, ceiling: 100, pad: 2, cap: 100),
                           xDomain: xDomain, format: { String(Int($0.rounded())) })
        }
        if !data.pressure.isEmpty {
            PressureChart(points: data.pressure, xDomain: xDomain)
        }
        if data.isEmpty {
            Text("No readings in this period.").foregroundStyle(.secondary)
        }
    }

    /// A stable default range that widens to fit outliers, so normal data doesn't
    /// look dramatic and abnormal data isn't clipped.
    static func domain(_ values: [Double], floor: Double, ceiling: Double, pad: Double, cap: Double? = nil) -> ClosedRange<Double> {
        var lo = Swift.min(floor, (values.min() ?? floor) - pad)
        var hi = Swift.max(ceiling, (values.max() ?? ceiling) + pad)
        if let cap { hi = Swift.min(hi, cap) }
        lo = Swift.max(0, lo)
        return lo...hi
    }
}
