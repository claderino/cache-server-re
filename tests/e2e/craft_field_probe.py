#!/usr/bin/env python3
"""Capture cmd 95 reply for guild 6 to a hex file."""
import socket, struct, sys

port = int(sys.argv[1])
out = sys.argv[2]

def frame(cmd, payload):
    b = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(b) + 2) + b

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame(95, struct.pack('<Q', 6)))
s.settimeout(3)
r = s.recv(8192)
open(out, 'w').write(r.hex())
print(len(r))
