#!/usr/bin/env python3
"""lp2-nx (2026-11-30): Renut's Direct3D device offsets and guest data addresses, from Beautiful Katamari's layout (XDK
2.0.5632, what the base's code carries) to Lost Planet 2's (XDK 2.0.9328, D3D9 without LTCG).

Every literal of the base is annotated `katamari-nx: X->Y`, X being Nights & Bubbles' value (XDK 2.0.7978) and Y the one
the code now holds. LP2's value is computed from X:
  * device offsets (X < 0x10000): X + the 7978->9328 band delta below. The bands come from field votes (the stores and
    loads of the D3D functions matched to XMOWU, XDK 7978, by tools/d3d_match.py; out/logs/field_votes_7978_9328.txt),
    and the device allocation agrees: CreateDevice 826B53B0 allocates 0x5F00 (N&B's 0x5E2C-era size + 212).
  * guest data (X >= 0x10000): the DATA table, each address read in this image (evidence beside it).
The literal Y is rewritten (keeping its spelling) and `(lp2: Y->L)` is appended; lines already carrying `lp2:` are skipped.
Literals with no mapping are listed.

  python -I tools/renut_device_offsets_lp2.py [--dry-run]
"""
import argparse
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GPU = os.path.join(ROOT, 'app', 'src', 'renut_engine', 'gpu')

# (lo, hi, delta) on N&B offsets: fields from lo up to hi-1 moved by delta in 9328.
BANDS = [
    (0x0000, 0x2B00, 0),    # unchanged (render/sampler state, constants, fetch)
    (0x2E00, 0x3390, 168),  # SetVertexDeclaration stores +0x2ED8 for N&B 0x2E30
    (0x3390, 0x33B8, 176),
    (0x33C8, 0x33D0, 180),
    (0x3440, 0x3448, 204),
    (0x34CC, 0x5B58, 208),
    (0x5D90, 0x6000, 212),
]
# Offsets no vote reached; their users are not linked in LP2 (no BeginVertices / BeginExport), so +208 (the next band)
# keeps them off real fields' neighbours without being proved.
UNPROVED = {0x3484: 0x3484 + 208, 0x34C0: 0x34C0 + 208, 0x34C4: 0x34C4 + 208, 0x34C8: 0x34C8 + 208,
            0x5E00: 0x5F00}  # the device allocation: CreateDevice 826B51E8 li r3,24320 (not a field, no band)

DATA = {
    0x82DA3478: 0x8364ECE8,  # build qword (0002000024704000), read by CreateDevice
    0x820007F8: 0x820007E4,  # VdGlobalDevice import slot: IsFencePending 826AF6A8 / LockResource load 820007E8 then 820007E4
    0x82001744: 0x82024244,  # full viewport constant: SetSurfaceInfo 826AD2F0 passes it in r4 to SetViewport 826AD1F0
    0x82DA3778: 0x83767D10,  # no-large-pages flag (XPhysicalAlloc path)
    0x82005200: 0x820242E8,  # GPU format table: XMOWU's 128 bytes (0x8223B590) found identical here
    0x82E108A0: 0x8375C3E8,  # HiZ owner word: CreateSurface 826BA514 / Resource_Destroy 826BB5B8 store it
    0x82D8A948: 0x8364E6E0,  # render state table (x101), read by InitializeApiState 826C1798
    0x82D8AE28: 0x8364EBA0,  # sampler state table (x20), same
}
# 0x82161B30 (D3DCAPS9): only GetDeviceCaps uses it, and GetDeviceCaps is not linked in LP2: left as it is.

ONE = re.compile(r'(0x[0-9A-Fa-f]+|\d+)->(0x[0-9A-Fa-f]+|\d+)')
KN = re.compile(r'katamari-nx: ?((?:(?:0x[0-9A-Fa-f]+|\d+)->(?:0x[0-9A-Fa-f]+|\d+)(?:, ?)?)+)')


def lp2_of(x):
    if x >= 0x10000:
        return DATA.get(x)
    if x in UNPROVED:
        return UNPROVED[x]
    for lo, hi, delta in BANDS:
        if lo <= x < hi:
            return x + delta
    return None


def respell(old, new):
    return ('0x%X' % new) if old.lower().startswith('0x') else str(new)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dry-run', action='store_true')
    a = ap.parse_args()
    changed = 0
    missing = []
    seen = {}
    for d, _, fs in os.walk(GPU):
        for f in sorted(fs):
            if not f.endswith(('.cpp', '.h', '.inc')):
                continue
            p = os.path.join(d, f)
            t = open(p, encoding='utf-8', errors='surrogateescape', newline='').read()
            lines = t.split('\n')
            dirty = False
            for i, line in enumerate(lines):
                if 'lp2:' in line:
                    continue
                code, sep, comment = line.partition('//')
                m = KN.search(comment)
                if not m:
                    continue
                notes = []
                for xs, ys in ONE.findall(m.group(1)):
                    x = int(xs, 0)
                    new = lp2_of(x)
                    if new is None:
                        missing.append('%s:%d: %s->%s' % (os.path.relpath(p, GPU), i + 1, xs, ys))
                        continue
                    seen[x] = new
                    if new == int(ys, 0):
                        continue
                    rx = re.compile(r'(?<![0-9A-Za-z_.])' + re.escape(ys) + r'(?:[uU])?(?![0-9A-Za-z_.])')
                    if rx.search(code):
                        code = rx.sub(respell(ys, new), code, count=1)
                        notes.append('%s->%s' % (ys, respell(ys, new)))
                if notes:
                    cr = '\r' if line.endswith('\r') else ''
                    lines[i] = code + sep + comment.rstrip('\r') + ' (lp2: ' + ', '.join(notes) + ')' + cr
                    dirty = True
                    changed += 1
            if dirty and not a.dry_run:
                open(p, 'w', encoding='utf-8', errors='surrogateescape', newline='').write('\n'.join(lines))
    print('%d lines rewritten; %d N&B values mapped; %d literals with no mapping' % (changed, len(seen), len(missing)))
    print('\n'.join(missing))


if __name__ == '__main__':
    main()
