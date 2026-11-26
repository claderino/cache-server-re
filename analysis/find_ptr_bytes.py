#!/usr/bin/env python3
import struct, sys
data = open(sys.argv[1],'rb').read()
targets = [0x4C530, 0x4CAA0, 0x6C560, 0x6D2E0]
for t in targets:
    pat4 = struct.pack('<I', t)
    pat8 = struct.pack('<Q', 0x7ff674080000 + t)
    print(f'--- rva {t:#x} ---')
    for name, pat in [('u32', pat4), ('u64', pat8)]:
        offs = []
        start = 0
        while True:
            i = data.find(pat, start)
            if i < 0: break
            offs.append(i)
            start = i + 1
            if len(offs) > 40: break
        print(name, [f'{o:#x}' for o in offs[:40]])
