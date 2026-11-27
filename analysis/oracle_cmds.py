import re
cmds = set()
for line in open("tests/e2e/oracle_batch.py"):
    m = re.match(r"\s*'\w+':\s*\((\d+),", line)
    if m:
        cmds.add(int(m.group(1)))
cands = [7,10,11,12,15,16,19,22,28,31,43,52,68,74,80,83,86,110,113,116,119,
         125,131,134,137,143,161,170,173,188,191,194,203]
print("oracle cmds", sorted(cmds))
print("candidates", [c for c in cands if c not in cmds])
