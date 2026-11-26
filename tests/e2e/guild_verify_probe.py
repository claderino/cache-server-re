import socket, struct, sys

port = int(sys.argv[1])
name = sys.argv[2]
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

cases = {
    'finish_craft':  (164, struct.pack('<QQQ', 2, 0, 990125)),
    'abandon_craft': (170, struct.pack('<QQQQQQ', 2, 0, 0, 0, 0, 0)),
    'abandon_uniform': (179, struct.pack('<QQQQ', 2, 0, 0, 0)),
    'make_uniform':  (182, struct.pack('<QQQi', 2, 0, 0, 0)),
    'finish_uniform': (185, struct.pack('<QQQ', 2, 0, 0)),
    'delegate':      (125, struct.pack('<QQQQ', 2, 0, 0, 0)),
    'grade_auth':    (134, struct.pack('<QQiiii', 2, 0, 1, 2, 3, 4)),
    'member_grade':  (137, struct.pack('<QQQQ', 2, 0, 0, 0)),
}
cmd, payload = cases[name]
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(cmd, payload))
s.settimeout(3)
try:
    print(name, s.recv(128).hex())
except Exception as e:
    print(name, 'ERR', e)
