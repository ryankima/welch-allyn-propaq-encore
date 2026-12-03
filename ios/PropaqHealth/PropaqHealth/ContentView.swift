import SwiftUI
import UniformTypeIdentifiers

struct ContentView: View {
    @EnvironmentObject private var model: SyncModel

    var body: some View {
        TabView {
            PatientsView()
                .tabItem { Label("Patients", systemImage: "person.2") }
            ReviewView()
                .tabItem { Label("Review", systemImage: "tray") }
                .badge(model.reviewQueue.count)
            SettingsView()
                .tabItem { Label("Settings", systemImage: "gearshape") }
        }
    }
}

// MARK: - Settings tab

struct SettingsView: View {
    @EnvironmentObject private var model: SyncModel
    @State private var showImporter = false
    @State private var pickingFolder = true

    var body: some View {
        NavigationStack {
            List {
                healthSection
                OwnerSection()
                ServerSection()
                folderSection
                syncSection
            }
            .navigationTitle("Settings")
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
        }
    }

    @ViewBuilder private var healthSection: some View {
        Section {
            switch model.access {
            case .authorized:
                Label("Allowed to write heart rate, SpO₂ and blood pressure", systemImage: "heart.fill")
                    .foregroundStyle(.green)
            case .partial:
                Label("Some types are turned off", systemImage: "heart.slash").foregroundStyle(.orange)
                Text("Readings of those types aren't saved until you turn them on in Settings › Health › Data Access & Devices › Propaq Health.")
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
            Text("Apple Health access")
        }
    }

    @ViewBuilder private var folderSection: some View {
        Section {
            if let name = model.folderName {
                LabeledContent("Folder", value: name)
                Button("Forget folder", role: .destructive) { model.forgetFolder() }
            } else {
                Button {
                    pickingFolder = true
                    showImporter = true
                } label: { Label("Choose folder…", systemImage: "folder") }
            }
            Button {
                pickingFolder = false
                showImporter = true
            } label: { Label("Import files…", systemImage: "doc.badge.plus") }
        } header: {
            Text("Folder and files (optional)")
        } footer: {
            Text("Instead of, or as well as, a server: a Files folder the PC's health_outbox syncs to, or single export files.")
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
            Text("Syncs when the app opens and, when iOS allows, in the background. The iPhone must be unlocked for Health to accept data.")
        }
    }
}

/// Whose phone this is: the only patient whose sessions go to Apple Health.
private struct OwnerSection: View {
    @EnvironmentObject private var model: SyncModel
    @State private var pendingOwner: String??

    var body: some View {
        Section {
            if model.patients.isEmpty {
                Text("Patients appear here after their first session arrives from the PC.")
                    .foregroundStyle(.secondary)
            } else {
                Picker("This phone belongs to", selection: Binding(
                    get: { model.ownerID ?? "" },
                    set: { request($0.isEmpty ? nil : $0) }
                )) {
                    Text("Nobody (no Health writes)").tag("")
                    ForEach(model.patients) { Text($0.name).tag($0.id) }
                }
            }
        } header: {
            Text("Apple Health owner")
        } footer: {
            Text("Only this patient's sessions are written to Apple Health. Everyone else's stay in the app, and unassigned sessions wait in Review.")
        }
        .confirmationDialog(title, isPresented: Binding(get: { pendingOwner != nil }, set: { if !$0 { pendingOwner = nil } }),
                            titleVisibility: .visible) {
            Button("Change owner", role: .destructive) {
                if let id = pendingOwner { Task { await model.setOwner(id) } }
                pendingOwner = nil
            }
        } message: {
            Text(message)
        }
    }

    private func request(_ id: String?) {
        guard id != model.ownerID else { return }
        if model.sessionsLeavingHealth(ifOwnerBecomes: id) > 0 {
            pendingOwner = .some(id)
        } else {
            Task { await model.setOwner(id) }
        }
    }

    private var title: String {
        guard let target = pendingOwner else { return "" }
        return target == nil ? "Stop writing to Apple Health?" : "Make \(model.patientName(target)) the owner?"
    }

    private var message: String {
        guard let target = pendingOwner else { return "" }
        let n = model.sessionsLeavingHealth(ifOwnerBecomes: target)
        return "\(n) session\(n == 1 ? "" : "s") of \(model.patientName(model.ownerID)) will be removed from Apple Health. They stay in this app."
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
                Button("Remove server", role: .destructive) { model.forgetServer() }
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
                .buttonStyle(.borderless)   // two buttons in one row: keep their taps separate
            }
        } header: {
            Text("Server")
        } footer: {
            Text("The relay on your server that Propaq Monitor uploads to. Each file is removed from the server once it is stored on this phone.")
        }
    }
}
