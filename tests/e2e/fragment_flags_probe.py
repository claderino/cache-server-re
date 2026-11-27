import socket, struct, sys

port = int(sys.argv[1])
cmd = int(sys.argv[2]) if len(sys.argv) > 2 else 55
flag1 = int(sys.argv[3], 0) if len(sys.argv) > 3 else 4
flag2 = int(sys.argv[4], 0) if len(sys.argv) > 4 else 0

def frag(data, flag):
    size = 8 + len(data)
    return struct.pack('<H', size) + struct.pack('<H', cmd) + struct.pack('<I', flag & 0xffffffff) + data

d1 = b'\x00\x00'
d2 = b'\x00\x00'
buf = frag(d1, flag1) + frag(d2, flag2)

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(buf)
s.settimeout(3)
try:
    r = s.recv(256)
    print(cmd, flag1, flag2, r.hex() if r else 'NO REPLY')
except Exception:
    print(cmd, flag1, flag2, 'NO REPLY')
