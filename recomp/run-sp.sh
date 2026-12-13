#!/bin/bash
# Launch iortcw SP (native arm64) using the GOG data in <repo>/game
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT/SP/build/release-darwin-arm64" || { echo "Build SP first: cd SP && make ARCH=arm64" >&2; exit 1; }
exec ./iowolfsp.arm64 +set fs_basepath "$ROOT/game" "$@"
