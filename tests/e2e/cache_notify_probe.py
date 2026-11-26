import socket, struct, sys

port = int(sys.argv[1])
cmd = int(sys.argv[2])
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

# format hCqqc; -> cmd, C(2), q(8), q(8), c(1)
p = struct.pack('<H', 0) + struct.pack('<QQ', 0, 0) + bytes([0])
s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(frame(cmd, p))
s.settimeout(2)
try:
    print(cmd, s.recv(128).hex())
except Exception as e:
    print(cmd, 'ERR', e)
