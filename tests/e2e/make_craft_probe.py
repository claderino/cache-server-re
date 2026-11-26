import socket, struct, sys

port = int(sys.argv[1])
case = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b
def wstr(s):
    return struct.pack('<H', len(s)) + s.encode('utf-16le')

if case == 'invalid':
    p = struct.pack('<Q', 2) + wstr('') + struct.pack('<QQ', 0, 0) + struct.pack('<iihi', 0, 0, 0, 0)
else:
    p = (struct.pack('<Q', 2) + wstr('Ananana') + struct.pack('<QQ', 1, 6) +
         struct.pack('<iihi', 3600, 810603, 1, 1))

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(frame(161, p))
s.settimeout(2)
try:
    print(case, s.recv(256).hex())
except Exception as e:
    print(case, 'ERR', e)
