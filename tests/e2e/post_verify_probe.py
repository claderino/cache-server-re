import socket, struct, sys

port = int(sys.argv[1])
name = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

cases = {
    'read':   (80, struct.pack('<QQQQ', 2, 2, 0, 0)),
    'retrieve': (65, struct.pack('<QQQQ', 2, 2, 0, 0)),
    'detach': (68, struct.pack('<QQQQQ', 2, 2, 0, 0, 0)),
}
cmd, payload = cases[name]
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(cmd, payload))
s.settimeout(3)
try:
    print(name, s.recv(128).hex())
except Exception as e:
    print(name, 'ERR', e)
