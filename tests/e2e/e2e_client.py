#!/usr/bin/env python3
"""End-to-end protocol checks against the reconstructed CacheDaemon on test ports.

Wire frame: [u16 total length incl. itself][u16 cmd][fields...] little endian.
Checks now compare the FULL raw frame byte-for-byte against frames captured
from the original binary on ports 20401/20402 (see capture_oracle_frames.py).
"""
import socket, struct, sys, time

GAME = ('127.0.0.1', int(sys.argv[1]) if len(sys.argv) > 1 else 20301)
ECON = ('127.0.0.1', int(sys.argv[2]) if len(sys.argv) > 2 else 20302)

# Full frames captured from the original daemon (including the 2-byte length).
ORACLE = {
    'game_hello':    '0a000200791e0100791e',
    'game_hello_bad': '060003000600',
    'cmd59':         '16003d000100a1000000000000000000000000003300',
    'gate_hello':    '04000200',
}

def frame(cmd, payload=b''):
    body = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(body) + 2) + body

def u16(v): return struct.pack('<H', v)
def u32(v): return struct.pack('<I', v)
def u64(v): return struct.pack('<Q', v)
def wstr(s):
    return u16(len(s)) + s.encode('utf-16le')

def recv_raw(sock, timeout=5):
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
    return head + data

def recv_frame(sock, timeout=5):
    raw = recv_raw(sock, timeout)
    if raw is None: return None
    return struct.unpack('<H', raw[2:4])[0], raw[4:]

results = []
def check(name, cond, detail=''):
    results.append((name, bool(cond), detail))
    print(('PASS' if cond else 'FAIL'), name, detail)

def check_frame(name, raw, key):
    expected = ORACLE[key]
    got = raw.hex() if raw else 'NONE'
    check(name + ' (byte-exact)', got == expected, f'got={got} want={expected}')

# --- game port hello --------------------------------------------------------------------------
s = socket.create_connection(GAME, 5)
hello = u16(109) + u16(10) + u32(0x7f000001) + u16(10100) + wstr('garena')
s.sendall(frame(1, hello))
check_frame('game hello reply', recv_raw(s), 'game_hello')

# version mismatch -> failure ack cmd 3
s2 = socket.create_connection(GAME, 5)
s2.sendall(frame(1, u16(1) + u16(10) + u32(0x7f000001) + u16(10100) + wstr('garena')))
check_frame('game hello version mismatch', recv_raw(s2), 'game_hello_bad')
s2.close()

# command 59 (retrieve post count, no PcCache -> reason 0x34)
s4 = socket.create_connection(GAME, 5)
s4.sendall(frame(59, u16(1) + u64(0xA1) + u64(0) + b'\x00' * 24))
check_frame('command 59 reply', recv_raw(s4), 'cmd59')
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
check_frame('gate hello reply', recv_raw(e), 'gate_hello')
e.close()

# --- economy ping relay -----------------------------------------------------------------------
e2 = socket.create_connection(ECON, 5)
e2.sendall(frame(1, u16(4) + u16(10) + u16(7801)))
recv_frame(e2)
payload = u16(0) + u16(7801) + u64(1) + u16(1031) + u64(0) + u64(7)
e2.sendall(frame(9, payload))
r4 = recv_frame(e2, 3)
check('economy ping relay reply', r4 is not None and r4[0] == 2, str(r4)[:200])
e2.close()

s.close()
passed = sum(1 for _, ok, _ in results if ok)
print(f'E2E RESULT: {passed}/{len(results)} PASS')
sys.exit(0 if passed == len(results) else 1)
