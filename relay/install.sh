#!/usr/bin/env bash
# Installs the Propaq Health relay on this machine (Raspberry Pi OS, Debian, Ubuntu).
#
#   cd relay && sudo ./install.sh your.domain
#
# Safe to re-run: it updates the script and keeps the existing token.
# It does NOT edit your web server config. It prints the block to add
# for the web server it finds, and you paste that in yourself.
set -euo pipefail

DOMAIN="${1:-your.domain}"
PREFIX="/propaq"
PORT=8787
HERE="$(cd "$(dirname "$0")" && pwd)"

[[ $EUID -eq 0 ]] || { echo "run with sudo"; exit 1; }
command -v python3 >/dev/null || { echo "python3 is required (apt install python3)"; exit 1; }
python3 -c 'import sys; sys.exit(sys.version_info < (3, 8))' || { echo "python3 >= 3.8 required"; exit 1; }

id propaq-relay &>/dev/null || useradd --system --no-create-home --shell /usr/sbin/nologin propaq-relay
install -d -m 755 /opt/propaq-relay
install -m 644 "$HERE/propaq_relay.py" /opt/propaq-relay/
install -d -m 750 -g propaq-relay /etc/propaq-relay
if [[ ! -s /etc/propaq-relay/token ]]; then
    python3 -c 'import secrets; print(secrets.token_urlsafe(32))' > /etc/propaq-relay/token
    echo "generated a new token"
fi
chgrp propaq-relay /etc/propaq-relay/token
chmod 640 /etc/propaq-relay/token
install -m 644 "$HERE/propaq-relay.service" /etc/systemd/system/
systemctl daemon-reload
systemctl enable propaq-relay >/dev/null 2>&1
systemctl restart propaq-relay

TOKEN="$(cat /etc/propaq-relay/token)"
for _ in 1 2 3 4 5 6 7 8 9 10; do
    if curl -fsS -H "Authorization: Bearer $TOKEN" "http://127.0.0.1:$PORT/v1/ping" >/dev/null 2>&1; then break; fi
    sleep 0.5
done
if curl -fsS -H "Authorization: Bearer $TOKEN" "http://127.0.0.1:$PORT/v1/ping" >/dev/null 2>&1; then
    echo "relay running on 127.0.0.1:$PORT"
else
    echo "relay did not start; see: journalctl -u propaq-relay -n 50"
    exit 1
fi

active() { systemctl is-active --quiet "$1" 2>/dev/null; }
echo
echo "==================== web server ===================="
if active caddy; then
    echo "Caddy found. Inside the '$DOMAIN {' block of /etc/caddy/Caddyfile add:"
    cat <<EOF

    handle $PREFIX/* {
        request_body { max_size 20MB }
        reverse_proxy 127.0.0.1:$PORT
    }

then: sudo systemctl reload caddy
EOF
elif active nginx; then
    echo "nginx found. Inside the 'server { listen 443 ssl; server_name $DOMAIN; ... }' block"
    echo "(grep -rl $DOMAIN /etc/nginx/ finds the file) add:"
    cat <<EOF

    location $PREFIX/ {
        proxy_pass http://127.0.0.1:$PORT;
        client_max_body_size 20m;
        proxy_set_header Host \$host;
        proxy_set_header X-Forwarded-For \$proxy_add_x_forwarded_for;
    }

then: sudo nginx -t && sudo systemctl reload nginx
EOF
elif active apache2; then
    echo "Apache found. Enable the proxy modules:  sudo a2enmod proxy proxy_http"
    echo "Inside the '<VirtualHost *:443>' for $DOMAIN (grep -rl $DOMAIN /etc/apache2/sites-enabled/) add:"
    cat <<EOF

    ProxyPass        $PREFIX/ http://127.0.0.1:$PORT/
    ProxyPassReverse $PREFIX/ http://127.0.0.1:$PORT/
    <Location $PREFIX/>
        LimitRequestBody 20971520
    </Location>

then: sudo apachectl configtest && sudo systemctl reload apache2
EOF
else
    echo "No running caddy/nginx/apache2 found. See README.md (relay/) for the proxy config,"
    echo "or tell me what serves $DOMAIN on this machine."
fi

cat <<EOF

==================== then check ====================
curl -s -H "Authorization: Bearer $TOKEN" https://$DOMAIN$PREFIX/v1/ping
  -> {"ok": true, "format": "propaq-healthkit-v1"}

==================== PC ====================
Documents\\PropaqMonitor\\relay.json:
{ "url": "https://$DOMAIN$PREFIX", "token": "$TOKEN" }

==================== iPhone (Propaq Health > Server) ====================
URL:   https://$DOMAIN$PREFIX
Token: $TOKEN
EOF
