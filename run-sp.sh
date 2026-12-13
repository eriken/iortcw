#!/bin/bash
# Run the game (native arm64 build) with the GOG game data in ./game.
# Extra arguments go to the engine, e.g. ./run-sp.sh +set r_fullscreen 0
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT/build/release-darwin-arm64" 2>/dev/null \
	|| { echo "Build first: make ARCH=arm64" >&2; exit 1; }
exec ./iowolfsp.arm64 +set fs_basepath "$ROOT/game" "$@"
