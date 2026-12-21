"""lp2-nx 13/12: write the first FRACTION of a Renut pipeline list's records (in the order the game added them) as a
list of its own, for a hold-out test of the variant predictor. usage: lp2_list_split.py LIST OUT FRACTION"""
import struct, sys
data = open(sys.argv[1], 'rb').read()
at, recs = 16, []
while at + 4 <= len(data):
    (size,) = struct.unpack_from('<I', data, at)
    if at + 4 + size > len(data): break
    recs.append(data[at:at + 4 + size]); at += 4 + size
n = int(len(recs) * float(sys.argv[3]))
open(sys.argv[2], 'wb').write(data[:16] + b''.join(recs[:n]))
print(f'{len(recs)} records, first {n} written')
