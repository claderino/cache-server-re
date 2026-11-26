#!/usr/bin/env python3
"""Normalize volatile fields and diff original vs reconstructed startup logs."""
import re, sys

def normalize(path):
    out = []
    for line in open(path, encoding='utf-8', errors='replace'):
        line = line.rstrip('\r\n')
        line = re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},', '', line)
        line = re.sub(r'loading time: \d+', 'loading time: N', line)
        line = re.sub(r'portNumber:\d+', 'portNumber:N', line)
        line = re.sub(r'port-id:1', 'port-id:P', line)
        line = re.sub(r'session:0x[0-9A-Fa-f]+', 'session:0xPTR', line)
        line = re.sub(r'session-id:0x[0-9A-Fa-f]+', 'session-id:0xSID', line)
        line = re.sub(r'session id:\d+', 'session id:N', line)
        line = re.sub(r'ip:[\d.]+, port:\d+', 'ip:IP, port:PORT', line)
        line = re.sub(r'socket:0x[0-9A-Fa-f]+', 'socket:0xSOCK', line)
        line = re.sub(r'\((\d{8}-\d{6},\d+)\)', '(TIME,PID)', line)
        out.append(line)
    return out

a = normalize(sys.argv[1])
b = normalize(sys.argv[2])
# compare only startup lines (before any 'session' line)
def trim(lines):
    return [x for x in lines if not re.search(r'session|Port\.cpp|Session\.cpp', x)]
a, b = trim(a), trim(b)
import difflib
diff = list(difflib.unified_diff(a, b, fromfile='original', tofile='reconstruction', lineterm=''))
print('\n'.join(diff) if diff else f'IDENTICAL startup log lines: {len(a)}')
print(f'MATCH: {len(a)} original lines vs {len(b)} reconstructed lines')
