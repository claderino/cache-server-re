import socket, struct, sys

port = int(sys.argv[1])
name = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

if name == 'det74':
    # tid=2, pcId=116, postKind=0, postId=17, attachment=7, type=0, blob(len=0)
    p = struct.pack('<QQQQQQ', 2, 116, 0, 17, 7, 0) + struct.pack('<h', 0)
    cmd = 74
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(cmd, p))
s.settimeout(3)
try:
    print(s.recv(128).hex())
except Exception as e:
    print('ERR', e)
