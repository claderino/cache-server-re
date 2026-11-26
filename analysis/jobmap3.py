import re, os, json
base=r'C:\serverside_re\cache\analysis'
def loads(name):
    return open(os.path.join(base,'decomp',name+'.c'),encoding='utf-8',errors='replace').read()
db=loads('db'); fw=loads('framework'); hd=loads('handler')
# db function -> proc
chunks={}; cur=None; body=[]
for line in db.splitlines():
    m=re.match(r'// ===== sub_[0-9a-fA-F]+\s+(\S+)',line)
    if m:
        if cur: chunks[cur]='\n'.join(body)
        cur=m.group(1); body=[]
    elif cur: body.append(line)
if cur: chunks[cur]='\n'.join(body)
dbmap={}
for n,b in chunks.items():
    if n.startswith('CacheDB__'):
        p=sorted(set(re.findall(r'\{\?=CALL dbo\.(usp_[A-Za-z0-9_]+)',b)))
        if p: dbmap[n[len('CacheDB__'):]]=p
print('dbmap',len(dbmap))
# all framework functions by name
chunks={}; cur=None; body=[]
for line in fw.splitlines():
    m=re.match(r'// ===== sub_[0-9a-fA-F]+\s+(\S+)',line)
    if m:
        if cur: chunks[cur]='\n'.join(body)
        cur=m.group(1); body=[]
    elif cur: body.append(line)
if cur: chunks[cur]='\n'.join(body)
jobproc={}
for n,b in chunks.items():
    m=re.match(r'(\w+Job)__',n)
    if not m: continue
    calls=sorted(set(re.findall(r'CacheDB__(\w+)\s*\(',b)))
    procs=[]
    for c in calls: procs+=dbmap.get(c,[])
    if procs: jobproc[m.group(1)]=sorted(set(procs))
print('jobs with procs',len(jobproc))
# handlers
chunks={}; cur=None; body=[]
for line in hd.splitlines():
    m=re.match(r'// ===== sub_[0-9a-fA-F]+\s+(\S+)',line)
    if m:
        if cur: chunks[cur]='\n'.join(body)
        cur=m.group(1); body=[]
    elif cur: body.append(line)
if cur: chunks[cur]='\n'.join(body)
mapping={}
for n,b in chunks.items():
    if not n.startswith('HandleCacheGame_'): continue
    jobs=sorted(set(re.findall(r'\b(\w+Job)__',b)))
    procs=[]
    for j in jobs: procs+=jobproc.get(j,[])
    if procs: mapping[n]={'jobs':jobs,'procs':sorted(set(procs))}
print('handlers mapped',len(mapping))
json.dump(mapping,open(os.path.join(base,'handler_job_proc2.json'),'w'),indent=1)
for k in list(mapping)[:20]: print(k,'->',mapping[k]['procs'][:3])
