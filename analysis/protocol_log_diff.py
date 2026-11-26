#!/usr/bin/env python3
"""Normalize volatile fields and diff handler log lines from two daemon runs."""
import re, sys, difflib

def norm(path, keep):
    out=[]
    for line in open(path, encoding='utf-8', errors='replace'):
        if not any(k in line for k in keep): continue
        line=re.sub(r'^\d{4}/\d\d/\d\d-\d\d:\d\d:\d\d\.\d{3},','',line.strip())
        line=re.sub(r'session:0x[0-9A-Fa-f]+','session:0xPTR',line)
        line=re.sub(r'session-id:0x[0-9A-Fa-f]+','session-id:0xSID',line)
        line=re.sub(r'id:0x[0-9A-Fa-f]+','id:0xSID',line)
        out.append(line)
    return out

keep=['HandleCacheGame_HelloReq','HandleCacheGateHello','HandleCacheEconomyPingReq','HandleCacheGateFragmentRelay']
a=sorted(set(norm(sys.argv[1],keep))); b=sorted(set(norm(sys.argv[2],keep)))
d=list(difflib.unified_diff(a,b,fromfile='original',tofile='reconstruction',lineterm=''))
print('\n'.join(d) if d else f'IDENTICAL unique handler log lines: {len(a)}')
print(f'original unique={len(a)} reconstruction unique={len(b)}')
