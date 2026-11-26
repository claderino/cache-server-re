import socket, struct, sys

port = int(sys.argv[1])
q = int(sys.argv[2], 16)
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(frame(89, struct.pack('<Q', q)))
s.settimeout(2)
try:
    print(hex(q), s.recv(2048).hex())
except Exception as e:
    print(hex(q), 'ERR', e)
