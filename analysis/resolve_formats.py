#!/usr/bin/env python3
"""Resolve DAT_... references in handler.c to ASCII packet-format strings using the dump."""
import re, sys, json, os
base = 0x7ff674080000
data = open(r'C:\serverside_re\cache\analysis\mem\image.raw','rb').read()

def read_cstr(off, limit=48):
    if off < 0 or off >= len(data): return ''
    b = data[off:off+limit]
    s = b.split(b'\x00')[0]
    try: return s.decode('ascii')
    except: return ''

def valid_format(s):
    return bool(re.fullmatch(r'[cQhEUQCuisdfqobKP;]{2,40}', s or ''))

def resolve(body):
    out = set()
    for m in re.finditer(r'DAT_(7ff674[0-9a-f]+)', body):
        off = int(m.group(1),16) - base
        s = read_cstr(off)
        if valid_format(s): out.add(s)
    for m in re.finditer(r'"([cQhEUQCuisdfqobKP;]{2,40})"', body):
        out.add(m.group(1))
    return sorted(out)

if __name__ == '__main__':
    funcs = {}
    cur = None; body = []
    for line in open(r'C:\serverside_re\cache\analysis\decomp\handler.c', encoding='utf-8', errors='replace'):
        m = re.match(r'// ===== sub_([0-9a-fA-F]+)\s+(\S+)', line)
        if m:
            if cur: funcs[int(cur,16)] = '\n'.join(body)
            cur = m.group(1); body=[line]
        elif cur: body.append(line)
    if cur: funcs[int(cur,16)] = '\n'.join(body)
    res = {}
    for rva,b in funcs.items():
        n = re.search(r'// ===== sub_[0-9a-fA-F]+\s+(\S+)', b)
        if n: res[n.group(1)] = resolve(b)
    json.dump(res, open(r'C:\serverside_re\cache\analysis\resolved_formats.json','w'), indent=1)
    print('handlers with formats:', sum(1 for v in res.values() if v), '/', len(res))
    for k in list(res)[:8]: print(k, res[k])
