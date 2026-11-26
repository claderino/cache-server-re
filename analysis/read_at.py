#!/usr/bin/env python3
import sys
data=open(sys.argv[1],'rb').read()
for a in sys.argv[2:]:
    off=int(a,16)
    b=data[off:off+48]
    print(f'{a}: {b.hex(" ")}')
    print('   ascii:', ''.join(chr(x) if 32<=x<127 else '.' for x in b))
