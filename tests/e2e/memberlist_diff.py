#!/usr/bin/env python3
"""Byte-exact differential for LoadGuildMemberList (cmd 92) populated replies.

Compares the original daemon on 20401 with the reconstruction on 20301 for a
guild populated in BlGame01_RE. Both daemons must be started fresh by the
caller before each probe (the original closes its listener after one client).
"""
import socket, struct, sys

port = int(sys.argv[1])
guild = int(sys.argv[2]) if len(sys.argv) > 2 else 6

payload = struct.pack('<H', 92) + struct.pack('<Q', guild)
frame = struct.pack('<H', len(payload) + 2) + payload

s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(frame)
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
