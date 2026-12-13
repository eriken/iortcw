# rtcw-recomp

Return to Castle Wolfenstein (2001), updated to build and run natively on
modern macOS / Apple Silicon, with reworked menus and controls. Single
player only: the multiplayer game has been removed.

Based on [iortcw](https://github.com/iortcw/iortcw), the community port of
id Software's GPL source release. Upstream has been inactive since 2019; this
repository is developed independently and does not aim to stay compatible
with it. The original iortcw README is kept as
[README.iortcw.md](README.iortcw.md).

You need your own copy of the game: this repository contains no game data.
The setup below uses the GOG release.

## Build

Requires the Xcode command line tools.

    make -j$(sysctl -n hw.ncpu) ARCH=arm64

Binaries land in `build/release-darwin-arm64/`. The build also installs
the game data files written for this project (`main/`, see below) next to
the binaries.

## Game data

Extract `Main/` from the GOG installer into `game/main/` (ignored by git):

    brew install innoextract
    innoextract -d /tmp/rtcw-gog -I app/Main setup_return_to_castle_wolfenstein_2.0.0.2.exe
    mkdir -p game/main
    mv /tmp/rtcw-gog/app/Main/pak0.pk3 /tmp/rtcw-gog/app/Main/sp_pak*.pk3 game/main/

The GOG data already includes the 1.41 patch. Only `pak0.pk3` and the
`sp_pak*.pk3` files are needed; the rest of `Main/` is multiplayer data.

## Run

    ./run-sp.sh
    ./run-sp.sh +set r_fullscreen 1 +set r_mode -2  # native resolution, fullscreen

Extra arguments go to the engine. Settings and saves are in
`~/Library/Application Support/RTCW/main/`.

## Changes from the original game

Engine:
- Builds against current macOS SDKs (fixes in the bundled zlib/FreeType).
- Free look and always-run are fixed behaviour; the `cl_freelook` and
  `cl_run` settings are gone (`+speed`, if bound, walks).
- Mouse smoothing (`m_filter`) is removed; mouse input is always raw.
- Restoring defaults takes key bindings from `default.cfg`.
- rend2 is the only renderer; the original opengl1 renderer is removed.
- The multiplayer game is removed; the single player source tree is the
  repository root.

Menus and configuration (`main/`):
- Our own `default.cfg`, replacing the original: no binds for keyboard
  look, mouse look, centerview, run/walk, turn, strafe, lean or cyanide.
- Options screen (`ui/setup.menu`): CONTROLS, SYSTEM, GAME OPTIONS, MODS;
  the DEFAULTS button is gone.
- Controls panel (`ui/controls.h`, shared by `ui/controls.menu` and
  `ui/ingame_controls.menu`): only the controls above remain, the Shoot
  "Advanced" page is gone, and Mouse Sensitivity cycles from 0.5 to 10.0 in
  0.5 steps (click: next, right-click: previous).

## Game data written for this project

Files in `main/` are our own replacements for files from the original
game data. The build copies them next to the binaries; that directory is
searched before the game's .pk3 files, so a file there replaces the
original of the same name. Screens we have not reworked still come from
the original data. Menus use `#include "ui/menudef.h"` and `#define`
macros (the UI precompiler supports parameters and `\` continuation).

Never commit files taken from the game's .pk3 files.

## License

GPLv3, see [LICENCE.md](LICENCE.md). Return to Castle Wolfenstein game data
is not covered and is not included.
