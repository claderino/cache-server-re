#!/usr/bin/env python3
"""Byte-exact differential for LoadGuildContentsList (cmd 95)."""
import socket, struct, sys

port = int(sys.argv[1])
guild = int(sys.argv[2]) if len(sys.argv) > 2 else 6

def frame(cmd, payload):
    b = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(b) + 2) + b

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(95, struct.pack('<Q', guild)))
s.settimeout(3)
out = b''
while True:
    c = s.recv(8192)
    if not c:
        break
    out += c
    if len(out) >= 8 and len(out) >= struct.unpack_from('<H', out, 0)[0]:
        break
print(len(out), out.hex())
