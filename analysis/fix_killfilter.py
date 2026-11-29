import glob, os
roots = [r'C:\serverside_re\cache\analysis', r'C:\serverside_re\cache\tests\e2e']
old_dq = 'r' + chr(34) + chr(92)*2 + '*'
new_dq = 'r' + chr(34) + chr(92) + '*'
old_sq = "r'" + chr(92)*2 + '*'
new_sq = "r'" + chr(92) + '*'
count = 0
for root in roots:
    for p in glob.glob(os.path.join(root, '*.py')):
        s = open(p, encoding='utf-8', errors='replace').read()
        n = s.replace(old_dq, new_dq).replace(old_sq, new_sq)
        if n != s:
            open(p, 'w', encoding='utf-8').write(n)
            count += 1
            print('fixed', os.path.basename(p))
print('files fixed', count)
