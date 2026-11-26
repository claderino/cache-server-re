import socket, struct, sys

port = int(sys.argv[1])
case = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

if case == 'invalid':
    p = struct.pack('<QQ', 2, 0) + struct.pack('<iHq', 100, 1, 0)
else:
    p = struct.pack('<QQ', 2, 990128) + struct.pack('<iHq', 810603, 1, 1)

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(frame(146, p))
s.settimeout(2)
try:
    print(case, s.recv(128).hex())
except Exception as e:
    print(case, 'ERR', e)
