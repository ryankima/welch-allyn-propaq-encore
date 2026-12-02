import BackgroundTasks
import SwiftUI

@main
struct PropaqHealthApp: App {
    @StateObject private var model = SyncModel()
    @Environment(\.scenePhase) private var scenePhase

    var body: some Scene {
        // SyncModel is @MainActor, hence Sendable: safe to capture in the @Sendable background closure
        let model = self.model
        WindowGroup {
            ContentView()
                .environmentObject(model)
                // exports sent by AirDrop or "Open in" from the Files app
                .onOpenURL { url in
                    Task { await model.importFiles([url]) }
                }
        }
        .onChange(of: scenePhase) { phase in
            switch phase {
            case .active: Task { await model.sync(.foreground) }
            case .background: BackgroundRefresh.schedule()
            default: break
            }
        }
        .backgroundTask(.appRefresh(BackgroundRefresh.identifier)) {
            BackgroundRefresh.schedule()
            await model.sync(.background)
        }
    }
}

/// Best-effort periodic sync. iOS decides when (and whether) this runs, based on
/// how often the app is used. Writes fail while the phone is locked and are retried next time.
enum BackgroundRefresh {
    /// Must match BGTaskSchedulerPermittedIdentifiers in Info.plist.
    static var identifier: String { (Bundle.main.bundleIdentifier ?? "propaqhealth") + ".refresh" }

    static func schedule() {
        let request = BGAppRefreshTaskRequest(identifier: identifier)
        request.earliestBeginDate = Date(timeIntervalSinceNow: 30 * 60)
        try? BGTaskScheduler.shared.submit(request)
    }
}
