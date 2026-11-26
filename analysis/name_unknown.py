import re, os
base=r'C:\serverside_re\cache\analysis'
s=open(os.path.join(base,'decomp','unknown.c'),encoding='utf-8',errors='replace').read()
targets=['4CC00','51590','55CB0','5A310','5A9E0','5C230','5C7E0','5D3A0','5DBC0','5E8C0']
chunks={}; cur=None; body=[]
for line in s.splitlines():
    m=re.match(r'// ===== sub_([0-9a-fA-F]+)',line)
    if m:
        if cur: chunks[cur]='\n'.join(body)
        cur=m.group(1); body=[line]
    elif cur: body.append(line)
if cur: chunks[cur]='\n'.join(body)
for t in targets:
    b=chunks.get(t,'')
    names=sorted(set(re.findall(r'L"(HandleCacheGame_[A-Za-z0-9_]+)"',b)))
    logs=sorted(set(re.findall(r'L"\[%s\], %s; ([^"]{12,100})"',b)))
    jobs=sorted(set(re.findall(r'\b(\w+Job)__',b)))
    procs=sorted(set(re.findall(r'usp_[A-Za-z0-9_]+',b)))
    print(t,'names=',names[:3],'jobs=',jobs[:4],'procs=',procs[:4])
    print('   logs=',logs[:3])
