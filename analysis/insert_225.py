p = 'src/Cache/CacheSessionHandler.cpp'
s = open(p, encoding='utf-8').read()
new = open('analysis/new_225.txt', encoding='utf-8').read().rstrip()
s = s.replace('NEW_HANDLER_225', new)
open(p, 'w', encoding='utf-8').write(s)
print('inserted', len(new), 'chars')
