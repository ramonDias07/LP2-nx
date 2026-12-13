"""lp2-nx 06/12: first two instructions of each GAP PAD hit of wide_pointer_scan's output (out/wide_scan_0612.txt)."""
import struct, sys, collections
img = open(sys.argv[1], 'rb').read(); B = 0x82000000
w = lambda a: struct.unpack_from('>I', img, a - B)[0]
kinds = collections.Counter(); rows = []
for line in open(sys.argv[2]):
    p = line.split()
    if len(p) < 3 or p[1] != 'GAP' or p[2] != 'PAD': continue
    a = int(p[0], 16); i0, i1 = w(a), w(a + 4); op = i0 >> 26
    if i0 == 0: k = 'zero'
    elif i0 == 0x81630000 and (i1 >> 26) == 32: k = 'vcall-thunk'
    elif op in (18, 16, 31, 32, 14, 15, 24, 21, 36, 37, 38, 44, 19, 11, 10, 20, 34, 40, 48, 50, 59, 63, 4, 7, 12, 13, 17, 28, 29, 33, 35, 41, 42, 45, 46, 47, 49, 51, 52, 53, 54, 55, 58, 62): k = f'op{op}'
    else: k = f'odd-op{op}'
    kinds[k] += 1; rows.append(f'{a:08X} {i0:08X} {i1:08X} {k} {" ".join(p[3:])}')
open(sys.argv[3], 'w').write('\n'.join(rows) + '\n')
print(dict(kinds.most_common()))
