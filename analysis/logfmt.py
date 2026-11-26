#!/usr/bin/env python3
"""Extract (file, line, format string) triples from Ghidra-decompiled C.

    python logfmt.py                 all interesting log formats
    python logfmt.py cache|sync      regex filter (case insensitive)
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DECOMP = os.path.join(HERE, "decomp")
LIT = re.compile(r'L"((?:[^"\\]|\\.)*)"')
SRCLINE = re.compile(r'L"([A-Za-z0-9_.\\\-]+\.(?:cpp|h|hpp))",\s*(0x[0-9A-Fa-f]+|\d+)')


def main():
    pat = re.compile(sys.argv[1], re.I) if len(sys.argv) > 1 else re.compile(
        r"cache|sync|port|config|network|packet|listen|insert|delete|sql|db|version|daemon", re.I)
    seen = {}
    for path in sorted(glob.glob(os.path.join(DECOMP, "*.c"))):
        lines = open(path, encoding="utf-8", errors="replace").read().splitlines()
        hdr = None
        for i, line in enumerate(lines):
            if line.startswith("// ===== "):
                parts = line[9:].split()
                hdr = "%s:%s" % (parts[0][4:], parts[1]) if len(parts) > 1 else parts[0]
            if 'L"' not in line:
                continue
            ctx = " ".join(lines[i:i + 9])
            m = SRCLINE.search(ctx)
            if not m:
                continue
            f, ln = m.group(1), int(m.group(2), 0)
            for lit in LIT.findall(line):
                if "%" in lit and len(lit) > 12 and pat.search(lit):
                    seen.setdefault((f, ln), set()).add((lit, hdr, os.path.basename(path)))
    for (f, ln), vals in sorted(seen.items()):
        for lit, hdr, fn in sorted(vals):
            print("%s:%-4d %-12s %s" % (f, ln, hdr, lit[:240]))
    print("\n%d (file,line) pairs" % len(seen))


if __name__ == "__main__":
    try:
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    except Exception:
        pass
    main()
