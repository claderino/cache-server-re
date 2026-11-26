import socket, struct, sys

port = int(sys.argv[1])
case = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

if case == 'invalid':
    p = struct.pack('<QQ', 0, 0) + bytes([0]) + struct.pack('<QQI', 0, 0, 0)
else:
    p = struct.pack('<QQ', 990127, 161) + bytes([1]) + struct.pack('<QQI', 161, 162, 3600)

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(110, p))
s.settimeout(3)
try:
    print(case, s.recv(128).hex())
except Exception as e:
    print(case, 'ERR', e)
