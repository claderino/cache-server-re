import re

h = open(r'C:\serverside_re\cache\analysis\decomp\handler.c', encoding='utf-8', errors='replace').read().splitlines()
t = open(r'C:\serverside_re\cache\analysis\command_tables.txt', encoding='utf-16', errors='replace').read()

cmds = {}
for m in re.finditer(r'cmd\s+(\d+):\s+rva_(0x[0-9a-f]+)\s+(\S+)', t):
    cmds[int(m.group(2), 16)] = (int(m.group(1)), m.group(3))

for i, line in enumerate(h):
    m = re.search(r'// ===== sub_([0-9A-Fa-f]+)\s+(\S+)', line)
    if not m:
        continue
    rva = int(m.group(1), 16)
    if rva not in cmds:
        continue
    name = m.group(2)
    # look ahead 120 lines for a literal format
    fmt = None
    for j in range(i + 1, min(i + 120, len(h))):
        f = re.search(r'132ab0\([^,]+,"([a-zA-Z;]{3,40})"', h[j])
        if f:
            fmt = f.group(1)
            break
        f2 = re.search(r'local_[0-9a-f]+ = "([hqics][a-zA-Z;]{2,30})"', h[j])
        if f2:
            fmt = f2.group(1)
            break
    if fmt and len(fmt) < 16:
        cmd, cname = cmds[rva]
        print(f'cmd {cmd:3} {cname:52} fmt={fmt}')
