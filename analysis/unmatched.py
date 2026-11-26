import re, json, os
base=r'C:\serverside_re\cache\analysis'
db=open(os.path.join(base,'decomp','db.c'),encoding='utf-8',errors='replace').read()
fw=open(os.path.join(base,'decomp','framework.c'),encoding='utf-8',errors='replace').read()
# gather CacheDB function -> proc
funcs={}; cur=None; body=[]
for line in db.splitlines():
    m=re.match(r'// ===== sub_[0-9a-fA-F]+\s+(CacheDB__\S+)',line)
    if m:
        if cur: funcs[cur]='\n'.join(body)
        cur=m.group(1); body=[]
    elif cur: body.append(line)
if cur: funcs[cur]='\n'.join(body)
dbmap={}
for n,b in funcs.items():
    p=sorted(set(re.findall(r'\{\?=CALL dbo\.(usp_[A-Za-z0-9_]+)',b)))
    if p: dbmap[n.replace('CacheDB__','')]=p
print('dbmap entries',len(dbmap))
gen=open(r'C:\serverside_re\cache\src\Cache\CacheGeneratedHandlers.cpp',encoding='utf-8').read()
for m in re.finditer(r'bool (HandleGenerated_game_\d+)\(.*?FindProcSql\("([A-Za-z0-9_]+)"\)',gen,re.S):
    fn,proc=m.group(1),m.group(2)
    if proc=='usp_RetrieveBuilderRight':
        # find original handler name from same function block
        block=gen[m.start():m.start()+900]
        orig=re.search(r'L"(HandleCacheGame_[A-Za-z0-9_]+)"',block)
        print(fn, orig.group(1) if orig else '?')
