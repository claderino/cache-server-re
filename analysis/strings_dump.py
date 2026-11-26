#!/usr/bin/env python3
"""Extract ASCII + UTF-16LE strings with RVA from a rebuilt PE image."""
import re, sys, os
path = sys.argv[1]
out = sys.argv[2] if len(sys.argv) > 2 else os.path.splitext(path)[0] + '.strings.txt'
data = open(path, 'rb').read()
# section RVA == file offset in the rebuilt image for these dumps (file_align 0x1000)
res = []
for m in re.finditer(rb'[\x20-\x7e]{4,}', data):
    s = m.group().decode('latin1')
    res.append((m.start(), 'A', s))
for m in re.finditer(rb'(?:[\x20-\x7e]\x00){3,}', data):
    raw = m.group()
    s = raw.decode('utf-16le', 'ignore')
    if len(s) >= 3:
        res.append((m.start(), 'W', s))
res.sort()
with open(out, 'w', encoding='utf-8', errors='replace') as f:
    for off, kind, s in res:
        f.write(f'{off:08X} {kind} {s}\n')
print(f'{len(res)} strings -> {out}')
