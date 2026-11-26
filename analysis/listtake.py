import re
s=open(r'C:\serverside_re\cache\src\Cache\CacheProcTable.cpp',encoding='utf-8').read()
names=re.findall(r'\{"(usp_[A-Za-z0-9_]+)"',s)
print([n for n in names if 'Take' in n])
