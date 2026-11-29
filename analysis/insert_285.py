p = 'src/Cache/CacheSessionHandler.cpp'
s = open(p, encoding='utf-8').read()
new = open('analysis/new_285.txt', encoding='utf-8').read().rstrip() + '\n\n'
s = s.replace('} // namespace cached', new + '} // namespace cached')
open(p, 'w', encoding='utf-8').write(s)
print('inserted', len(new))
