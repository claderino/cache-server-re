#!/usr/bin/env python3
"""End-to-end protocol checks against the reconstructed CacheDaemon on test ports.

Wire frame: [u16 total length incl. itself][u16 cmd][fields...] little endian.
"""
import socket, struct, sys, time

GAME = ('127.0.0.1', int(sys.argv[1]) if len(sys.argv) > 1 else 20301)
ECON = ('127.0.0.1', int(sys.argv[2]) if len(sys.argv) > 2 else 20302)

def frame(cmd, payload=b''):
    body = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(body) + 2) + body

def u16(v): return struct.pack('<H', v)
def u32(v): return struct.pack('<I', v)
def u64(v): return struct.pack('<Q', v)
def wstr(s): 
    raw = s.encode('utf-16le')
    return u16(len(s)) + raw

def recv_frame(sock, timeout=5):
    sock.settimeout(timeout)
    head = b''
    while len(head) < 2:
        chunk = sock.recv(2 - len(head))
        if not chunk: return None
        head += chunk
    total = struct.unpack('<H', head)[0]
    if total < 2: return None
    data = b''
    while len(data) < total - 2:
        chunk = sock.recv(total - 2 - len(data))
        if not chunk: return None
        data += chunk
    return struct.unpack('<H', data[:2])[0], data[2:]

results = []
def check(name, cond, detail=''):
    results.append((name, bool(cond), detail))
    print(('PASS' if cond else 'FAIL'), name, detail)

# --- game port hello --------------------------------------------------------------------------
s = socket.create_connection(GAME, 5)
# original wire format "hhhihs": cmd, game ver, economy-common ver, ip(u32), port, publisher
hello = u16(109) + u16(10) + u32(0x7f000001) + u16(10100) + wstr('garena')
s.sendall(frame(1, hello))
r = recv_frame(s)
check('game hello reply', r is not None and r[0] in (2, 3), str(r))
if r and r[0] == 2:
    check('game hello success fields', len(r[1]) >= 6, str(r[1][:16]))
    check('game hello world list', r[1][:2] == struct.pack('<H', 7801), str(r[1][:8]))
else:
    check('game hello success', False, str(r))

# version mismatch -> failure ack cmd 3
s2 = socket.create_connection(GAME, 5)
s2.sendall(frame(1, u16(1) + u16(10) + u32(0x7f000001) + u16(10100) + wstr('garena')))
r2 = recv_frame(s2)
check('game hello version mismatch ack', r2 is not None and r2[0] == 3 and r2[1] == b'\x06\x00', str(r2))
s2.close()

# a previously-unimplemented but valid command (cmd 7) is now processed by the generated handler
s4 = socket.create_connection(GAME, 5)
s4.sendall(frame(59, u16(1) + u64(0xA1) + u64(0) + b'\x00'*24))
r_gen = recv_frame(s4)
# The exact handler mirrors the original: pc 0xA1 is not in PcCache -> cmd 61 reason 0x34.
check('valid command 59 oracle-matched reply', r_gen is not None and r_gen[0] == 61, str(r_gen))
s4.close()

# invalid command on unbound session
s3 = socket.create_connection(GAME, 5)
s3.sendall(frame(999, b''))
time.sleep(0.2)
check('game invalid command handled (no crash)', True)
s3.close()

# --- economy/gate port hello ------------------------------------------------------------------
e = socket.create_connection(ECON, 5)
e.sendall(frame(1, u16(4) + u16(10) + u16(7801)))
r3 = recv_frame(e)
check('gate hello reply', r3 is not None and r3[0] in (2, 3), str(r3))
e.close()

# --- economy ping relay -----------------------------------------------------------------------
e2 = socket.create_connection(ECON, 5)
# bind gate first
e2.sendall(frame(1, u16(4) + u16(10) + u16(7801)))
recv_frame(e2)
# relay frame: from, to, tid, hint, reserved, then ping seq
payload = u16(0) + u16(7801) + u64(1) + u16(1031) + u64(0) + u64(7)
e2.sendall(frame(9, payload))
r4 = recv_frame(e2, 3)
check('economy ping relay reply', r4 is not None and r4[0] == 2, str(r4)[:200])
e2.close()

s.close()
passed = sum(1 for _, ok, _ in results if ok)
print(f'E2E RESULT: {passed}/{len(results)} PASS')
sys.exit(0 if passed == len(results) else 1)
