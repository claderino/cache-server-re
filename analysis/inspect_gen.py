import re, collections
s = open(r'C:\serverside_re\cache\src\Cache\CacheGeneratedHandlers.cpp', encoding='utf-8').read()
print('procs:', collections.Counter(re.findall(r'FindProcSql\("([A-Za-z0-9_]+)"\)', s)).most_common(15))
print('begin lines:', collections.Counter(re.findall(r'LogLine\(1, L"CachePacketHandler.cpp", (0x[0-9a-f]+)', s)).most_common(10))
