# rtcw-recomp

Return to Castle Wolfenstein running natively on Apple Silicon macOS. This
repository is a fork of [iortcw](https://github.com/iortcw/iortcw); the
engine source is at the top level as upstream has it, and everything specific
to this project lives in `recomp/`. Game data comes from the GOG release.

All commands below run from the repository root.

## Setup

1. Clone:

       git clone git@github.com:eriken/iortcw.git rtcw-recomp
       cd rtcw-recomp

2. Build the engine (Xcode command line tools required):

       (cd SP && make -j$(sysctl -n hw.ncpu) ARCH=arm64)
       (cd MP && make -j$(sysctl -n hw.ncpu) ARCH=arm64)

3. Extract the game data from the GOG installer into `game/main/`
   (ignored by git):

       innoextract -d /tmp/rtcw-gog -I app/Main setup_return_to_castle_wolfenstein_2.0.0.2.exe
       mkdir -p game/main
       mv /tmp/rtcw-gog/app/Main/*.pk3 /tmp/rtcw-gog/app/Main/scripts game/main/

   The GOG data already includes the 1.41 patch. From iortcw's
   `patch-data-141.zip` only `main/rotate.cfg` (MP map rotation) is new.

4. Build the override pak with our menu/config changes:

       python3 recomp/tools/build_recomp_pk3.py

   This reads the original menus and `default.cfg` from your own paks,
   patches them, and writes `game/main/sp_recomp.pk3`. No id data is
   stored in this repo; rerun after changing the script.

## Changes in sp_recomp.pk3

Controls menu (main menu and in-game):
- Removed and unbound: Lookup, Look Down, Mouse Look, Centerview, Run/Walk,
  Turn Left/Right, Strafe, Lean Left/Right, Cyanide.
- Removed and forced on: Free Look, Always Run.
- Removed and forced off: Smooth Mouse (`m_filter`).
- Removed the Shoot "Advanced..." page (and the same items in the in-game
  menu).
- Mouse Sensitivity is a 0.5-10.0 value in 0.5 steps: click to increase,
  right-click to decrease, wraps around.

Options screen:
- Removed the DEFAULTS button; the other four buttons are re-spaced.

Existing configs: `wolfconfig.cfg` overrides `default.cfg`, so binds already
saved there must be removed by hand (or delete `wolfconfig.cfg` to start
from the patched defaults).

## Run

    recomp/run-sp.sh +set r_fullscreen 0     # single player
    recomp/run-mp.sh                          # multiplayer

Extra arguments are passed to the engine. Useful ones:
`+set cl_renderer rend2`, `+set r_mode -2` (native resolution),
`+set s_alCapture 0` (don't open the microphone).

Settings and saves: `~/Library/Application Support/RTCW/main/`.

## Notes

Engine changes in this fork (on top of upstream iortcw):
- Fix the bundled zlib/FreeType headers so the code builds against current
  macOS SDKs.
- SP: DEFAULTS takes key binds from `default.cfg` instead of a hard-coded
  table (the button itself is removed from the menu by `sp_recomp.pk3`).

Other:
- The MP dedicated server forces `dedicated 2` and heartbeats the public
  master servers.
