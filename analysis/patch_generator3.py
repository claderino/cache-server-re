p = r'C:\serverside_re\cache\analysis\generate_full.py'
s = open(p, encoding='utf-8').read()
s = s.replace('v.type=0', 'v.kind=0')
s = s.replace('v.type=1', 'v.kind=1')
open(p, 'w', encoding='utf-8').write(s)
print('patched')
