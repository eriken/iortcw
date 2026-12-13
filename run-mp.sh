#!/bin/bash
# Run the MP game (native arm64 build) with the GOG game data in ./game.
# Extra arguments go to the engine, e.g. ./run-mp.sh +set r_fullscreen 0
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT/MP/build/release-darwin-arm64" 2>/dev/null \
	|| { echo "Build first: make -C MP ARCH=arm64" >&2; exit 1; }
exec ./iowolfmp.arm64 +set fs_basepath "$ROOT/game" "$@"
