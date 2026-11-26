import socket, struct, sys

port = int(sys.argv[1])
def frame(c, p):
    b = struct.pack('<H', c) + p
    return struct.pack('<H', len(b) + 2) + b

# tid=2, ownerPcId=0, count=1, entry(serviceType=0, serviceId=0, reason=0)
p = struct.pack('<QQ', 2, 0) + struct.pack('<H', 1) + bytes([0]) + struct.pack('<Q', 0) + bytes([0])
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(49, p))
s.settimeout(3)
try:
    print(s.recv(128).hex())
except Exception as e:
    print('ERR', e)
