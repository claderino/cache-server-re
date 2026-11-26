#!/usr/bin/env python3
"""Extract a per-handler manifest from Ghidra decompilation.

Outputs analysis/handler_manifest.tsv with:
cmd, rva, name, file, begin_line, decompose_formats, sql_procs, compose_formats, log_messages
"""
import re, sys, json, os

base = r'C:\serverside_re\cache\analysis'
handler_c = os.path.join(base, 'decomp', 'handler.c')
db_c = os.path.join(base, 'decomp', 'db.c')
tables = os.path.join(base, 'command_tables.txt')

# --- command table ---------------------------------------------------------------------------
entries = {}
for line in open(tables, encoding='utf-16', errors='replace'):
    m = re.match(r'cmd\s+(\d+):\s+rva_(0x[0-9a-f]+)\s+(\S+)', line)
    if m:
        cmd, rva, name = int(m.group(1)), int(m.group(2), 16), m.group(3)
        if name != '-':
            entries[rva] = (cmd, name)

# --- split decomp into functions --------------------------------------------------------------
def split_functions(path):
    funcs = {}
    cur_name = None
    body = []
    for line in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'// ===== sub_([0-9a-fA-F]+)\s+(\S+)', line)
        if m:
            if cur_name:
                funcs[int(cur_name, 16)] = '\n'.join(body)
            cur_name = m.group(1)
            body = [line]
        elif cur_name:
            body.append(line)
    if cur_name:
        funcs[int(cur_name, 16)] = '\n'.join(body)
    return funcs

hfuncs = split_functions(handler_c)
dbfuncs = split_functions(db_c)

# map CacheDB function name -> SQL procedure list
db_sql = {}
for rva, body in dbfuncs.items():
    name = re.search(r'// ===== sub_[0-9a-fA-F]+\s+(\S+)', body)
    if not name: continue
    procs = re.findall(r'\{=\?CALL dbo\.(usp_[A-Za-z0-9_]+)', body)
    if procs:
        db_sql[name.group(1)] = sorted(set(procs))

# --- extract per handler ---------------------------------------------------------------------
rows = []
for rva, (cmd, name) in sorted(entries.items()):
    body = hfuncs.get(rva, '')
    if not body: continue
    begin = re.findall(r'FUN_7ff674131d20\(\s*\d+,\s*L"([^"]+)",\s*(0x[0-9a-f]+),\s*L"\[%s\], %s; <BEGIN PACKET HANDLER>"', body)
    end = re.findall(r'FUN_7ff674131d20\(\s*\d+,\s*L"([^"]+)",\s*(0x[0-9a-f]+),\s*L"\[%s\], %s; <END PACKET HANDLER>"', body)
    fmts = re.findall(r'FUN_7ff674132ab0\([^;]*?"([a-zA-Z;]{2,40})"', body)
    fmts += re.findall(r'\)\([^;]*?,"([a-zA-Z;]{2,40})",\s*\d+\)', body)  # vtable format setters
    fmts += re.findall(r'local_\w+\s*=\s*"([a-zA-Z;]{2,40})"', body)
    fmts = sorted(set(f for f in fmts if re.fullmatch(r'[cQhEUQCuisdfqobKP;]+', f)))
    # SQL used directly in the handler or via a CacheDB call
    procs = sorted(set(re.findall(r'\{=\?CALL dbo\.(usp_[A-Za-z0-9_]+)', body)))
    called = re.findall(r'CacheDB__([A-Za-z0-9_]+)\s*\(', body)
    for c in called:
        procs += db_sql.get('CacheDB__' + c, [])
    procs = sorted(set(procs))
    # log messages with line numbers
    logs = re.findall(r'FUN_7ff674131d20\(\s*(\d+),\s*L"([^"]+)",\s*(0x[0-9a-f]+),\s*(L?"[^"]*")', body)
    rows.append(dict(cmd=cmd, rva=rva, name=name, begin=begin[:1], end=end[-1:],
                     formats=fmts[:6], procs=procs[:12], logs=logs[:20]))

out = os.path.join(base, 'handler_manifest.json')
json.dump(rows, open(out, 'w', encoding='utf-8'), indent=1)
print(f'{len(rows)} handlers -> {out}')
for r in rows[:12]:
    print(r['cmd'], r['name'], r['formats'], r['procs'][:3])
