import socket, struct, sys

port = int(sys.argv[1])
cmd = int(sys.argv[2]) if len(sys.argv) > 2 else 55

def frag(data, flag):
    size = 8 + len(data)
    return struct.pack('<H', size) + struct.pack('<H', cmd) + struct.pack('<I', flag) + data

# two fragments: FIRST then END
d1 = b'\x00' * 2
d2 = b'\x00' * 2
buf = frag(d1, len(d1)) + frag(d2, 0)

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(buf)
s.settimeout(3)
try:
    r = s.recv(256)
    print(cmd, r.hex() if r else 'NO REPLY')
except Exception as e:
    print(cmd, 'NO REPLY')
