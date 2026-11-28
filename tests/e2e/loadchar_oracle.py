#!/usr/bin/env python3
"""Byte-exact oracle for cmd 25 (LoadCharacter) against the original capture."""
import hashlib
import socket
import struct
import sys

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 20301
EXPECTED_SHA = "353ebe7886fd55ecc1f0108870b249ff"  # original on 20401, pcId 171

def frame(cmd, payload):
    body = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(body) + 2) + body

s = socket.create_connection(('127.0.0.1', PORT), 3)
s.sendall(frame(25, struct.pack('<QQQQ', 2, 171, 0, 0)))
s.settimeout(15)
data = b''
while True:
    try:
        chunk = s.recv(65536)
        if not chunk:
            break
        data += chunk
    except Exception:
        break
s.close()
sha = hashlib.md5(data).hexdigest()
ok = sha == EXPECTED_SHA
print('LOADCHAR ORACLE:', 'PASS' if ok else 'FAIL',
      'bytes=%d sha=%s' % (len(data), sha))
sys.exit(0 if ok else 1)
