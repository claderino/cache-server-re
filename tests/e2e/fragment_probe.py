import socket, struct, sys

port = int(sys.argv[1])
flag = int(sys.argv[2], 16)

# fragment: [u16 size][u16 cmd][u32 flag][data]
data = b'\x00\x00'
size = 8 + len(data)
buf = struct.pack('<H', size) + struct.pack('<H', 55) + struct.pack('<I', flag) + data

s = socket.create_connection(('127.0.0.1', port), 2)
s.sendall(buf)
s.settimeout(2)
try:
    r = s.recv(128)
    print(hex(flag), r.hex() if r else 'NO REPLY')
except Exception as e:
    print(hex(flag), 'NO REPLY')
