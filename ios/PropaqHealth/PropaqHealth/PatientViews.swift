import SwiftUI

// MARK: - Patients tab

struct PatientsView: View {
    @EnvironmentObject private var model: SyncModel

    var body: some View {
        NavigationStack {
            List {
                if model.patients.isEmpty {
                    Section {
                        Text("No sessions yet. Create patients in Propaq Monitor on the PC, record, and they appear here.")
                            .foregroundStyle(.secondary)
                    }
                } else {
                    if model.ownerID == nil {
                        Section {
                            Label("Nothing goes to Apple Health until you choose whose phone this is in Settings.",
                                  systemImage: "info.circle")
                                .font(.footnote)
                        }
                    }
                    Section {
                        ForEach(orderedPatients) { p in
                            NavigationLink(value: p) { PatientRow(patient: p) }
                        }
                    }
                }
            }
            .navigationTitle("Patients")
            .navigationDestination(for: PatientRef.self) { PatientDetailView(patient: $0) }
            .navigationDestination(for: SessionLink.self) { SessionDetailView(sessionID: $0.id) }
            .refreshable { await model.sync(.manual) }
        }
    }

    /// The phone's owner first, then alphabetical.
    private var orderedPatients: [PatientRef] {
        let owner = model.patients.filter { $0.id == model.ownerID }
        return owner + model.patients.filter { $0.id != model.ownerID }
    }
}

/// Navigation value for a session (distinct from patients).
struct SessionLink: Hashable { let id: String }

private struct PatientRow: View {
    @EnvironmentObject private var model: SyncModel
    let patient: PatientRef

    var body: some View {
        let sessions = model.sessions(of: patient.id)
        VStack(alignment: .leading, spacing: 2) {
            HStack {
                Text(patient.name).font(.body.weight(.semibold))
                if patient.id == model.ownerID {
                    Label("Apple Health", systemImage: "heart.fill")
                        .font(.caption).foregroundStyle(.pink)
                        .labelStyle(.titleAndIcon)
                }
            }
            Text(sessions.isEmpty ? "No sessions"
                 : "\(sessions.count) session\(sessions.count == 1 ? "" : "s") · last \(dateText(sessions.first?.start ?? sessions.first?.importedAt))")
                .font(.caption).foregroundStyle(.secondary)
        }
    }
}

func dateText(_ d: Date?) -> String {
    guard let d else { return "–" }
    return d.formatted(.dateTime.month(.abbreviated).day().hour().minute())
}

// MARK: - One patient

struct PatientDetailView: View {
    @EnvironmentObject private var model: SyncModel
    let patient: PatientRef

    enum Period: String, CaseIterable, Identifiable {
        case day = "24 h", week = "7 d", month = "30 d", all = "All"
        var id: String { rawValue }
        var seconds: TimeInterval? {
            switch self {
            case .day: return 86_400
            case .week: return 7 * 86_400
            case .month: return 30 * 86_400
            case .all: return nil
            }
        }
    }

    @State private var period: Period = .week

    var body: some View {
        let sessions = model.sessions(of: patient.id)
        let range: ClosedRange<Date>? = period.seconds.map { Date().addingTimeInterval(-$0)...Date() }
        let data = ChartData(plans: sessions.compactMap { model.plan($0.id) }, in: range)
        List {
            Section {
                Picker("Period", selection: $period) {
                    ForEach(Period.allCases) { Text($0.rawValue).tag($0) }
                }
                .pickerStyle(.segmented)
                VitalsCharts(data: data, xDomain: range)
            } footer: {
                Text(patient.id == model.ownerID
                     ? "\(patient.name)'s sessions are saved to Apple Health on this phone."
                     : "Kept in this app only. Only the phone owner's sessions go to Apple Health.")
            }
            Section("Sessions") {
                ForEach(sessions) { s in
                    NavigationLink(value: SessionLink(id: s.id)) { SessionRow(session: s) }
                }
            }
        }
        .navigationTitle(patient.name)
    }
}

struct SessionRow: View {
    @EnvironmentObject private var model: SyncModel
    let session: SessionRecord

    var body: some View {
        VStack(alignment: .leading, spacing: 3) {
            Text(dateText(session.start ?? session.importedAt)).font(.subheadline.weight(.semibold))
            HStack(spacing: 12) {
                if session.heartRate > 0 { Label("\(session.heartRate)", systemImage: "heart") }
                if session.oxygenSaturation > 0 { Label("\(session.oxygenSaturation)", systemImage: "lungs") }
                if session.bloodPressure > 0 { Label("\(session.bloodPressure)", systemImage: "waveform.path.ecg") }
                Spacer()
                HealthBadge(session: session)
            }
            .font(.caption)
            .labelStyle(.titleAndIcon)
            if let e = session.lastError {
                Text(e).font(.caption2).foregroundStyle(.red).lineLimit(2)
            }
        }
    }
}

/// Where the session's data lives, as icon + text (never color alone).
struct HealthBadge: View {
    @EnvironmentObject private var model: SyncModel
    let session: SessionRecord

    var body: some View {
        if session.inHealth {
            Label("In Health", systemImage: "heart.fill").foregroundStyle(.pink)
        } else if model.belongsInHealth(session) {
            Label("Pending", systemImage: "clock").foregroundStyle(.orange)
        } else if session.patientID == nil {
            Label("Review", systemImage: "questionmark.circle").foregroundStyle(.orange)
        } else {
            Label("App only", systemImage: "iphone").foregroundStyle(.secondary)
        }
    }
}

// MARK: - One session

struct SessionDetailView: View {
    @EnvironmentObject private var model: SyncModel
    @Environment(\.dismiss) private var dismiss
    let sessionID: String

    @State private var pendingPatient: String??
    @State private var confirmDiscard = false

    var body: some View {
        if let s = model.sessions.first(where: { $0.id == sessionID }) {
            content(s)
        } else {
            Text("Session removed.").foregroundStyle(.secondary)
        }
    }

    @ViewBuilder private func content(_ s: SessionRecord) -> some View {
        let plan = model.plan(s.id)
        List {
            Section {
                LabeledContent("Patient") {
                    Menu {
                        Button("Unassigned") { request(s, nil) }
                        ForEach(model.patients) { p in
                            Button(p.name + (p.id == model.ownerID ? "  ♥︎" : "")) { request(s, p.id) }
                        }
                    } label: {
                        Text(model.patientName(s.patientID)).fontWeight(.semibold)
                    }
                }
                if let recorded = s.recordedPatient, recorded.id != s.patientID {
                    LabeledContent("Recorded as", value: recorded.name).font(.footnote)
                }
                LabeledContent("Apple Health") { HealthBadge(session: s) }
                if let span = plan?.span {
                    LabeledContent("Time", value: "\(dateText(span.lowerBound)) – \(span.upperBound.formatted(date: .omitted, time: .shortened))")
                }
            }

            if let plan {
                Section("Charts") {
                    VitalsCharts(data: ChartData(plans: [plan]), xDomain: plan.span.map(Self.padded))
                }
                if !plan.bloodPressures.isEmpty {
                    Section("Blood pressure readings") {
                        ForEach(plan.bloodPressures, id: \.syncIdentifier) { bp in
                            LabeledContent(bp.start.formatted(date: .omitted, time: .shortened)) {
                                Text("\(Int(bp.systolic))/\(Int(bp.diastolic))" + (bp.pulse.map { " · \(Int($0)) bpm" } ?? ""))
                                    .monospacedDigit()
                            }
                        }
                    }
                }
                Section("Readings") {
                    ForEach(plan.quantities, id: \.syncIdentifier) { q in
                        LabeledContent(q.start.formatted(date: .omitted, time: .shortened)) {
                            Text(q.kind == .heartRate ? "\(Int(q.value)) bpm" : "\(Int((q.value * 100).rounded()))% SpO₂")
                                .monospacedDigit()
                        }
                    }
                }
                if !plan.skipped.isEmpty {
                    Section("Left out") {
                        ForEach(plan.skipped, id: \.self) { Text($0).font(.caption) }
                    }
                }
            }

            Section {
                Button("Delete session", role: .destructive) { confirmDiscard = true }
            } footer: {
                Text("Removes it from this phone, and from Apple Health if it is there.")
            }
        }
        .navigationTitle(s.id)
        .navigationBarTitleDisplayMode(.inline)
        .confirmationDialog(moveTitle(s), isPresented: Binding(get: { pendingPatient != nil }, set: { if !$0 { pendingPatient = nil } }),
                            titleVisibility: .visible) {
            Button("Move", role: .destructive) {
                if let target = pendingPatient { Task { await model.assign(s.id, to: target) } }
                pendingPatient = nil
            }
        } message: {
            Text("Its readings will be removed from Apple Health.")
        }
        .confirmationDialog("Delete this session?", isPresented: $confirmDiscard, titleVisibility: .visible) {
            Button("Delete", role: .destructive) {
                Task {
                    await model.discard(s.id)
                    dismiss()
                }
            }
        }
    }

    /// Moving data out of Health asks first; everything else applies at once.
    private func request(_ s: SessionRecord, _ patientID: String?) {
        guard patientID != s.patientID else { return }
        let leavesHealth = s.hasHealthData && !HealthPolicy.belongsInHealth(patientID: patientID, owner: model.ownerID)
        if leavesHealth {
            pendingPatient = .some(patientID)
        } else {
            Task { await model.assign(s.id, to: patientID) }
        }
    }

    private func moveTitle(_ s: SessionRecord) -> String {
        guard let target = pendingPatient else { return "" }
        return "Move to \(model.patientName(target))?"
    }

    static func padded(_ r: ClosedRange<Date>) -> ClosedRange<Date> {
        let pad = Swift.max(60, r.upperBound.timeIntervalSince(r.lowerBound) * 0.05)
        return r.lowerBound.addingTimeInterval(-pad)...r.upperBound.addingTimeInterval(pad)
    }
}

// MARK: - Review tab

struct ReviewView: View {
    @EnvironmentObject private var model: SyncModel

    var body: some View {
        NavigationStack {
            List {
                if model.reviewQueue.isEmpty {
                    Text("Nothing to review. Sessions recorded as \u{201C}Unassigned\u{201D} on the PC wait here until you choose a patient.")
                        .foregroundStyle(.secondary)
                } else {
                    Section {
                        ForEach(model.reviewQueue) { s in
                            HStack {
                                NavigationLink(value: SessionLink(id: s.id)) { SessionRow(session: s) }
                                Menu {
                                    ForEach(model.patients) { p in
                                        Button(p.name + (p.id == model.ownerID ? " (Apple Health)" : "")) {
                                            Task { await model.assign(s.id, to: p.id) }
                                        }
                                    }
                                    Divider()
                                    Button("Delete session", role: .destructive) {
                                        Task { await model.discard(s.id) }
                                    }
                                } label: {
                                    Text("Assign").font(.subheadline.weight(.semibold))
                                }
                                .buttonStyle(.bordered)
                                .disabled(model.patients.isEmpty)
                            }
                        }
                    } footer: {
                        Text(model.patients.isEmpty
                             ? "Add patients in Propaq Monitor on the PC first. They appear here after their first session."
                             : "Only sessions assigned to the phone's owner go to Apple Health.")
                    }
                }
            }
            .navigationTitle("Review")
            .navigationDestination(for: SessionLink.self) { SessionDetailView(sessionID: $0.id) }
        }
    }
}
