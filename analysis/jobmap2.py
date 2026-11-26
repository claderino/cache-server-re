import re, os, json
base=r'C:\serverside_re\cache\analysis'
fw=open(os.path.join(base,'decomp','framework.c'),encoding='utf-8',errors='replace').read()
db=open(os.path.join(base,'decomp','db.c'),encoding='utf-8',errors='replace').read()
# db function -> proc (use wide regex)
funcs={}; cur=None; body=[]
for line in db.splitlines():
    m=re.match(r'// ===== sub_[0-9a-fA-F]+\s+(\S+)',line)
    if m:
        if cur: funcs[cur]='\n'.join(body)
        cur=m.group(1); body=[]
    elif cur: body.append(line)
if cur: funcs[cur]='\n'.join(body)
dbmap={}
for n,b in funcs.items():
    if not n.startswith('CacheDB__'): continue
    p=sorted(set(re.findall(r'\{\?=CALL dbo\.(usp_[A-Za-z0-9_]+)',b)))
    if p: dbmap[n[len('CacheDB__'):]]=p
# job names and their CacheDB calls
jobnames=sorted(set(re.findall(r'// ===== sub_[0-9a-fA-F]+\s+(\w*Job\w*)',fw)))
procs_by_job={}
for j in jobnames:
    # find framework function body for <Job>__handleJob
    pat=r'// ===== sub_[0-9a-fA-F]+\s+'+re.escape(j)+r'__handleJob.*?(?=// ===== sub_|\Z)'
    m=re.search(pat,fw,re.S)
    if not m: continue
    calls=sorted(set(re.findall(r'CacheDB__(\w+)\s*\(',m.group(0))))
    procs=[]
    for c in calls: procs+=dbmap.get(c,[])
    if procs: procs_by_job[j]=sorted(set(procs))
print('jobs with procs',len(procs_by_job))
# handler cores -> best job by token overlap
gen=open(r'C:\serverside_re\cache\src\Cache\CacheGeneratedHandlers.cpp',encoding='utf-8').read()
handlers={}
for m in re.finditer(r'bool (HandleGenerated_game_\d+)\(.*?L"(HandleCacheGame_[A-Za-z0-9_]+)".*?FindProcSql\("(\w+)"\)',gen,re.S):
    handlers[m.group(1)]=(m.group(2),m.group(3))
print('fallback handlers',sum(1 for v in handlers.values() if v[1]=='usp_RetrieveBuilderRight'))
for fn,(name,proc) in handlers.items():
    if proc!='usp_RetrieveBuilderRight': continue
    core=re.sub(r'^HandleCacheGame_','',name)
    core=re.sub(r'(Req|Notify)$','',core)
    cands=[]
    for j,ps in procs_by_job.items():
        jt=re.sub(r'Job$','',j)
        if core and (core.lower() in jt.lower() or jt.lower() in core.lower()):
            cands.append((j,ps))
    if cands:
        print(fn,name,'->',cands[:2])
