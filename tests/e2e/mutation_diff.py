#!/usr/bin/env python3
"""Mutate one DB field, capture original + reconstruction, compare replies."""
import socket
import struct
import subprocess
import sys

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]


def sql(s):
    return subprocess.run(SQL + ["SET QUOTED_IDENTIFIER ON; " + s], capture_output=True, text=True).stdout


def capture(port, tag):
    # caller restarts daemons; this only probes
    s = socket.create_connection(("127.0.0.1", port), 3)
    body = struct.pack("<H", 25) + struct.pack("<QQQQ", 2, 171, 0, 0)
    s.sendall(struct.pack("<H", len(body) + 2) + body)
    s.settimeout(5)
    data = b""
    while True:
        try:
            r = s.recv(65536)
            if not r:
                break
            data += r
        except Exception:
            break
    s.close()
    open("analysis/md_%s.bin" % tag, "wb").write(data)
    return data


def defrag(data):
    out = b""
    off = 0
    while off + 8 <= len(data):
        (ln,) = struct.unpack_from("<H", data, off)
        if ln < 8 or off + ln > len(data):
            break
        out += data[off + 8:off + ln]
        off += ln
    return out


if __name__ == "__main__":
    print("usage: see shell script that restarts daemons")
