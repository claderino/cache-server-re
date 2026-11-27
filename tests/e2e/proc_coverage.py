import re, glob, os

procs = set()
for path in glob.glob(r'C:\serverside_re\cache\analysis\decomp\*.c'):
    text = open(path, errors='ignore').read()
    for m in re.finditer(r'CALL dbo\.(usp_[A-Za-z0-9_]+)', text):
        procs.add(m.group(1))

src = ''
for path in glob.glob(r'C:\serverside_re\cache\src\Cache\*.cpp') + glob.glob(r'C:\serverside_re\cache\src\Cache\*.h'):
    src += open(path, errors='ignore').read()

missing = sorted(p for p in procs if p not in src)
print('total procs in decomp:', len(procs))
print('referenced in source:', len(procs) - len(missing))
print('missing:', len(missing))
for p in missing:
    print(' ', p)
