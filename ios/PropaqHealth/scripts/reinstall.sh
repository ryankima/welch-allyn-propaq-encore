#!/bin/bash
# Rebuilds Propaq Health and installs it on your iPhone over the cable or Wi-Fi.
# With a free Apple ID each install is valid for 7 days, and running this renews it.
# App data (sessions, settings, token) is kept, because it is an in-place update.
#
#   ./scripts/reinstall.sh                (settings from scripts/local.env)
#
# Needs: Xcode signed in to your Apple ID (Settings > Accounts), XcodeGen, and the
# phone unlocked once and trusted. For Wi-Fi installs, enable "Connect via network"
# for the phone in Xcode > Window > Devices and Simulators.
set -euo pipefail
cd "$(dirname "$0")/.."
[[ -f scripts/local.env ]] && source scripts/local.env
: "${PROPAQ_DEVICE:?set PROPAQ_DEVICE in scripts/local.env (see local.env.example)}"
BUNDLE_ID="${PROPAQ_BUNDLE_ID:-com.example.propaqhealth}"
TEAM="${PROPAQ_TEAM:-}"
if [[ -z "$TEAM" ]]; then
    TEAM=$(security find-certificate -c "Apple Development" -p 2>/dev/null \
        | openssl x509 -noout -subject 2>/dev/null | sed -n 's/.*OU *= *\([A-Z0-9]\{10\}\).*/\1/p' | head -1)
    [[ -n "$TEAM" ]] || { echo "Couldn't find your team ID; set PROPAQ_TEAM in scripts/local.env"; exit 1; }
fi
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"   # launchd starts with a bare PATH

echo "$(date '+%F %T') building for $PROPAQ_DEVICE (team $TEAM, $BUNDLE_ID)"
xcodegen generate --quiet
xcodebuild -project PropaqHealth.xcodeproj -scheme PropaqHealth -configuration Release \
    -destination "generic/platform=iOS" -derivedDataPath build \
    -allowProvisioningUpdates \
    DEVELOPMENT_TEAM="$TEAM" PRODUCT_BUNDLE_IDENTIFIER="$BUNDLE_ID" \
    build -quiet
xcrun devicectl device install app --device "$PROPAQ_DEVICE" build/Build/Products/Release-iphoneos/PropaqHealth.app
echo "$(date '+%F %T') installed; valid for about 7 more days"
