#!/usr/bin/env python3
"""Map handler pointer tables to command numbers using decompiled function names."""
import struct, sys, re
data = open(sys.argv[1],'rb').read()
base = 0x7ff674080000
names = {}
for line in open(sys.argv[2], encoding='utf-8', errors='replace'):
    m = re.match(r'// ===== sub_([0-9a-fA-F]+)\s+(\S+)', line)
    if m: names[int(m.group(1),16)] = m.group(2)

def table(start, maxn=200):
    out = []
    misses = 0
    for i in range(maxn):
        off = start + i*8
        v = struct.unpack_from('<Q', data, off)[0]
        rva = v - base
        if not (0x1000 <= rva < 0x668000):
            misses += 1
            if misses >= 5: break
            out.append((i+1, 0, '-'))
            continue
        misses = 0
        out.append((i+1, rva, names.get(rva, '?')))
    while out and out[-1][1] == 0: out.pop()
    return out

for label, start in [('GAME', 0x197858), ('GATE', 0x198f18), ('ECONOMY', 0x199098)]:
    t = table(start)
    print(f'--- {label} table @ {start:#x}, {len(t)} entries ---')
    for cmd, rva, name in t:
        print(f'cmd {cmd:3d}: rva_{rva:#x} {name}')
