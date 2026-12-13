"""Minimal parser for id Tech 3 / RTCW .menu files.

Finds top-level-ish ``itemDef { ... }`` blocks (skipping commented-out ones)
and exposes their key fields so a patch script can delete, rewrite or
re-layout items while leaving the rest of the file byte-for-byte intact.
"""
import re


def _mask(src):
    """Return a list of booleans: True where a char is inside a comment."""
    m = [False] * len(src)
    i, n = 0, len(src)
    in_str = False
    while i < n:
        c = src[i]
        if in_str:
            if c == '"':
                in_str = False
            elif c == '\n':
                in_str = False
            i += 1
            continue
        if c == '"':
            in_str = True
            i += 1
            continue
        if src.startswith('//', i):
            j = src.find('\n', i)
            j = n if j < 0 else j
            for k in range(i, j):
                m[k] = True
            i = j
            continue
        if src.startswith('/*', i):
            j = src.find('*/', i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                m[k] = True
            i = j
            continue
        i += 1
    return m


class Item:
    def __init__(self, src, start, end):
        self.start, self.end = start, end  # [start, end) covers "itemDef ... }"
        self.body = src[start:end]

    def field(self, key):
        m = re.search(r'^[ \t]*' + key + r'[ \t]+(.*?)[ \t]*\r?$', self.body, re.M)
        return m.group(1) if m else None

    @property
    def name(self):
        return self.field('name')

    @property
    def cvar(self):
        v = self.field('cvar')
        return v.strip('"') if v else None

    @property
    def text(self):
        v = self.field('text')
        return v.strip('"').strip() if v else None

    @property
    def rect(self):
        v = self.field('rect')
        return [float(x) for x in v.split()[:4]] if v else None


def items(src):
    mask = _mask(src)
    out = []
    for mt in re.finditer(r'\bitemDef\b', src):
        s = mt.start()
        if mask[s]:
            continue
        # opening brace
        i = mt.end()
        while i < len(src) and (src[i] != '{' or mask[i]):
            i += 1
        depth, in_str = 0, False
        j = i
        while j < len(src):
            c = src[j]
            if not mask[j]:
                if c == '"':
                    in_str = not in_str
                elif not in_str:
                    if c == '{':
                        depth += 1
                    elif c == '}':
                        depth -= 1
                        if depth == 0:
                            break
            j += 1
        # extend start back to beginning of line so deletions are clean
        ls = src.rfind('\n', 0, s) + 1
        if src[ls:s].strip() == '':
            s = ls
        e = j + 1
        if src[e:e + 2] == '\r\n':
            e += 2
        elif src[e:e + 1] == '\n':
            e += 1
        out.append(Item(src, s, e))
    return out
