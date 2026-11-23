#!/usr/bin/env bash
# Builds dist/MissionPre-1.0.0-macOS.pkg from a Release build.
# Optional signing/notarization (paid Apple Developer account):
#   APP_CERT="Developer ID Application: Your Name (TEAMID)"
#   INST_CERT="Developer ID Installer: Your Name (TEAMID)"
#   NOTARY_PROFILE="missionpre-notary"   # from: xcrun notarytool store-credentials missionpre-notary
set -euo pipefail

VERSION="1.0.0"
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
BUILD="${BUILD_DIR:-$ROOT/build}/MissionPre_artefacts/Release"
OUT="$ROOT/dist"
WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT

AU="$BUILD/AU/Mission Pre.component"
VST3="$BUILD/VST3/Mission Pre.vst3"
GUIDE="$ROOT/docs/Mission Pre User Guide.pdf"
for f in "$AU" "$VST3" "$GUIDE"; do
  [ -e "$f" ] || { echo "Missing: $f  (build Release first, see README)"; exit 1; }
done

mkdir -p "$WORK/au" "$WORK/vst3" "$WORK/guide/Humble Bexar Audio" "$OUT"
cp -R "$AU" "$WORK/au/"
cp -R "$VST3" "$WORK/vst3/"
cp "$GUIDE" "$WORK/guide/Humble Bexar Audio/"

if [ -n "${APP_CERT:-}" ]; then
  for b in "$WORK/au/Mission Pre.component" "$WORK/vst3/Mission Pre.vst3"; do
    codesign --force --deep --timestamp --options runtime --sign "$APP_CERT" "$b"
  done
fi

ID="com.humblebexaraudio.missionpre"
pkgbuild --root "$WORK/au"    --install-location "/Library/Audio/Plug-Ins/Components" --identifier "$ID.au"    --version "$VERSION" "$WORK/au.pkg"
pkgbuild --root "$WORK/vst3"  --install-location "/Library/Audio/Plug-Ins/VST3"       --identifier "$ID.vst3"  --version "$VERSION" "$WORK/vst3.pkg"
pkgbuild --root "$WORK/guide" --install-location "/Applications"                      --identifier "$ID.guide" --version "$VERSION" "$WORK/guide.pkg"

PKG="$OUT/MissionPre-$VERSION-macOS.pkg"
SIGN_ARGS=()
[ -n "${INST_CERT:-}" ] && SIGN_ARGS=(--sign "$INST_CERT")
productbuild --distribution "$ROOT/installer/macos/distribution.xml" \
             --resources "$ROOT/installer/macos/resources" \
             --package-path "$WORK" ${SIGN_ARGS[@]+"${SIGN_ARGS[@]}"} "$PKG"

if [ -n "${NOTARY_PROFILE:-}" ] && [ -n "${INST_CERT:-}" ]; then
  xcrun notarytool submit "$PKG" --keychain-profile "$NOTARY_PROFILE" --wait
  xcrun stapler staple "$PKG"
fi
echo "Created $PKG"
