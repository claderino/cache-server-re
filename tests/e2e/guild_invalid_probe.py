import socket, struct, sys

port = int(sys.argv[1])
which = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

if which == 'del':
    s = socket.create_connection(('127.0.0.1', port), 3)
    s.sendall(frame(116, struct.pack('<QQQ', 2, 0, 161)))
    s.settimeout(3)
    print('DEL-invalid', s.recv(128).hex())
else:
    p = struct.pack('<QQQ', 2, 990124, 161) + bytes([0]) + struct.pack('<Q', 1)
    s = socket.create_connection(('127.0.0.1', port), 3)
    s.sendall(frame(119, p))
    s.settimeout(3)
    print('JOIN-invalid', s.recv(128).hex())
