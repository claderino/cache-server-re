#!/usr/bin/env python3
import struct, sys
data = open(sys.argv[1],'rb').read()
base = 0x7ff674080000
start = int(sys.argv[2],16); end = int(sys.argv[3],16)
for off in range(start, end, 8):
    v = struct.unpack_from('<Q', data, off)[0]
    rva = v - base
    tag = ''
    if 0x1000 <= rva < 0x668000:
        tag = f'-> code/rodata rva {rva:#x}'
    elif v:
        tag = f'= {v:#x}'
    print(f'{off:#08x}: {v:#018x} {tag}')
