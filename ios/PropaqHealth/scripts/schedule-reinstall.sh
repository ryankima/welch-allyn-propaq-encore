#!/bin/bash
# Runs reinstall.sh every night at 03:30, so a free-Apple-ID install (valid 7 days)
# gets about 6 chances a week to renew. launchd runs a missed night once when the Mac wakes.
# The Mac must be awake and the iPhone reachable (cable, or same Wi-Fi with
# "Connect via network" on). To have the Mac wake itself for it (lid open, on power):
#   sudo pmset repeat wakeorpoweron MTWRFSU 03:25:00
#
#   ./scripts/schedule-reinstall.sh            install the schedule
#   ./scripts/schedule-reinstall.sh --remove   remove it
# Log: ~/Library/Logs/PropaqHealth-reinstall.log
set -euo pipefail
LABEL="local.propaqhealth.reinstall"
PLIST="$HOME/Library/LaunchAgents/$LABEL.plist"
SCRIPT="$(cd "$(dirname "$0")" && pwd)/reinstall.sh"

launchctl bootout "gui/$(id -u)/$LABEL" 2>/dev/null || true
rm -f "$PLIST"
if [[ "${1:-}" == "--remove" ]]; then echo "removed"; exit 0; fi

mkdir -p "$HOME/Library/LaunchAgents" "$HOME/Library/Logs"
cat > "$PLIST" <<PL
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>Label</key><string>$LABEL</string>
    <key>ProgramArguments</key><array><string>/bin/bash</string><string>$SCRIPT</string></array>
    <key>StartCalendarInterval</key><dict><key>Hour</key><integer>3</integer><key>Minute</key><integer>30</integer></dict>
    <key>RunAtLoad</key><true/>
    <key>StandardOutPath</key><string>$HOME/Library/Logs/PropaqHealth-reinstall.log</string>
    <key>StandardErrorPath</key><string>$HOME/Library/Logs/PropaqHealth-reinstall.log</string>
</dict>
</plist>
PL
launchctl bootstrap "gui/$(id -u)" "$PLIST"
echo "scheduled nightly at 03:30; first run now. Log: ~/Library/Logs/PropaqHealth-reinstall.log"
