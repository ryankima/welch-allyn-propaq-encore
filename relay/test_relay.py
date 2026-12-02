"""python3 -m unittest test_relay  (from this folder)"""

import json
import os
import shutil
import tempfile
import threading
import unittest
import urllib.error
import urllib.request
from http.server import ThreadingHTTPServer

import propaq_relay

TOKEN = "t" * 32
FIXTURE = os.path.join(os.path.dirname(__file__), "..", "ios", "PropaqHealth", "PropaqHealthTests", "sample_export.json")


class RelayTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dir = tempfile.mkdtemp()
        propaq_relay.Relay.token = TOKEN.encode()
        propaq_relay.Relay.store = cls.dir
        propaq_relay.time.sleep = lambda s: None
        cls.httpd = ThreadingHTTPServer(("127.0.0.1", 0), propaq_relay.Relay)
        threading.Thread(target=cls.httpd.serve_forever, daemon=True).start()
        cls.base = "http://127.0.0.1:%d/propaq" % cls.httpd.server_address[1]

    @classmethod
    def tearDownClass(cls):
        cls.httpd.shutdown()
        shutil.rmtree(cls.dir)

    def call(self, method, path, body=None, token=TOKEN):
        req = urllib.request.Request(self.base + path, data=body, method=method)
        if token:
            req.add_header("Authorization", "Bearer " + token)
        try:
            with urllib.request.urlopen(req) as r:
                return r.status, r.read()
        except urllib.error.HTTPError as e:
            return e.code, e.read()

    def test_roundtrip(self):
        export = open(FIXTURE, "rb").read()
        self.assertEqual(self.call("GET", "/v1/ping")[0], 200)
        self.assertEqual(self.call("PUT", "/v1/exports/2026-12-01_22-03-00.json", export)[0], 201)
        self.assertEqual(self.call("PUT", "/v1/exports/2026-12-01_22-03-00.json", export)[0], 200)
        code, body = self.call("GET", "/v1/exports")
        self.assertEqual(code, 200)
        self.assertEqual([i["name"] for i in json.loads(body)], ["2026-12-01_22-03-00.json"])
        code, body = self.call("GET", "/v1/exports/2026-12-01_22-03-00.json")
        self.assertEqual((code, body), (200, export))
        self.assertEqual(self.call("DELETE", "/v1/exports/2026-12-01_22-03-00.json")[0], 204)
        self.assertEqual(self.call("DELETE", "/v1/exports/2026-12-01_22-03-00.json")[0], 404)
        self.assertEqual(json.loads(self.call("GET", "/v1/exports")[1]), [])

    def test_rejects(self):
        self.assertEqual(self.call("GET", "/v1/exports", token=None)[0], 401)
        self.assertEqual(self.call("GET", "/v1/exports", token="x" * 32)[0], 401)
        self.assertEqual(self.call("PUT", "/v1/exports/a.json", b'{"format":"other"}')[0], 422)
        self.assertEqual(self.call("PUT", "/v1/exports/a.json", b"not json")[0], 422)
        self.assertEqual(self.call("PUT", "/v1/exports/..%2Fescape.json", b"{}")[0], 400)
        self.assertEqual(self.call("GET", "/v1/exports/.hidden.json")[0], 400)
        self.assertEqual(self.call("GET", "/v1/exports/a.txt")[0], 400)
        self.assertEqual(self.call("GET", "/elsewhere")[0], 404)
        self.assertEqual(os.listdir(self.dir), [])


if __name__ == "__main__":
    unittest.main()
