#!/usr/bin/env python3
"""Build game/main/sp_recomp.pk3 from the user's own RTCW game data.

The original menus and default.cfg are id Software data and are not
redistributed here. This script reads them from the installed .pk3 files,
applies our changes, and writes an override pak that loads after the
originals (see OUT_NAME for the SP pak ordering rules).

Usage: build_recomp_pk3.py [game/main directory]
"""
import os
import re
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import menuparse  # noqa: E402

# The SP filesystem only gives sp_* paks priority over the originals: it
# sorts them as zz_* (and renames any real zz_* to sp_*, so that prefix is
# unusable). "sp_recomp" sorts after "sp_pak4", and is not a 7-char
# sp_pakN name, so it skips the official-pak checksum check.
OUT_NAME = 'sp_recomp.pk3'

# ---------------------------------------------------------------------------
# Controls menu changes
# ---------------------------------------------------------------------------

# Items removed from the controls menus, by the command/cvar they edit.
REMOVE_CVARS = {
    # Look
    '+lookup', '+lookdown', '+mlook', 'centerview', 'cl_freelook',
    # Move
    'cl_run', '+speed', '+left', '+right', '+strafe', '+leanleft', '+leanright',
    # Shoot "advanced" (main menu has an Advanced page, in-game menu has
    # the same items inline)
    'weaplastused', 'weapnextinbank', 'weapprevinbank', 'cg_useWeapsForZoom',
    # Misc ("Smooth Mouse": averages two frames of mouse input; only adds
    # latency with modern high-rate mice)
    'kill', 'm_filter',
}
# Items removed by name (Advanced... button and its page).
REMOVE_NAMES = {'ctr_shoot_advanced', 'shoot_advanced'}
# Text-only label belonging to cg_useWeapsForZoom.
REMOVE_TEXTS = {'Use Weapon Cycle'}

TABS = ('look', 'move', 'shoot', 'misc')
ROW_Y0, ROW_STEP = 30, 15

# Mouse sensitivity: click to step up, right-click to step down, wraps.
SENS_VALUES = [x / 2 for x in range(1, 21)]  # 0.5 .. 10.0
SENS_HELP = 'Click to Increase, Right-Click to Decrease'


def sens_item(old):
    """Turn the sensitivity slider into a cycling multi-value item."""
    lst = ' '.join('"%.1f" %g' % (v, v) for v in SENS_VALUES)
    body = old.body
    body = re.sub(r'ITEM_TYPE_SLIDER', 'ITEM_TYPE_MULTI', body)
    body = re.sub(r'cvarfloat[ \t]+"sensitivity"[^\r\n]*',
                  'cvar "sensitivity"\r\n\t\tcvarFloatList { %s }' % lst, body)
    return body


def patch_menu(src):
    its = menuparse.items(src)
    repl = {}  # item index -> new body ('' deletes)
    for i, it in enumerate(its):
        if (it.cvar in REMOVE_CVARS or it.name in REMOVE_NAMES
                or it.text in REMOVE_TEXTS):
            repl[i] = ''
        elif it.field('cvarfloat') and '"sensitivity"' in it.field('cvarfloat'):
            repl[i] = sens_item(it)
        elif it.name == 'slider_message':
            repl[i] = re.sub(r'text "[^"]*"', 'text "%s"' % SENS_HELP, it.body)

    # Re-layout each tab so the remaining rows are contiguous.
    for tab in TABS:
        # Remaining (not deleted) rows of this tab; y < 20 is the tab title.
        rows = [(i, it) for i, it in enumerate(its)
                if it.name == tab and repl.get(i, it.body) != ''
                and it.rect and it.rect[1] >= 20]
        ys = sorted({it.rect[1] for _, it in rows})
        newy = {y: ROW_Y0 + ROW_STEP * k for k, y in enumerate(ys)}
        for i, it in rows:
            body = repl.get(i, it.body)
            r = it.rect
            body = re.sub(r'(^[ \t]*rect[ \t]+)[^\r\n]*',
                          lambda m: '%s%g %g %g %g' % (m.group(1), r[0], newy[r[1]], r[2], r[3]),
                          body, count=1, flags=re.M)
            repl[i] = body

    out, pos = [], 0
    for i, it in enumerate(its):
        if i in repl:
            out.append(src[pos:it.start])
            out.append(repl[i])
            pos = it.end
    out.append(src[pos:])
    return ''.join(out)


# ---------------------------------------------------------------------------
# default.cfg changes
# ---------------------------------------------------------------------------

UNBIND_CMDS = {'+lookup', '+lookdown', '+mlook', 'centerview', '+speed',
               '+left', '+right', '+strafe', '+leanleft', '+leanright', 'kill'}
FORCE_CVARS = {'cl_freelook': '1', 'cl_run': '1', 'm_filter': '0'}


def patch_default_cfg(src):
    lines = []
    for line in src.splitlines(keepends=True):
        m = re.match(r'\s*bind\s+\S+\s+"?([^"\r\n]+?)"?\s*$', line)
        if m and m.group(1).strip() in UNBIND_CMDS:
            continue
        lines.append(line)
    out = ''.join(lines)
    for k, v in FORCE_CVARS.items():
        out, n = re.subn(r'(?m)^seta %s "[^"]*"' % k, 'seta %s "%s"' % (k, v), out)
        if not n:
            out += '\r\nseta %s "%s"' % (k, v)
    return out


# ---------------------------------------------------------------------------
# Options screen (setup.menu) changes
# ---------------------------------------------------------------------------

# Remove the DEFAULTS button and its hover hint.
SETUP_REMOVE = {'defaults', 'message_default'}
# Re-space the remaining top buttons over the original span (x 35..606).
# Widths are the rendered text widths at textscale .25, so the hit area
# matches the label.
SETUP_TABS = [('controls', 71), ('system', 53), ('gameoptions', 100), ('modoptions', 38)]
SETUP_SPAN = (35, 606)


def patch_setup_menu(src):
    its = menuparse.items(src)
    gap = ((SETUP_SPAN[1] - SETUP_SPAN[0]) - sum(w for _, w in SETUP_TABS)) / (len(SETUP_TABS) - 1)
    xs, x = {}, SETUP_SPAN[0]
    for name, w in SETUP_TABS:
        xs[name] = (round(x), w)
        x += w + gap
    out, pos = [], 0
    for it in its:
        name = (it.name or '').split()[0] if it.name else None
        if name in SETUP_REMOVE:
            new = ''
        elif name in xs:
            r = it.rect
            nx, w = xs[name]
            new = re.sub(r'(^[ \t]*rect[ \t]+)[^\r\n]*',
                         lambda m: '%s%g %g %g %g ' % (m.group(1), nx, r[1], w, r[3]),
                         it.body, count=1, flags=re.M)
        else:
            continue
        out.append(src[pos:it.start])
        out.append(new)
        pos = it.end
    out.append(src[pos:])
    return ''.join(out)


# ---------------------------------------------------------------------------

FILES = {
    'ui/controls.menu': patch_menu,
    'ui/ingame_controls.menu': patch_menu,
    'ui/setup.menu': patch_setup_menu,
    'default.cfg': patch_default_cfg,
}


def read_from_paks(main_dir, path):
    """Return a file's contents from the highest-priority original pak."""
    paks = sorted(f for f in os.listdir(main_dir)
                  if f.lower().endswith('.pk3') and f != OUT_NAME)
    for pak in reversed(paks):
        with zipfile.ZipFile(os.path.join(main_dir, pak)) as z:
            for n in z.namelist():
                if n.lower() == path.lower():
                    return z.read(n).decode('latin-1'), pak
    raise SystemExit('%s not found in any pak in %s' % (path, main_dir))


def main():
    # recomp/tools/ -> repository root
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    main_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join(root, 'game', 'main')
    out_path = os.path.join(main_dir, OUT_NAME)
    tmp = out_path + '.tmp'
    with zipfile.ZipFile(tmp, 'w', zipfile.ZIP_DEFLATED) as z:
        for path, fn in FILES.items():
            src, pak = read_from_paks(main_dir, path)
            z.writestr(path, fn(src).encode('latin-1'))
            print('patched %-26s (from %s)' % (path, pak))
    os.replace(tmp, out_path)
    print('wrote', out_path)


if __name__ == '__main__':
    main()
