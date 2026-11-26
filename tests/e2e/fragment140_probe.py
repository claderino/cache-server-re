import socket, struct, sys

port = int(sys.argv[1])
cmd = int(sys.argv[2])

data = b'\x00\x00'
size = 8 + len(data)
buf = struct.pack('<H', size) + struct.pack('<H', cmd) + struct.pack('<I', len(data)) + data

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(buf)
s.settimeout(2)
try:
    r = s.recv(128)
    print(cmd, r.hex() if r else 'NO REPLY')
except Exception as e:
    print(cmd, 'NO REPLY')
