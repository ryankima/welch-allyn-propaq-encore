import SwiftUI
import UniformTypeIdentifiers

struct ContentView: View {
    @EnvironmentObject private var model: SyncModel
    @State private var showImporter = false
    @State private var pickingFolder = true
    @State private var confirmReset = false

    var body: some View {
        NavigationStack {
            List {
                healthSection
                ServerSection()
                folderSection
                syncSection
                historySection
            }
            .navigationTitle("Propaq Health")
            .toolbar {
                ToolbarItem(placement: .primaryAction) {
                    Menu {
                        Button {
                            pickingFolder = false
                            showImporter = true
                        } label: { Label("Import files…", systemImage: "doc.badge.plus") }
                        if model.hasServer {
                            Button(role: .destructive) { model.forgetServer() } label: {
                                Label("Remove server", systemImage: "server.rack")
                            }
                        }
                        if model.hasFolder {
                            Button(role: .destructive) { model.forgetFolder() } label: {
                                Label("Forget outbox folder", systemImage: "folder.badge.minus")
                            }
                        }
                        Button(role: .destructive) { confirmReset = true } label: {
                            Label("Clear import history", systemImage: "arrow.counterclockwise")
                        }
                    } label: { Image(systemName: "ellipsis.circle") }
                }
            }
            .refreshable { await model.sync(.manual) }
            .fileImporter(
                isPresented: $showImporter,
                allowedContentTypes: pickingFolder ? [.folder] : [.json],
                allowsMultipleSelection: !pickingFolder
            ) { result in
                guard case .success(let urls) = result else { return }
                if pickingFolder {
                    if let url = urls.first { model.setFolder(url) }
                } else {
                    Task { await model.importFiles(urls) }
                }
            }
            .confirmationDialog("Clear import history?", isPresented: $confirmReset, titleVisibility: .visible) {
                Button("Clear", role: .destructive) { model.resetLedger() }
            } message: {
                Text("The next sync re-sends every file to Health. Readings already there are updated in place, not duplicated.")
            }
        }
    }

    // MARK: Sections

    @ViewBuilder private var healthSection: some View {
        Section {
            switch model.access {
            case .authorized:
                Label("Writing heart rate, SpO₂ and blood pressure", systemImage: "heart.fill")
                    .foregroundStyle(.green)
            case .partial:
                Label("Some types are turned off", systemImage: "heart.slash")
                    .foregroundStyle(.orange)
                Text("Readings of those types will be refused. Turn them on in Settings › Health › Data Access & Devices › Propaq Health.")
                    .font(.footnote).foregroundStyle(.secondary)
            case .notDetermined:
                Button {
                    Task { await model.requestAccess() }
                } label: { Label("Allow access to Health", systemImage: "heart.text.square") }
            case .denied:
                Label("Health access is off", systemImage: "heart.slash").foregroundStyle(.red)
                Text("Turn it on in Settings › Health › Data Access & Devices › Propaq Health.")
                    .font(.footnote).foregroundStyle(.secondary)
            case .unavailable:
                Label("Health isn't available on this device", systemImage: "exclamationmark.triangle")
                    .foregroundStyle(.secondary)
            }
        } header: {
            Text("Apple Health")
        }
    }

    @ViewBuilder private var folderSection: some View {
        Section {
            if let name = model.folderName {
                LabeledContent("Folder", value: name)
            }
            Button {
                pickingFolder = true
                showImporter = true
            } label: {
                Label(model.hasFolder ? "Change folder…" : "Choose outbox folder…", systemImage: "folder")
            }
        } header: {
            Text("Folder (optional)")
        } footer: {
            Text("Instead of, or as well as, a server: a folder the PC's health_outbox reaches, e.g. in iCloud Drive or another Files provider.")
        }
    }

    @ViewBuilder private var syncSection: some View {
        Section {
            Button {
                Task { await model.sync(.manual) }
            } label: {
                HStack {
                    Label("Sync now", systemImage: "arrow.triangle.2.circlepath")
                    Spacer()
                    if model.isSyncing { ProgressView() }
                }
            }
            .disabled(!model.hasSource || model.isSyncing)

            if let status = model.status {
                Text(status).font(.footnote)
            }
            if let last = model.lastSync {
                LabeledContent("Last checked") { Text(last, style: .relative) + Text(" ago") }
                    .font(.footnote)
            }
        } footer: {
            Text("Syncs when the app opens and, when iOS allows it, in the background. iPhone must be unlocked for Health to accept data.")
        }
    }

    @ViewBuilder private var historySection: some View {
        if !model.history.isEmpty {
            Section("Imported") {
                ForEach(model.history) { entry in
                    HistoryRow(entry: entry)
                }
            }
        }
    }
}

private struct ServerSection: View {
    @EnvironmentObject private var model: SyncModel
    @State private var url = ""
    @State private var token = ""
    @State private var editing = false
    @State private var checking = false
    @State private var error: String?

    var body: some View {
        Section {
            if let saved = model.serverURL, !editing {
                LabeledContent("Server", value: URL(string: saved)?.host ?? saved)
                Button("Change…") {
                    url = saved
                    token = ""
                    editing = true
                }
            } else {
                TextField("https://example.com/propaq", text: $url)
                    .keyboardType(.URL)
                    .textContentType(.URL)
                    .textInputAutocapitalization(.never)
                    .autocorrectionDisabled()
                SecureField("Token", text: $token)
                    .textInputAutocapitalization(.never)
                    .autocorrectionDisabled()
                if let error {
                    Text(error).font(.footnote).foregroundStyle(.red)
                }
                HStack {
                    Button("Check & save") {
                        checking = true
                        Task {
                            error = await model.saveServer(url: url, token: token)
                            checking = false
                            if error == nil { editing = false; token = "" }
                        }
                    }
                    .disabled(url.isEmpty || token.isEmpty || checking)
                    if checking { Spacer(); ProgressView() }
                    if editing {
                        Spacer()
                        Button("Cancel", role: .cancel) { editing = false; error = nil }
                    }
                }
            }
        } header: {
            Text("Server")
        } footer: {
            Text("The relay on your server (relay/propaq_relay.py) that Propaq Monitor uploads to. Files are removed from the server once their readings are in Health.")
        }
    }
}

private struct HistoryRow: View {
    let entry: ImportLedger.Entry

    var body: some View {
        VStack(alignment: .leading, spacing: 3) {
            Text(entry.session ?? entry.file).font(.subheadline.weight(.semibold))
            HStack(spacing: 12) {
                if entry.heartRate > 0 { Label("\(entry.heartRate)", systemImage: "heart") }
                if entry.oxygenSaturation > 0 { Label("\(entry.oxygenSaturation)", systemImage: "lungs") }
                if entry.bloodPressure > 0 { Label("\(entry.bloodPressure)", systemImage: "waveform.path.ecg") }
                if entry.failed > 0 { Label("\(entry.failed)", systemImage: "xmark.octagon").foregroundStyle(.red) }
                if entry.skipped > 0 { Label("\(entry.skipped)", systemImage: "questionmark.circle").foregroundStyle(.orange) }
            }
            .font(.caption)
            .labelStyle(.titleAndIcon)
            if let note = entry.note {
                Text(note).font(.caption2).foregroundStyle(.secondary).lineLimit(2)
            }
            Text(entry.date, format: .dateTime.month().day().hour().minute())
                .font(.caption2).foregroundStyle(.secondary)
        }
        .accessibilityElement(children: .combine)
    }
}
