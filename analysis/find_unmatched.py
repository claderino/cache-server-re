import re

# parse game command table
s = open(r'C:\serverside_re\cache\analysis\command_tables.txt', encoding='utf-16', errors='replace').read()
named = {}
for m in re.finditer(r'cmd\s+(\d+):\s+rva_(0x[0-9a-f]+)\s+(\S+)', s):
    cmd = int(m.group(1))
    name = m.group(3)
    if name != '-' and name != '?':
        named[cmd] = name

# parse exact overrides from CacheSessionHandler.cpp
p = open(r'C:\serverside_re\cache\src\Cache\CacheSessionHandler.cpp', encoding='utf-8', errors='replace').read()
override = set()
for m in re.finditer(r'g_gameHandlers\[(\d+)\]\s*=\s*&HandleGame', p):
    override.add(int(m.group(1)))

print('Named game commands:', len(named))
print('Exact overrides:', len(override))
print('\nUnmatched named game commands (first 60):')
n = 0
for cmd in sorted(named):
    if cmd not in override:
        print(f'  cmd {cmd:3}: {named[cmd]}')
        n += 1
        if n >= 60:
            break
