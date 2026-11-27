import socket, struct, sys

port = int(sys.argv[1])
key = int(sys.argv[2])

def frame(cmd, payload):
    b = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(b) + 2) + b

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(89, struct.pack('<Q', key)))
s.settimeout(5)
out = b''
while True:
    c = s.recv(4096)
    if not c:
        break
    out += c
    if len(out) >= 8 and len(out) >= struct.unpack_from('<H', out, 0)[0]:
        break
print(out.hex())
