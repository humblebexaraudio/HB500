#!/usr/bin/env bash
# Builds a signed Mission Pre .ipa (app + AUv3 extension) for iPhone and iPad.
#   TEAM_ID=ABCDE12345 ./installer/ios/build_ios.sh                    # development, your own devices
#   TEAM_ID=ABCDE12345 METHOD=app-store ./installer/ios/build_ios.sh   # TestFlight / App Store
set -euo pipefail
: "${TEAM_ID:?Set TEAM_ID to your Apple Developer team ID}"
METHOD="${METHOD:-development}"
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
BUILD="$ROOT/build-ios"

cmake -S "$ROOT" -B "$BUILD" -G Xcode -DCMAKE_SYSTEM_NAME=iOS \
      -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM="$TEAM_ID" \
      -DCMAKE_XCODE_ATTRIBUTE_CODE_SIGN_STYLE=Automatic

xcodebuild -project "$BUILD/MissionPre.xcodeproj" -scheme MissionPre_Standalone \
           -configuration Release -destination "generic/platform=iOS" \
           -archivePath "$BUILD/MissionPre.xcarchive" -allowProvisioningUpdates archive

sed -e "s/__TEAM_ID__/$TEAM_ID/" -e "s/__METHOD__/$METHOD/" "$ROOT/installer/ios/ExportOptions.plist" > "$BUILD/ExportOptions.plist"
xcodebuild -exportArchive -archivePath "$BUILD/MissionPre.xcarchive" \
           -exportOptionsPlist "$BUILD/ExportOptions.plist" -exportPath "$ROOT/dist/ios" -allowProvisioningUpdates
echo "Created $(ls "$ROOT"/dist/ios/*.ipa)"
