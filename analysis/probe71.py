import socket, struct, sys

port = int(sys.argv[1])
vals = sys.argv[2].split()
# h q Q q q q Q  (cmd=71, tid, postKind, pcId, postId, itemInstanceId, result)
tid, postKind, pcId, postId, itemId, result = (int(x, 0) for x in vals)
payload = struct.pack('<HQQQQQQ', 71, tid, postKind, pcId, postId, itemId, result)
frame = struct.pack('<H', len(payload) + 2) + payload
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame)
s.settimeout(2)
try:
    r = s.recv(4096)
    print('len', len(r), 'declared', struct.unpack('<H', r[:2])[0] if len(r) >= 2 else -1)
    print('hex', r.hex())
except Exception as e:
    print('NO REPLY', e)
