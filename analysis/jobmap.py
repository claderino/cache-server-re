import re, os, json
base=r'C:\serverside_re\cache\analysis'
fw=open(os.path.join(base,'decomp','framework.c'),encoding='utf-8',errors='replace').read()
db=open(os.path.join(base,'decomp','db.c'),encoding='utf-8',errors='replace').read()
hd=open(os.path.join(base,'decomp','handler.c'),encoding='utf-8',errors='replace').read()
# db function -> proc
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
# job function -> cache db functions
jobs={}; cur=None; body=[]
for line in fw.splitlines():
    m=re.match(r'// ===== sub_[0-9a-fA-F]+\s+(\S*Job\S*)',line)
    if m:
        if cur: jobs[cur]='\n'.join(body)
        cur=m.group(1); body=[]
    elif cur: body.append(line)
if cur: jobs[cur]='\n'.join(body)
jobproc={}
for name,b in jobs.items():
    calls=sorted(set(re.findall(r'CacheDB__(\w+)\s*\(',b)))
    procs=[]
    for c in calls:
        procs+=dbmap.get(c,[])
    if procs: jobproc[name]=sorted(set(procs))
print('jobs with procs:',len(jobproc))
# handler -> job
hfuncs={}; cur=None; body=[]
for line in hd.splitlines():
    m=re.match(r'// ===== sub_[0-9a-fA-F]+\s+(Handle\S+)',line)
    if m:
        if cur: hfuncs[cur]='\n'.join(body)
        cur=m.group(1); body=[]
    elif cur: body.append(line)
if cur: hfuncs[cur]='\n'.join(body)
out={}
for name,b in hfuncs.items():
    hits=[j for j in jobproc if j in b]
    if hits: out[name]=[(j,jobproc[j]) for j in hits]
print('handlers with job->proc:',len(out))
json.dump({k:v for k,v in out.items()},open(os.path.join(base,'handler_job_proc.json'),'w'),indent=1)
for k in list(out)[:15]:
    print(k,'->',out[k][:2])
