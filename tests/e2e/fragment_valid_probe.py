import socket, struct, sys

port = int(sys.argv[1])
cmd = int(sys.argv[2])
data = bytes.fromhex(sys.argv[3])

def frag(d, flag):
    return struct.pack('<H', 8 + len(d)) + struct.pack('<H', cmd) + struct.pack('<I', flag) + d

# If len(data) is odd, split into two parts; total announced in FIRST.
half = len(data) // 2
buf = frag(data[:half], len(data)) + frag(data[half:], 0)

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(buf)
s.settimeout(3)
try:
    r = s.recv(4096)
    print(cmd, len(r), r.hex())
except Exception:
    print(cmd, 'NO REPLY')
