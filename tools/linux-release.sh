# Title metadata and payload requirements for the engine release driver.
APP_NAME="StarFox"
RELEASE_SLUG="StarFoxSNESRecomp"        # matches the windows zip prefix
CMAKE_TARGET="StarFoxSNESRecomp"
ROM_EXTS="sfc smc"
EXTRA_ARGS=""
REGEN_CMD="bash tools/regen.sh --no-tests"
PREBUILD_CMD=""
POSTBUILD_CMD=""
BOXART="recomp/launcher/boxart.tga"          # AppImage icon source (optional)
EXTRA_PAYLOAD=()                             # repo-relative files -> usr/bin/
# Enhanced widescreen and Arwing64 are built-in launcher features; no external
# mod-package catalog is required.
REQUIRED_MOD_MANIFESTS=()
PROD_CMAKE_FLAGS=( -DSNESRECOMP_ENABLE_TRACE=OFF )
DEBUG_CMAKE_FLAGS=( -DSNESRECOMP_ENABLE_TRACE=ON )

MOD_CATALOG_DIRS=(.)
stage_game_payload() {
  cp "$REPO/README.md" "$REPO/LICENSE" "$APPDIR/usr/bin/"
  mkdir -p "$APPDIR/usr/bin/docs/images"
  cp "$REPO"/docs/*.md "$APPDIR/usr/bin/docs/"
  cp "$REPO"/docs/images/*.png "$APPDIR/usr/bin/docs/images/"
}
check_game_payload() { python3 "$REPO/tools/check_release_payload.py" "$APPDIR"; }
