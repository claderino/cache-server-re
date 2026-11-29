p = 'src/Cache/CacheDB.cpp'
s = open(p, encoding='utf-8').read()
anchor = 'int CacheDB_LoadSeasonContentsRankingLog(long long pcId) {'
new = open('analysis/new_duel_db.txt', encoding='utf-8').read().rstrip() + '\n\n'
s = s.replace(anchor, new + anchor, 1)
open(p, 'w', encoding='utf-8').write(s)
print('inserted', len(new))
