#!/bin/bash
# Compiles and tests the platform-independent core (ExportModel.swift, SessionStore.swift
# and the unit tests) with a Swift toolchain on Linux or macOS, without Xcode.
# SwiftUI/HealthKit/Charts files need Xcode and are not covered.
#   ./scripts/linux-check.sh            (needs `swift` on PATH)
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
PKG="$(mktemp -d)"
trap 'rm -rf "$PKG"' EXIT
mkdir -p "$PKG/Sources/PropaqHealth" "$PKG/Tests/PropaqHealthTests"
ln -s "$ROOT/PropaqHealth/ExportModel.swift" "$ROOT/PropaqHealth/SessionStore.swift" "$PKG/Sources/PropaqHealth/"
ln -s "$ROOT/PropaqHealthTests/ExportModelTests.swift" "$ROOT/PropaqHealthTests/sample_export.json" "$PKG/Tests/PropaqHealthTests/"
cat > "$PKG/Package.swift" <<'PK'
// swift-tools-version:5.9
import PackageDescription
let package = Package(
    name: "PropaqHealth",
    targets: [
        .target(name: "PropaqHealth"),
        .testTarget(name: "PropaqHealthTests", dependencies: ["PropaqHealth"], exclude: ["sample_export.json"]),
    ]
)
PK
cd "$PKG" && swift test
