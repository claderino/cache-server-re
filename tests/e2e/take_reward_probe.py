import socket, struct, sys

port = int(sys.argv[1])
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

# h q guildId, c type, h schedule, h ranking, i rewardDataId, C count, i, h, i, q rewardId
p = (struct.pack('<Q', 0) + bytes([0]) + struct.pack('<HH', 0, 0) +
     struct.pack('<i', 0) + struct.pack('<H', 0) + struct.pack('<iH', 0, 0) +
     struct.pack('<iq', 0, 0))
s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(frame(107, p))
s.settimeout(2)
try:
    print(s.recv(256).hex())
except Exception as e:
    print('ERR', e)
