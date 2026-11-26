import socket, struct, sys

port = int(sys.argv[1])
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b
def wstr(s):
    return struct.pack('<H', len(s)) + s.encode('utf-16le')

faction = int(sys.argv[2]) if len(sys.argv) > 2 else 1
p = (struct.pack('<Q', 2) + struct.pack('<Q', 990124) +
     bytes([1, faction]) + wstr('TestGuild') +
     struct.pack('<Q', 161) + wstr('Ananana') +
     struct.pack('<iiii', 1, 2, 3, 4))
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(113, p))
s.settimeout(3)
try:
    print(s.recv(256).hex())
except Exception as e:
    print('ERR', e)
