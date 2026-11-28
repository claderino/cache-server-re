import json, re
names = json.load(open('analysis/handler_manifest.json', encoding='utf-8'))
# use names_recovered for all RVAs
rec = json.load(open('analysis/names_recovered.json', encoding='utf-8'))
rva_to_name = {}
for rva, name in rec.items():
    try:
        rva_to_name[int(rva, 16)] = name
    except ValueError:
        pass
wanted = json.load(open('analysis/handler_job_proc2.json', encoding='utf-8'))
cmds = {}
for line in open('analysis/command_tables.txt', encoding='utf-16', errors='ignore'):
    m = re.match(r"cmd\s+(\d+): rva_0x([0-9a-f]+)\s+(\S+)", line.strip())
    if m:
        cmds[int(m.group(2), 16)] = int(m.group(1))
for name in wanted:
    rvas = [r for r, n in rva_to_name.items() if n == name]
    print(name, '->', [cmds.get(r, '?') for r in rvas], [hex(r) for r in rvas])
