import re

table = {}
for line in open("analysis/command_tables.txt", encoding="utf-16", errors="ignore"):
    m = re.match(r"cmd\s+(\d+): rva_0x([0-9a-f]+)\s+(\S+)", line.strip())
    if m and m.group(2) != "0":
        table[int(m.group(1))] = m.group(3)

exact = {}
for fn in ("src/Cache/CacheSessionHandler.cpp", "src/Cache/CacheGeneratedHandlers.cpp"):
    for line in open(fn, errors="ignore"):
        m = re.search(r"g_gameHandlers\[(\d+)\]\s*=\s*&(\w+)", line)
        if m:
            cmd = int(m.group(1))
            if cmd not in exact or "Generated" not in m.group(2):
                exact[cmd] = (m.group(2), fn)

missing = []
for cmd in sorted(table):
    if cmd not in exact:
        missing.append((cmd, table[cmd]))
print("table entries:", len(table), "handlers:", len(exact))
print("unassigned commands:", len(missing))
for cmd, name in missing:
    print("cmd %3d %s" % (cmd, name))
