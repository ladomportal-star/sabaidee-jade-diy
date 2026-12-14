#!/usr/bin/env bash
# Reproducible Sabaidee Bitcoin firmware build.
#
# Run INSIDE the pinned jade_builder image, with this repo mounted at /builds/sabaidee/jade
# (the path is baked into the firmware, so it must be the same for everyone):
#
#   docker run --rm -v "$PWD":/builds/sabaidee/jade \
#     blockstream/jade_builder@sha256:cbf0aabee7513dc8cad8f1d69a5e00f5b73bcd0965a44254627c0de4bfc8c4f2 \
#     bash /builds/sabaidee/jade/tools/sabaidee_build.sh
#
# Output in dist/:
#   sabaidee-tdisplays3.bin      full image for the web installer / esptool (offset 0x0)
#   sabaidee-tdisplays3-app.bin  app only, for OTA updates
#   SHA256SUMS, VERSION
set -euo pipefail

CONFIG="${1:-configs/sdkconfig_display_ttgo_tdisplays3.defaults}"
NAME="${2:-sabaidee-tdisplays3}"
SRC=/builds/sabaidee/jade

cd "$SRC"
git config --global --add safe.directory "$SRC"
pushd /opt/esp/idf >/dev/null && . ./export.sh >/dev/null && popd >/dev/null

rm -rf build sdkconfig dist

# Wallet apps (Green, Sparrow, Electrum, HWI/Specter/Nunchuk) parse the firmware version and refuse
# anything that isn't Jade-style "X.Y.Z[-N-gHASH]". ESP-IDF takes it from `git describe --tags`, so the
# Blockstream release tag we are based on (e.g. 1.0.42) must be present - never ship a bare commit hash.
JADE_VERSION_RE='^[0-9]+\.[0-9]+\.[0-9]+(-.*)?$'
FW_VERSION=$(git describe --tags --always --dirty)
if ! [[ "$FW_VERSION" =~ $JADE_VERSION_RE ]]; then
    echo "Release tags missing (a GitHub fork doesn't copy them) - fetching Blockstream Jade tags..."
    git fetch --quiet --no-recurse-submodules https://github.com/Blockstream/Jade.git 'refs/tags/*:refs/tags/*' || true
    FW_VERSION=$(git describe --tags --always --dirty)
fi
echo "Firmware version: $FW_VERSION"
if ! [[ "$FW_VERSION" =~ $JADE_VERSION_RE ]]; then
    echo "ERROR: firmware version '$FW_VERSION' is not X.Y.Z[-...]: wallet apps would refuse to connect." >&2
    echo "       Fetch the Jade release tags first, e.g.: git fetch https://github.com/Blockstream/Jade.git 'refs/tags/*:refs/tags/*'" >&2
    exit 1
fi
python3 tools/check_logos.py   # an oversize logo would crash at boot
python3 tools/mk_lao_strings.py   # validate + regenerate Lao strings (build shows -dirty if out of date)
cp "$CONFIG" sdkconfig.defaults
idf.py set-target esp32s3
idf.py all

mkdir -p dist
(cd build && python -m esptool --chip esp32s3 merge_bin -o "../dist/${NAME}.bin" @flash_args)
cp build/jade.bin "dist/${NAME}-app.bin"
git describe --tags --always --dirty > dist/VERSION
(cd dist && sha256sum "${NAME}.bin" "${NAME}-app.bin" > SHA256SUMS)

echo "=== Sabaidee build $(cat dist/VERSION) ==="
cat dist/SHA256SUMS
