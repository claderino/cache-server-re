import re
s=open(r'C:\serverside_re\cache\src\Cache\CacheProcTable.cpp',encoding='utf-8').read()
names=re.findall(r'\{"(usp_[A-Za-z0-9_]+)"',s)
for q in ['PostList','RegisterPost','ReadPost','TryPostItem','ChangePostType','GuildList','GuildMemberList','Warehouse','PropertyTransaction']:
 print(q,[n for n in names if q.lower() in n.lower()][:10])
