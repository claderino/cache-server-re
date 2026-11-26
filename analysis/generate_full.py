#!/usr/bin/env python3
"""Generate data-driven full command-handler and stored-procedure tables for CacheDaemon."""
import re, json, os

base = r'C:\serverside_re\cache\analysis'
src = r'C:\serverside_re\cache\src\Cache'

# ---------- load manifests --------------------------------------------------------------------
formats = json.load(open(os.path.join(base, 'decompose_formats.json'), encoding='utf-8'))
job_map = json.load(open(os.path.join(base, 'handler_job_proc2.json'), encoding='utf-8'))
db_c = open(os.path.join(base, 'decomp', 'db.c'), encoding='utf-8', errors='replace').read()
handler_c = open(os.path.join(base, 'decomp', 'handler.c'), encoding='utf-8', errors='replace').read()
tables = open(os.path.join(base, 'command_tables.txt'), encoding='utf-16', errors='replace').read()

# ---------- all stored procedures -------------------------------------------------------------
import glob
all_decomp = ''.join(open(f, encoding='utf-8', errors='replace').read()
                     for f in glob.glob(os.path.join(base, 'decomp', '*.c')))
sql_full = sorted(set(re.findall(r'\{\?=CALL dbo\.usp_[A-Za-z0-9_]+\([^)]*\)\}', all_decomp)))
sqls = [(re.search(r'usp_[A-Za-z0-9_]+', q).group(0), q) for q in sql_full]
print('SQL procedures found:', len(sqls))

# CacheDB function -> proc names
db_funcs = {}
cur = None; body = []
for line in db_c.splitlines():
    m = re.match(r'// ===== sub_[0-9a-fA-F]+\s+(CacheDB__\S+)', line)
    if m:
        if cur: db_funcs[cur] = body
        cur = m.group(1); body = []
    elif cur: body.append(line)
if cur: db_funcs[cur] = body

db_map = {}
for name, b in db_funcs.items():
    procs = sorted(set(re.findall(r'\{\?=CALL dbo\.(usp_[A-Za-z0-9_]+)', '\n'.join(b))))
    if procs: db_map[name.replace('CacheDB__','')] = procs

# ---------- command table ---------------------------------------------------------------------
entries = []
section = None
for line in tables.splitlines():
    if line.startswith('--- GAME'): section='game'; continue
    if line.startswith('--- GATE'): section='gate'; continue
    if line.startswith('--- ECONOMY'): section='economy'; continue
    m = re.match(r'cmd\s+(\d+):\s+rva_(0x[0-9a-f]+)\s+(\S+)', line)
    if not m or m.group(3)=='-': continue
    cmd, rva, name = int(m.group(1)), int(m.group(2), 16), m.group(3)
    rva_names = {
        0x4cc00:'RetrieveFactionStatistics', 0x51590:'RegisterPawn',
        0x55cb0:'ReportPostDetachmentResult', 0x5a310:'LeaveGuild',
        0x5a9e0:'UpdateGuildNotificationMessage',
        0x5c230:'DepositInGuildBankByManager',
        0x5c7e0:'WithdrawFromGuildBankByManager',
        0x5d3a0:'DonateGuildCraftNormalMaterial',
        0x5dbc0:'DonateGuildCraftBrandMaterial',
        0x5e8c0:'DonateGuildUniformMaterial',
    }
    if name == '?' and rva in rva_names:
        name = 'HandleCacheGame_' + rva_names[rva] + 'Req'
    if name != '-':
        entries.append((section, cmd, rva, name))
print('populated commands:', len(entries))

# handler begin/end lines
hlines = {}
cur = None; body=[]
for line in handler_c.splitlines():
    m = re.match(r'// ===== sub_[0-9a-fA-F]+\s+(Handle\S+)', line)
    if m:
        if cur: hlines[cur] = body
        cur = m.group(1); body=[]
    elif cur: body.append(line)
if cur: hlines[cur]=body

def lines_for(name, token):
    b = '\n'.join(hlines.get(name, []))
    ms = re.findall(r'FUN_7ff674131d20\(\s*\d+,\s*L"([^"]+)",\s*(0x[0-9a-f]+),\s*L?"[^"]*' + re.escape(token), b)
    return (ms[0][0], ms[0][1]) if ms else ('CachePacketHandler.cpp', '0x33')

# proc for handler: strip prefixes/suffix and match CacheDB name
def proc_for(name):
    core = re.sub(r'^HandleCache(Game|Economy)_?', '', name)
    core = re.sub(r'(Req|Notify|ReqFor\w+)$', '', core)
    if core in db_map: return db_map[core][0]
    # try progressively shorter prefixes
    for k in range(len(core), 3, -1):
        p = core[:k]
        if p in db_map: return db_map[p][0]
    # generic fallback for post/pawn/guild families
    low = core.lower()
    for key, procs in db_map.items():
        if key.lower() in low or low in key.lower(): return procs[0]
    return 'usp_RetrieveBuilderRight'

# ---------- generate proc table ---------------------------------------------------------------
proc_h = ['// Generated from analysis/decomp/db.c - all stored procedures used by the original.',
          '#pragma once', '#include <cstddef>', '', 'namespace cached {',
          'struct ProcEntry { const char* name; const char* sql; };',
          'extern const ProcEntry kProcTable[];',
          'extern const size_t kProcTableCount;',
          'const char* FindProcSql(const char* name);','}', '']
open(os.path.join(src,'CacheProcTable.h'),'w',encoding='utf-8').write('\n'.join(proc_h))

proc_cpp = ['#include "CacheProcTable.h"','#include <cstring>','','namespace cached {','const ProcEntry kProcTable[] = {']
for p in sqls:
    proc_cpp.append('    {"%s", "%s"},' % p)
proc_cpp += ['};', f'const size_t kProcTableCount = {len(sqls)};',
 'const char* FindProcSql(const char* name) {',
 '    for (size_t i = 0; i < kProcTableCount; ++i)',
 '        if (strcmp(kProcTable[i].name, name) == 0) return kProcTable[i].sql;',
 '    return NULL;', '}', '', '} // namespace cached','']
open(os.path.join(src,'CacheProcTable.cpp'),'w',encoding='utf-8').write('\n'.join(proc_cpp))

# ---------- generate handlers -----------------------------------------------------------------
generated = []
for section, cmd, rva, name in entries:
    if section != 'game':
        continue  # gate/economy handlers are implemented in CacheSessionHandler.cpp
    fmts = formats.get(name, [])
    dec_fmt = fmts[0] if fmts else 'h'
    proc = proc_for(name)
    if name in job_map and job_map[name]['procs']:
        proc = job_map[name]['procs'][0]
    manual = {
        'HandleCacheGame_HelloReq': None,
        'HandleCacheGame_UpdateCacheNotify': None,
        'HandleCacheGame_DeleteCacheNotify': None,
        'HandleCacheGame_InsertCacheReq': None,
        'HandleCacheGame_UnloadCacheNotify': None,
        'HandleCacheGame_UnloadCharacterReq': None,
        'HandleCacheGame_RetrievePostCountReq': None,
        'HandleCacheGame_DeliverPostReq': 'usp_RegisterPost',
        'HandleCacheGame_RetrievePostBriefListReq': 'usp_LoadPostList',
        'HandleCacheGame_RetrievePostReq': 'usp_ReadPost',
        'HandleCacheGame_DetachPostAttachmentReq': 'usp_TryPostItemDetachment',
        'HandleCacheGame_DetachPostItemForInsertReq': 'usp_TryPostItemDetachment',
        'HandleCacheGame_DetachPostItemForUpdateReq': 'usp_TryPostItemDetachment',
        'HandleCacheGame_MarkPostTypeToExpressReq': 'usp_ChangePostType',
        'HandleCacheGame_LoadGuildListReq': 'usp_LoadGuildList',
        'HandleCacheGame_LoadGuildContentsListReq': 'usp_LoadGuildMemberList',
        'HandleCacheGame_TryWarehouseItemAcquisitionReq': 'usp_BeginPropertyTransaction',
        'HandleCacheGame_ReportPostDetachmentResultReq': None,
    }
    if name in manual:
        proc = manual[name] or ''
    file, begin = lines_for(name, '<BEGIN PACKET HANDLER>')
    _, end = lines_for(name, '<END PACKET HANDLER>')
    fn = f'HandleGenerated_{section}_{cmd}'
    generated.append((section, cmd, rva, name, fn, dec_fmt, proc, file, begin, end))

gen_h = ['// Generated handlers for every populated cache-game command (from the dumped table).',
         '#pragma once','#include "../BloodLib/BloodLib.h"','#include "../BloodLib/Packet.h"',
         '#include "../BloodLib/Session.h"','','namespace cached {','']
for _,_,_,_,fn,_,_,_,_,_ in generated:
    gen_h.append(f'bool {fn}(blood::Session* s, blood::Packet* p);')
gen_h += ['','// Install the generated handlers into the game/economy command tables.',
          'void InstallGeneratedHandlers();','','} // namespace cached','']
open(os.path.join(src,'CacheGeneratedHandlers.h'),'w',encoding='utf-8').write('\n'.join(gen_h))

gen_cpp = ['// Generated data-driven handlers. Wire formats, log file/line and stored-procedure',
           '#include "CacheGeneratedHandlers.h"',
           '#include "CacheDaemon.h"','#include "CacheDB.h"','#include "CacheProcTable.h"',
           '#include "CacheSessionHandler.h"','#include <vector>','#include <string>','',
           'namespace cached {','namespace {',
           'bool DecomposeGeneric(blood::Packet* p, const char* fmt, std::vector<DbParam>& out) {',
           '    if (!p || !p->current) return false;',
           '    const unsigned char* raw = reinterpret_cast<const unsigned char*>(p->current->fields);',
           '    size_t len = p->current->size > 2 ? p->current->size - 2 : 0;',
           '    size_t off = 0;',
           '    for (const char* f = fmt; *f; ++f) {',
           '        DbParam v = {0,0,NULL};',
           '        auto need = [&](size_t n){ return off + n <= len; };',
           '        switch (*f) {',
           "        case 'c': case 'Q': if (!need(1)) return false; v.kind=0; v.num=raw[off]; off+=1; break;",
           "        case 'h': case 'E': case 'U': case 'C': case 'u':",
           "            if (!need(2)) return false; v.kind=0; v.num=*(const unsigned short*)(raw+off); off+=2; break;",
           "        case 'i': case 'd': case 'f':",
           "            if (!need(4)) return false; v.kind=0; v.num=*(const unsigned int*)(raw+off); off+=4; break;",
           "        case 'q': case 'o':",
           "            if (!need(8)) return false; v.kind=0; v.num=*(const unsigned long long*)(raw+off); off+=8; break;",
           "        case 's': {",
           "            if (!need(2)) return false; int n=*(const short*)(raw+off); off+=2;",
           "            if (n<0 || !need((size_t)n*2)) return false;",
           "            v.kind=1; v.text=(const wchar_t*)(raw+off); v.num=n; off+=(size_t)n*2; break; }",
           "        default: break;",
           '        }',
           '        out.push_back(v);',
           '    }',
           '    return true;',
           '}',
           'void SendFmt(blood::Session* s, const char* fmt, ...) {',
           '    va_list ap; va_start(ap, fmt);',
           '    blood::Session_SendPacket(s, fmt, &ap); va_end(ap);',
           '}',
           '} // anonymous namespace','',
           'void InstallGeneratedHandlers() {',
           '    extern PacketHandlerFn g_gameHandlers[206];',
           '    extern PacketHandlerFn g_economyHandlers[10];',
           '']
for section, cmd, rva, name, fn, dec_fmt, proc, file, begin, end in generated:
    gen_cpp.append(f'    if (!g_{section}Handlers[{cmd}]) g_{section}Handlers[{cmd}] = &{fn};')
gen_cpp += ['}','']

for section, cmd, rva, name, fn, dec_fmt, proc, file, begin, end in generated:
    gen_cpp += [
      f'bool {fn}(blood::Session* s, blood::Packet* p) {{',
      f'    LogLine(1, L"{file}", {begin}, L"[%s], %s; <BEGIN PACKET HANDLER>",',
      f'            L"cache packet handler", L"{name}");',
      f'    std::vector<DbParam> values;',
      f'    if (!DecomposeGeneric(p, "{dec_fmt}", values)) {{',
      f'        LogLine(0, L"{file}", {begin}, L"[%s], %s; failed to decompose packet",',
      f'                L"cache packet handler", L"{name}");',
      f'        blood::u16 cmd = blood::Packet_GetCommand(p);',
      f'        SendFmt(s, "hh", 3, 2);',
      f'        return true;',
      f'    }}',
      f'    const char* sql = FindProcSql("{proc}");',
      f'    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;',
      f'    unsigned long long tid = values.size() > 2 ? values[2].num : 0;',
      f'    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);',
      f'    LogLine(3, L"{file}", {end}, L"[%s], %s; <END PACKET HANDLER>",',
      f'            L"cache packet handler", L"{name}");',
      f'    return ret == 0;',
      f'}}','']
gen_cpp += ['} // namespace cached','']
open(os.path.join(src,'CacheGeneratedHandlers.cpp'),'w',encoding='utf-8').write('\n'.join(gen_cpp))
print('generated handlers:', len(generated))
print('sample:', generated[:3])

