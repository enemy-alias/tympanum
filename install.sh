#!/bin/bash
# Installs the newest Tympanum build (AU and VST3) for the current user.
# Run in Terminal:  curl -fsSL https://raw.githubusercontent.com/enemy-alias/tympanum/main/install.sh | bash
# A file fetched with curl is not quarantined by macOS, so no "Open Anyway" step is needed.
set -e
BASE="https://github.com/enemy-alias/tympanum/releases/latest/download"
COMP="$HOME/Library/Audio/Plug-Ins/Components"
VST3="$HOME/Library/Audio/Plug-Ins/VST3"
TMP="$(mktemp -d)"
mkdir -p "$COMP" "$VST3"
echo "Downloading Tympanum..."
curl -fsSL "$BASE/TYMPANUM-AU.zip" -o "$TMP/au.zip"
curl -fsSL "$BASE/TYMPANUM-VST3.zip" -o "$TMP/vst3.zip"
# replace only Tympanum; other instruments keep their installed bundles
rm -rf "$COMP/Tympanum.component" "$VST3/Tympanum.vst3"
ditto -x -k "$TMP/au.zip" "$COMP/"
ditto -x -k "$TMP/vst3.zip" "$VST3/"
xattr -dr com.apple.quarantine "$COMP/Tympanum.component" "$VST3/Tympanum.vst3" 2>/dev/null || true
rm -rf "$TMP"
# make macOS read the plug-in list again
killall -9 AudioComponentRegistrar 2>/dev/null || true
echo "Checking the plug-in..."
if auval -v aumu Tymp Intm > /tmp/tympanum-auval.txt 2>&1 && grep -q "AU VALIDATION SUCCEEDED" /tmp/tympanum-auval.txt; then
  echo "Tympanum $(defaults read "$COMP/Tympanum.component/Contents/Info" CFBundleShortVersionString 2>/dev/null) installed and validated. Open Logic."
else
  echo "Installed, but the check failed. The last lines of the report:"; tail -8 /tmp/tympanum-auval.txt
  exit 1
fi

