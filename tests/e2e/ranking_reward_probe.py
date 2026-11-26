import socket, struct, sys

port = int(sys.argv[1])
case = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

if case == 'invalid':
    p = bytes([0]) + struct.pack('<HH', 0, 0) + struct.pack('<Q', 0)
else:
    p = bytes([1]) + struct.pack('<HH', 770, 1024) + struct.pack('<Q', 5)

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(frame(98, p))
s.settimeout(2)
try:
    print(case, s.recv(256).hex())
except Exception as e:
    print(case, 'ERR', e)
