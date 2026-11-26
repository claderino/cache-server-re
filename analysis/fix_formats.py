#!/usr/bin/env python3
"""Replace heuristic 'longest format' with decompose-call-aware extraction."""
import re, json, os
base = r'C:\serverside_re\cache\analysis'
data = open(os.path.join(base,'mem','image.raw'),'rb').read()
BASE = 0x7ff674080000
fmt_re = re.compile(r'[cQhEUQCuisdfqobKP;]{2,40}')

def resolve(addr):
    off = addr - BASE
    if off < 0 or off >= len(data): return None
    s = data[off:off+48].split(b'\x00')[0]
    try: s = s.decode('ascii')
    except: return None
    return s if fmt_re.fullmatch(s) else None

def extract(body, all_formats):
    # Look specifically at decompose call sites.
    for line in body.splitlines():
        if any(k in line for k in ('FUN_7ff674132ab0','FUN_7ff67413acb0','FUN_7ff674132b50','FUN_7ff67413acf0')):
            m = re.search(r'DAT_(7ff674[0-9a-f]+)', line)
            if m:
                f = resolve(int(m.group(1),16))
                if f: return f
            m = re.search(r'"([cQhEUQCuisdfqobKP;]{2,40})"', line)
            if m: return m.group(1)
            # vtable format-setter on a previous/next line
        if 'puVar4[5] + 8' in line or 'SetFormat' in line:
            m = re.search(r'"([cQhEUQCuisdfqobKP;]{2,40})"', line)
            if m: return m.group(1)
    # fallback: shortest plausible request format
    cands = [f for f in all_formats if f.startswith('h')]
    return min(cands, key=len) if cands else 'h'

funcs = {}
cur=None; body=[]
for line in open(os.path.join(base,'decomp','handler.c'), encoding='utf-8', errors='replace'):
    m = re.match(r'// ===== sub_[0-9a-fA-F]+\s+(\S+)', line)
    if m:
        if cur: funcs[cur]='\n'.join(body)
        cur=m.group(1); body=[line]
    elif cur: body.append(line)
if cur: funcs[cur]='\n'.join(body)

allf = json.load(open(os.path.join(base,'resolved_formats.json'),encoding='utf-8'))
out = {name: extract(b, allf.get(name, [])) for name,b in funcs.items()}
json.dump(out, open(os.path.join(base,'decompose_formats.json'),'w'), indent=1)
print('resolved', len(out), 'formats; sample')
for k in ('HandleCacheGame_RetrievePostCountReq','HandleCacheGame_CreateCharacterReq','HandleCacheGame_RetrieveBuilderRightReq'):
    print(' ', k, '->', out.get(k))
