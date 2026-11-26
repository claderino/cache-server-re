import socket, struct, sys

port = int(sys.argv[1])
gid = int(sys.argv[2])
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b
def wstr(s):
    return struct.pack('<H', len(s)) + s.encode('utf-16le')

p = struct.pack('<QQ', 2, gid) + wstr('hello guild')
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(131, p))
s.settimeout(3)
try:
    print(s.recv(128).hex())
except Exception as e:
    print('ERR', e)
