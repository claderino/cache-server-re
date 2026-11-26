import socket, struct, sys

port = int(sys.argv[1])
name = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

cases = {
    'cancel':  (40, struct.pack('<QQQQ', 2, 0, 0, 0) + bytes([0]) + struct.pack('<Q', 0)),
    'add':     (43, struct.pack('<QQQ', 2, 0, 0) + bytes([0]) + struct.pack('<Q', 0) + struct.pack('<q', 0)),
    'sub':     (46, struct.pack('<QQQ', 2, 0, 0) + bytes([0]) + struct.pack('<Q', 0) + struct.pack('<q', 0)),
    'restore': (49, struct.pack('<QQ', 2, 0) + bytes([0, 0]) + struct.pack('<Qq', 0, 0)),
}
cmd, payload = cases[name]
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(cmd, payload))
s.settimeout(3)
try:
    print(name, s.recv(128).hex())
except Exception as e:
    print(name, 'ERR', e)
