# Propaq Health relay

A mailbox on your own server between the PC and the iPhone, for when iCloud Drive isn't an option:

```
propaq_monitor (PC) ──PUT──▶ https://your.domain/propaq ◀──GET, DELETE── Propaq Health (iPhone) ──▶ Apple Health
```

* One file, `propaq_relay.py`: Python 3.8+ standard library only, about 200 lines, nothing to `pip install`.
* Keeps an export only until the phone has saved its readings to Health, then the phone deletes it.
  The PC keeps its own copy in `health_outbox/uploaded/`.
* One shared secret token. Uploads are checked to be Propaq exports, and file names are restricted
  to `[A-Za-z0-9._-]+.json`, max 20 MB.
* Listens on `127.0.0.1:8787` only. Your existing nginx or Caddy provides HTTPS. The iPhone requires HTTPS, and
  this is health data, so don't expose it over plain HTTP.

## Install

On the server (Raspberry Pi OS, Debian, Ubuntu), from a checkout of this repo:

```sh
cd relay && sudo ./install.sh your.domain
```

It installs and starts the service, generates the token, and checks that the relay answers locally.
It then prints the block to paste into the web server it finds (Caddy, nginx or Apache).
Finally it prints the exact `relay.json` for the PC and the values for the iPhone. Re-running it keeps the token.

### By hand

```sh
# as root
useradd --system --no-create-home --shell /usr/sbin/nologin propaq-relay
install -d -m 755 /opt/propaq-relay
install -m 644 propaq_relay.py /opt/propaq-relay/
install -d -m 750 -g propaq-relay /etc/propaq-relay
python3 -c 'import secrets; print(secrets.token_urlsafe(32))' > /etc/propaq-relay/token
chgrp propaq-relay /etc/propaq-relay/token && chmod 640 /etc/propaq-relay/token
cat /etc/propaq-relay/token            # you'll paste this into the PC and the phone

install -m 644 propaq-relay.service /etc/systemd/system/
systemctl daemon-reload && systemctl enable --now propaq-relay
curl -s -H "Authorization: Bearer $(cat /etc/propaq-relay/token)" http://127.0.0.1:8787/v1/ping
# -> {"ok": true, "format": "propaq-healthkit-v1"}
```

### Put it behind HTTPS

Any path works. These examples use `/propaq` on a domain you already serve.

**Caddy** (inside your existing site block):
```
handle /propaq/* {
    request_body { max_size 20MB }
    reverse_proxy 127.0.0.1:8787
}
```

**nginx** (inside your existing `server { listen 443 ssl; ... }` block):
```
location /propaq/ {
    proxy_pass http://127.0.0.1:8787;
    client_max_body_size 20m;
    proxy_set_header Host $host;
    proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;
}
```

Then check from anywhere: `curl -s -H "Authorization: Bearer <token>" https://your.domain/propaq/v1/ping`.

## Connect the PC

Create `Documents\PropaqMonitor\relay.json`:

```json
{ "url": "https://your.domain/propaq", "token": "<the token>" }
```

propaq_monitor uploads any export waiting in `health_outbox` within 30 s, and once after each recording.
It moves each uploaded file to `health_outbox\uploaded\`. If the server is unreachable it retries every 5 minutes.
Progress appears in the app's message list. To test once from a terminal:
`propaq_monitor.exe --relay > relay.txt 2>&1`, then read `relay.txt`. The release build has no console window, so output must be redirected to a file.

## Connect the iPhone

In Propaq Health › Server, enter `https://your.domain/propaq` and the token, then tap *Check & save*.
The token is stored in the iPhone Keychain, on that device only.

## API

All routes need `Authorization: Bearer <token>`. Any path prefix before `/v1` is accepted.

| method | path | result |
|---|---|---|
| GET | `/v1/ping` | `{"ok": true, "format": "propaq-healthkit-v1"}` |
| GET | `/v1/exports` | `[{"name", "size", "modified"}]`, oldest first |
| PUT | `/v1/exports/<name>.json` | 201 new / 200 replaced; 422 if not a `propaq-healthkit-v1` export |
| GET | `/v1/exports/<name>.json` | the export |
| DELETE | `/v1/exports/<name>.json` | 204, or 404 if already gone |

Tests: `cd relay && python3 -m unittest test_relay`.
