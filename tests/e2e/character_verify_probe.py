import socket, struct, sys

port = int(sys.argv[1])
name = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

cmds = {'delete': 19, 'restore': 22, 'builder': 34}
cmd = cmds[name]
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(cmd, struct.pack('<QQ', 2, 0)))
s.settimeout(3)
try:
    print(name, s.recv(128).hex())
except Exception as e:
    print(name, 'ERR', e)
