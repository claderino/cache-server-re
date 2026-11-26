#!/usr/bin/env python3
"""Capture full raw frames from the ORIGINAL daemon for the e2e checks."""
import socket, struct, sys

GAME = ('127.0.0.1', int(sys.argv[1]) if len(sys.argv) > 1 else 20401)
ECON = ('127.0.0.1', int(sys.argv[2]) if len(sys.argv) > 2 else 20402)

def frame(cmd, payload=b''):
    body = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(body) + 2) + body

def u16(v): return struct.pack('<H', v)
def u32(v): return struct.pack('<I', v)
def u64(v): return struct.pack('<Q', v)
def wstr(s):
    return u16(len(s)) + s.encode('utf-16le')

def raw_frame(sock, timeout=5):
    sock.settimeout(timeout)
    head = b''
    while len(head) < 2:
        c = sock.recv(2 - len(head))
        if not c: return None
        head += c
    total = struct.unpack('<H', head)[0]
    data = b''
    while len(data) < total - 2:
        c = sock.recv(total - 2 - len(data))
        if not c: return None
        data += c
    return head + data

def probe(name, port, cmd, payload, hello=None):
    s = socket.create_connection(('127.0.0.1', port), 5)
    if hello:
        s.sendall(frame(*hello))
        raw_frame(s)
    s.sendall(frame(cmd, payload))
    r = raw_frame(s)
    print(name, r.hex() if r else 'NONE')
    s.close()

hello = u16(109) + u16(10) + u32(0x7f000001) + u16(10100) + wstr('garena')
gate = (1, u16(4) + u16(10) + u16(7801))
cases = {
    'game_hello':   (GAME[1], 1, hello, None),
    'game_hello_bad': (GAME[1], 1, u16(1) + u16(10) + u32(0x7f000001) + u16(10100) + wstr('garena'), None),
    'cmd59':        (GAME[1], 59, u16(1) + u64(0xA1) + u64(0) + b'\x00' * 24, None),
    'gate_hello':   (ECON[1], 1, gate[1], None),
    'ping_relay':   (ECON[1], 9, u16(0) + u16(7801) + u64(1) + u16(1031) + u64(0) + u64(7), gate),
}
name = sys.argv[3] if len(sys.argv) > 3 else 'game_hello'
port, cmd, payload, hello_first = cases[name]
probe(name, port, cmd, payload, hello=hello_first)
