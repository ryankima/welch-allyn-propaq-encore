import Foundation

/// Reads `*.json` exports from the outbox folder the user picked (normally
/// iCloud Drive/PropaqMonitor/health_outbox, which the PC app writes to).
enum OutboxScanner {
    struct File { let name: String; let data: Data }

    struct Result {
        var files: [File] = []
        /// iCloud files that are not on this phone yet. Their download has been
        /// started; they are picked up on a later sync.
        var downloading: [String] = []
        var errors: [String] = []
    }

    /// Blocking (coordinated reads wait for iCloud). Call off the main thread.
    static func scan(folder: URL) -> Result {
        var result = Result()
        let scoped = folder.startAccessingSecurityScopedResource()
        defer { if scoped { folder.stopAccessingSecurityScopedResource() } }

        let fm = FileManager.default
        var listing: [URL] = []
        var listError: Error?
        var coordinationError: NSError?
        NSFileCoordinator().coordinate(readingItemAt: folder, options: [], error: &coordinationError) { url in
            do {
                listing = try fm.contentsOfDirectory(
                    at: url, includingPropertiesForKeys: [.ubiquitousItemDownloadingStatusKey], options: [])
            } catch {
                listError = error
            }
        }
        if let e = coordinationError ?? listError {
            result.errors.append("Can't open the outbox folder (\(e.localizedDescription)). Choose it again.")
            return result
        }

        for url in listing.sorted(by: { $0.lastPathComponent < $1.lastPathComponent }) {
            let name = url.lastPathComponent

            // Older iOS keeps not-yet-downloaded iCloud files as ".name.json.icloud".
            if name.hasPrefix("."), name.hasSuffix(".icloud") {
                let real = String(name.dropFirst().dropLast(".icloud".count))
                if real.lowercased().hasSuffix(".json") {
                    try? fm.startDownloadingUbiquitousItem(at: url.deletingLastPathComponent().appendingPathComponent(real))
                    result.downloading.append(real)
                }
                continue
            }
            guard !name.hasPrefix("."), url.pathExtension.lowercased() == "json" else { continue }

            // Newer iOS lists the real name with a "not downloaded" status instead.
            let status = (try? url.resourceValues(forKeys: [.ubiquitousItemDownloadingStatusKey]))?.ubiquitousItemDownloadingStatus
            if let status, status == .notDownloaded {
                try? fm.startDownloadingUbiquitousItem(at: url)
                result.downloading.append(name)
                continue
            }

            switch readCoordinated(url) {
            case .success(let data): result.files.append(File(name: name, data: data))
            case .failure(let e): result.errors.append("\(name): \(e.localizedDescription)")
            }
        }
        return result
    }

    /// Reads a file the user handed over (Files picker, AirDrop, "Open in").
    static func read(file url: URL) -> Swift.Result<Data, Error> {
        let scoped = url.startAccessingSecurityScopedResource()
        defer { if scoped { url.stopAccessingSecurityScopedResource() } }
        return readCoordinated(url)
    }

    private static func readCoordinated(_ url: URL) -> Swift.Result<Data, Error> {
        var out: Swift.Result<Data, Error> = .failure(CocoaError(.fileReadUnknown))
        var coordinationError: NSError?
        NSFileCoordinator().coordinate(readingItemAt: url, options: .withoutChanges, error: &coordinationError) { u in
            out = Swift.Result { try Data(contentsOf: u) }
        }
        if let coordinationError { return .failure(coordinationError) }
        return out
    }
}

/// Remembers the outbox folder across launches as a bookmark.
enum OutboxFolder {
    private static let key = "outboxFolderBookmark"

    static func save(_ url: URL) throws {
        let scoped = url.startAccessingSecurityScopedResource()
        defer { if scoped { url.stopAccessingSecurityScopedResource() } }
        let data = try url.bookmarkData(options: .minimalBookmark, includingResourceValuesForKeys: nil, relativeTo: nil)
        UserDefaults.standard.set(data, forKey: key)
    }

    static func resolve() -> URL? {
        guard let data = UserDefaults.standard.data(forKey: key) else { return nil }
        var stale = false
        guard let url = try? URL(resolvingBookmarkData: data, options: [], relativeTo: nil, bookmarkDataIsStale: &stale) else {
            return nil
        }
        if stale { try? save(url) }
        return url
    }

    static func clear() { UserDefaults.standard.removeObject(forKey: key) }
}
