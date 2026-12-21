"""lp2-nx t55 (13/12): keep each pixel shader's N most likely predicted pipelines (by score, the predictor's order kept on
ties), so every shader the game has stays covered without the whole spread of guessed draw states (LP2 has 40875 pixel
shaders; the full prediction was 665187 pipelines).  usage: lp2_predict_top.py IN OUT N"""
import sys, collections
src, dst, n = sys.argv[1], sys.argv[2], int(sys.argv[3])
by = collections.defaultdict(list)
for i, line in enumerate(open(src, encoding='utf-8')):
    p = line.split()
    if len(p) < 5 or p[0] != 'vs' or p[2] != 'ps':
        continue
    s = float(p[4].partition('=')[2]) if p[4].startswith('score=') else 1.0
    by[p[3]].append((-s, i, line))
kept = 0
with open(dst, 'w', encoding='utf-8', newline='\n') as f:
    for ps, rows in by.items():
        for _, _, line in sorted(rows)[:n]:
            f.write(line); kept += 1
print(f'{len(by)} pixel shaders, {kept} pipelines kept (top {n} each)')
