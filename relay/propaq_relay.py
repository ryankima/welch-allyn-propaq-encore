#!/usr/bin/env python3
"""Propaq Health relay: a mailbox for Health exports between the PC and the iPhone.

The PC (propaq_monitor) PUTs each export here; the iPhone app (PropaqHealth) lists,
downloads and imports them into Apple Health, then DELETEs them. Nothing is kept
after the phone has it. Standard library only, Python 3.8+.

Run it behind nginx or Caddy for HTTPS; it listens on 127.0.0.1 by default.

    PROPAQ_RELAY_TOKEN=... python3 propaq_relay.py --dir /var/lib/propaq-relay

API (every route needs "Authorization: Bearer <token>"):
    GET    .../v1/ping                  -> {"ok": true}
    GET    .../v1/exports               -> [{"name", "size", "modified"}]  (oldest first)
    PUT    .../v1/exports/<name>.json   -> 201, body must be a propaq-healthkit-v1 export
    GET    .../v1/exports/<name>.json   -> the export
    DELETE .../v1/exports/<name>.json   -> 204 (or 404 if already gone)
Any path prefix before /v1 is accepted, so it can live at https://example.com/propaq/.
"""

import argparse
import hmac
import json
import os
import re
import sys
import tempfile
import time
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

FORMAT = "propaq-healthkit-v1"
MAX_BYTES = 20 * 1024 * 1024
NAME_RE = re.compile(r"^[A-Za-z0-9][A-Za-z0-9._-]{0,120}\.json$")
ROUTE_RE = re.compile(r"^(?:/[^?#]*)?/v1/(ping|exports)(?:/([^/?#]+))?/?(?:\?.*)?$")


class Relay(BaseHTTPRequestHandler):
    server_version = "PropaqRelay/1"
    sys_version = ""
    protocol_version = "HTTP/1.1"

    # set by main()
    token = b""
    store = "."

    # ---- plumbing -------------------------------------------------------

    def log_message(self, fmt, *args):  # no bodies, no tokens
        sys.stderr.write("%s %s\n" % (self.client_address[0], fmt % args))

    def send(self, code, body=None, ctype="application/json"):
        data = b"" if body is None else (body if isinstance(body, bytes) else json.dumps(body).encode())
        self.send_response(code)
        if data:
            self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        if data and self.command != "HEAD":
            self.wfile.write(data)

    def error(self, code, message):
        self.send(code, {"error": message})

    def authorized(self):
        header = self.headers.get("Authorization", "")
        given = header[7:].strip().encode() if header.startswith("Bearer ") else b""
        if self.token and hmac.compare_digest(given, self.token):
            return True
        time.sleep(0.5)  # slows guessing; tokens are long and random anyway
        self.error(401, "bad or missing token")
        return False

    def route(self):
        m = ROUTE_RE.match(self.path)
        if not m:
            self.error(404, "not found")
            return None
        kind, name = m.group(1), m.group(2)
        if kind == "ping" and name is not None:
            self.error(404, "not found")
            return None
        if name is not None and not NAME_RE.match(name):
            self.error(400, "bad file name")
            return None
        return kind, name

    def path_for(self, name):
        return os.path.join(self.store, name)

    def drain(self):
        # keep the connection usable after an early error on a request with a body
        try:
            n = int(self.headers.get("Content-Length") or 0)
        except ValueError:
            n = 0
        if 0 < n <= MAX_BYTES:
            self.rfile.read(n)
        elif n:
            self.close_connection = True

    # ---- handlers -------------------------------------------------------

    def do_GET(self):
        r = self.route()
        if not r or not self.authorized():
            return
        kind, name = r
        if kind == "ping":
            return self.send(200, {"ok": True, "format": FORMAT})
        if name is None:
            items = []
            for entry in os.scandir(self.store):
                if entry.is_file() and NAME_RE.match(entry.name):
                    st = entry.stat()
                    items.append({
                        "name": entry.name,
                        "size": st.st_size,
                        "modified": datetime.fromtimestamp(st.st_mtime, timezone.utc).isoformat(),
                    })
            items.sort(key=lambda i: (i["modified"], i["name"]))
            return self.send(200, items)
        try:
            with open(self.path_for(name), "rb") as f:
                data = f.read()
        except FileNotFoundError:
            return self.error(404, "no such export")
        self.send(200, data)

    def do_PUT(self):
        r = self.route()
        if not r:
            return self.drain()
        if not self.authorized():
            return self.drain()
        kind, name = r
        if kind != "exports" or name is None:
            self.drain()
            return self.error(405, "PUT goes to /v1/exports/<name>.json")
        try:
            length = int(self.headers.get("Content-Length", ""))
        except ValueError:
            self.close_connection = True
            return self.error(411, "Content-Length required")
        if length <= 0 or length > MAX_BYTES:
            self.close_connection = True
            return self.error(413, "export must be 1 byte to %d MB" % (MAX_BYTES // 1024 // 1024))
        data = self.rfile.read(length)
        try:
            doc = json.loads(data)
            ok = isinstance(doc, dict) and doc.get("format") == FORMAT
        except ValueError:
            ok = False
        if not ok:
            return self.error(422, "not a %s export" % FORMAT)
        existed = os.path.exists(self.path_for(name))
        fd, tmp = tempfile.mkstemp(dir=self.store, prefix=".upload-")
        try:
            with os.fdopen(fd, "wb") as f:
                f.write(data)
                f.flush()
                os.fsync(f.fileno())
            os.chmod(tmp, 0o600)
            os.replace(tmp, self.path_for(name))
        except OSError:
            try:
                os.unlink(tmp)
            except OSError:
                pass
            return self.error(500, "could not store export")
        self.send(200 if existed else 201, {"name": name, "size": length})

    def do_DELETE(self):
        r = self.route()
        if not r or not self.authorized():
            return
        kind, name = r
        if kind != "exports" or name is None:
            return self.error(405, "DELETE goes to /v1/exports/<name>.json")
        try:
            os.unlink(self.path_for(name))
        except FileNotFoundError:
            return self.error(404, "no such export")
        self.send(204)

    def do_POST(self):
        self.drain()
        self.error(405, "use PUT")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dir", default=os.environ.get("PROPAQ_RELAY_DIR", "./relay-data"), help="where exports wait")
    ap.add_argument("--host", default="127.0.0.1", help="bind address (keep 127.0.0.1 behind a reverse proxy)")
    ap.add_argument("--port", type=int, default=8787)
    ap.add_argument("--token-file", help="file holding the token (else $PROPAQ_RELAY_TOKEN)")
    a = ap.parse_args(argv)

    token = open(a.token_file).read().strip() if a.token_file else os.environ.get("PROPAQ_RELAY_TOKEN", "").strip()
    if len(token) < 24:
        ap.error("set a token of at least 24 characters, e.g. python3 -c 'import secrets; print(secrets.token_urlsafe(32))'")

    os.makedirs(a.dir, mode=0o700, exist_ok=True)
    Relay.token = token.encode()
    Relay.store = os.path.abspath(a.dir)
    httpd = ThreadingHTTPServer((a.host, a.port), Relay)
    httpd.daemon_threads = True
    print("propaq relay on http://%s:%d, storing in %s" % (a.host, a.port, Relay.store), file=sys.stderr)
    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
