import re
h = open(r'C:\serverside_re\cache\src\Cache\CacheSessionHandler.cpp', encoding='utf-8').read()
g = open(r'C:\serverside_re\cache\src\Cache\CacheGeneratedHandlers.cpp', encoding='utf-8').read()
# explicit non-null entries in initializer (rough: count '&Handle' occurrences in table region)
tbl = h[h.find('PacketHandlerFn g_gameHandlers'):h.find('PacketHandlerFn g_economyHandlers')]
explicit = len(re.findall(r'&Handle\w+', tbl))
generated = len(re.findall(r'if \(!g_gameHandlers\[\d+\]\)', g))
table = open(r'C:\serverside_re\cache\analysis\command_tables.txt', encoding='utf-16', errors='replace').read()
game_section = table[table.find('--- GAME'):table.find('--- GATE')]
populated = len(re.findall(r'rva_0x[1-9a-f]', game_section))
print('game populated commands in dumped table:', populated)
print('explicit handlers in source table:', explicit)
print('generated handlers installed:', generated)
print('total installed (upper bound):', explicit + generated)
