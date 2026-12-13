#!/bin/bash
# Launch iortcw MP (native arm64) using the GOG data in <repo>/game
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT/MP/build/release-darwin-arm64" || { echo "Build MP first: cd MP && make ARCH=arm64" >&2; exit 1; }
exec ./iowolfmp.arm64 +set fs_basepath "$ROOT/game" "$@"
