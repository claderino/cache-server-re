import socket, struct, sys

port = int(sys.argv[1])
variant = sys.argv[2]

def frame(cmd, payload):
    b = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(b) + 2) + b

if variant == 'valid':
    p = struct.pack('<QQQ', 2, 171, 6) + struct.pack('<H', 0) + bytes([1]) + struct.pack('<H', 0)
elif variant == 'name':
    n = 'Auriel'
    p = struct.pack('<QQQ', 2, 171, 6) + struct.pack('<H', len(n)) + n.encode('utf-16le') + bytes([1]) + struct.pack('<H', 0)
elif variant == 'count1':
    n = 'Auriel'
    p = struct.pack('<QQQ', 2, 171, 6) + struct.pack('<H', len(n)) + n.encode('utf-16le') + bytes([1]) + struct.pack('<H', 1) + struct.pack('<ihi', 1, 2, 3)
else:
    p = b''

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(128, p))
s.settimeout(3)
try:
    h = s.recv(2)
    n = struct.unpack('<H', h)[0]
    out = h
    while len(out) < n:
        c = s.recv(n - len(out))
        if not c:
            break
        out += c
    print(variant, n, out.hex())
except Exception:
    print(variant, 'NO REPLY')
