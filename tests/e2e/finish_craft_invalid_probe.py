import socket, struct, sys

port = int(sys.argv[1])
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(164, struct.pack('<QQQ', 2, 0, 990125)))
s.settimeout(3)
try:
    print('FINISH-invalid', s.recv(128).hex())
except Exception as e:
    print('ERR', e)
