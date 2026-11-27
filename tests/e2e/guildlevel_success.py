#!/usr/bin/env python3
"""Differential for the successful usp_UpdateGuildLevel path.

Resets the guild bank balance before each probe so both daemons see the same
state. Start each daemon fresh before invoking (the original closes its
listener after one connection).
"""
import socket, struct, subprocess, sys

port = int(sys.argv[1])
name = 'Auriel'
payload = (struct.pack('<QQQ', 2, 171, 6) + struct.pack('<H', len(name)) +
           name.encode('utf-16le') + bytes([1]) + struct.pack('<H', 1) +
           struct.pack('<iHi', 810603, 1, 100))

subprocess.run(['sqlcmd', '-S', 'localhost\\SQLEXPRESS', '-E', '-d', 'BlGame01_RE',
                '-Q', "UPDATE dbo.GuildBank SET ItemAmount=1000 WHERE GuildID=6 AND ItemDataID=810603; "
                      "UPDATE dbo.Guild SET GuildLevel=6 WHERE GuildID=6"],
               capture_output=True)

b = struct.pack('<H', 128) + payload
s = socket.create_connection(('127.0.0.1', port), 3)
s.sendall(struct.pack('<H', len(b) + 2) + b)
s.settimeout(3)
head = s.recv(2)
n = struct.unpack('<H', head)[0]
out = head
while len(out) < n:
    chunk = s.recv(n - len(out))
    if not chunk:
        break
    out += chunk
print(n, out.hex())

row = subprocess.run(['sqlcmd', '-S', 'localhost\\SQLEXPRESS', '-E', '-d', 'BlGame01_RE',
                      '-Q', "SELECT ItemAmount FROM dbo.GuildBank WHERE GuildID=6 AND ItemDataID=810603",
                      '-W', '-h', '-1'], capture_output=True, text=True).stdout.strip()
print('BANK', row)
