import Foundation
import Security

/// Client for relay/propaq_relay.py on your server. The PC uploads exports there;
/// this downloads them and deletes each one once its readings are in Health.
struct RelayClient {
    struct Item: Decodable { let name: String; let size: Int; let modified: String }

    enum Failure: LocalizedError {
        case badURL
        case http(Int, String)
        case transport(String)

        var errorDescription: String? {
            switch self {
            case .badURL: return "The server address must start with https://"
            case .http(401, _): return "The server rejected the token."
            case .http(let code, let body): return "Server error \(code)\(body.isEmpty ? "" : ": \(body)")"
            case .transport(let why): return "Can't reach the server: \(why)"
            }
        }
    }

    let base: URL
    let token: String

    init(baseURL: String, token: String) throws {
        var text = baseURL.trimmingCharacters(in: .whitespacesAndNewlines)
        while text.hasSuffix("/") { text.removeLast() }
        guard text.lowercased().hasPrefix("https://"), let url = URL(string: text), url.host != nil else {
            throw Failure.badURL
        }
        base = url
        self.token = token.trimmingCharacters(in: .whitespacesAndNewlines)
    }

    private static let session: URLSession = {
        let c = URLSessionConfiguration.ephemeral   // no caching of health data on disk
        c.timeoutIntervalForRequest = 30
        c.waitsForConnectivity = false
        return URLSession(configuration: c)
    }()

    private func request(_ method: String, _ path: String) -> URLRequest {
        var r = URLRequest(url: base.appendingPathComponent("v1").appendingPathComponent(path))
        r.httpMethod = method
        r.setValue("Bearer \(token)", forHTTPHeaderField: "Authorization")
        return r
    }

    private func send(_ r: URLRequest, accept: Set<Int> = [200]) async throws -> (Data, Int) {
        let result: (Data, URLResponse)
        do {
            result = try await Self.session.data(for: r)
        } catch {
            throw Failure.transport(error.localizedDescription)
        }
        let (data, response) = result
        let code = (response as? HTTPURLResponse)?.statusCode ?? 0
        guard accept.contains(code) else {
            let body = String(decoding: data.prefix(300), as: UTF8.self).trimmingCharacters(in: .whitespacesAndNewlines)
            throw Failure.http(code, body)
        }
        return (data, code)
    }

    func ping() async throws {
        _ = try await send(request("GET", "ping"))
    }

    func list() async throws -> [Item] {
        let (data, _) = try await send(request("GET", "exports"))
        do {
            return try JSONDecoder().decode([Item].self, from: data)
        } catch {
            throw Failure.http(200, "unexpected reply; is this the Propaq relay?")
        }
    }

    func download(_ name: String) async throws -> Data {
        try await send(request("GET", "exports/\(name)")).0
    }

    /// 404 counts as success: it is already gone.
    func delete(_ name: String) async throws {
        _ = try await send(request("DELETE", "exports/\(name)"), accept: [200, 204, 404])
    }
}

/// Server address in UserDefaults, token in the Keychain.
enum RelaySettings {
    private static let urlKey = "relayURL"
    private static let account = "relay-token"

    static var url: String? {
        get { UserDefaults.standard.string(forKey: urlKey) }
        set { UserDefaults.standard.set(newValue, forKey: urlKey) }
    }

    static var token: String? {
        get {
            var out: CFTypeRef?
            let q: [String: Any] = [kSecClass as String: kSecClassGenericPassword, kSecAttrAccount as String: account,
                                    kSecReturnData as String: true, kSecMatchLimit as String: kSecMatchLimitOne]
            guard SecItemCopyMatching(q as CFDictionary, &out) == errSecSuccess, let data = out as? Data else { return nil }
            return String(data: data, encoding: .utf8)
        }
        set {
            let q: [String: Any] = [kSecClass as String: kSecClassGenericPassword, kSecAttrAccount as String: account]
            SecItemDelete(q as CFDictionary)
            guard let newValue, !newValue.isEmpty else { return }
            var add = q
            add[kSecValueData as String] = Data(newValue.utf8)
            // readable by background refresh after the first unlock, never synced off the device
            add[kSecAttrAccessible as String] = kSecAttrAccessibleAfterFirstUnlockThisDeviceOnly
            SecItemAdd(add as CFDictionary, nil)
        }
    }

    static func client() -> RelayClient? {
        guard let url, let token, !token.isEmpty else { return nil }
        return try? RelayClient(baseURL: url, token: token)
    }

    static func clear() {
        url = nil
        token = nil
    }
}
