import socket, struct, sys

port = int(sys.argv[1])
case = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b
def wstr(s):
    return struct.pack('<H', len(s)) + s.encode('utf-16le')

# h qqq s i C ;
if case == 'invalid':
    p = struct.pack('<QQQ', 2, 0, 0) + wstr('') + struct.pack('<iH', 0, 0)
else:
    p = struct.pack('<QQQ', 2, 6, 161) + wstr('test') + struct.pack('<iH', 10, 0)

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(frame(173, p))
s.settimeout(2)
try:
    print(case, s.recv(128).hex())
except Exception as e:
    print(case, 'ERR', e)
