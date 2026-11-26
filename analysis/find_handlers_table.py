#!/usr/bin/env python3
"""Find arrays of code pointers into the cache handler region in the dumped image."""
import struct, sys
p = sys.argv[1]
data = open(p,'rb').read()
base = 0x7ff674080000  # live image base recorded in modules.txt
lo, hi = 0x4C000, 0x70000  # handler RVA region
found = []
for off in range(0x1000, len(data) - 8, 8):
    v = struct.unpack_from('<Q', data, off)[0]
    rva = v - base
    if lo <= rva <= hi and (rva & 0xf) == 0:
        found.append((off, rva))
# group consecutive 8-byte entries
groups = []
cur = []
for off, rva in found:
    if cur and off <= cur[-1][0] + 16:
        cur.append((off, rva))
    else:
        if len(cur) >= 3: groups.append(cur)
        cur = [(off, rva)]
if len(cur) >= 3: groups.append(cur)
for g in groups:
    print(f'table at RVA {g[0][0]:#x} ({len(g)} handler ptrs)')
    for off, rva in g[:100]:
        print(f'  +{(off-g[0][0])//8:3d}: rva_{rva:#x}')
