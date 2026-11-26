import socket, struct, sys

port = int(sys.argv[1])
gid = int(sys.argv[2])
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(frame(95, struct.pack('<Q', gid)))
s.settimeout(2)
try:
    print(gid, s.recv(512).hex())
except Exception as e:
    print(gid, 'ERR', e)
