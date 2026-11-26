import socket, struct, sys

port = int(sys.argv[1])
which = sys.argv[2]
gid = int(sys.argv[3])
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

if which == 'del':
    s = socket.create_connection(('127.0.0.1', port), 3)
    s.sendall(frame(116, struct.pack('<QQQ', 2, gid, 161)))
else:
    p = struct.pack('<QQQ', 2, gid, 162) + bytes([1]) + struct.pack('<Q', 1)
    s = socket.create_connection(('127.0.0.1', port), 3)
    s.sendall(frame(119, p))
s.settimeout(3)
try:
    print(s.recv(128).hex())
except Exception as e:
    print('ERR', e)
