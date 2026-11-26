p = r'C:\serverside_re\cache\analysis\generate_full.py'
s = open(p, encoding='utf-8').read()
s = s.replace("    if name.startswith('HandleCacheGate') or name.startswith('HandleCacheEconomy'):\n        continue  # economy handlers already implemented separately",
              "    if section != 'game':\n        continue  # gate/economy handlers are implemented in CacheSessionHandler.cpp")
s = s.replace("fn = f'HandleGenerated_{cmd}'", "fn = f'HandleGenerated_{section}_{cmd}'")
s = s.replace("proc_cpp = ['#include \"CacheProcTable.h\"','','namespace cached {'",
              "proc_cpp = ['#include \"CacheProcTable.h\"','#include <cstring>','','namespace cached {'")
open(p, 'w', encoding='utf-8').write(s)
print('patched')
