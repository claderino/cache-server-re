import re
exact = {}
generated = {}
for line in open("src/Cache/CacheSessionHandler.cpp", errors="ignore"):
    m = re.search(r"g_gameHandlers\[(\d+)\]\s*=\s*&(\w+)", line)
    if m:
        exact[int(m.group(1))] = m.group(2)
for line in open("src/Cache/CacheGeneratedHandlers.cpp", errors="ignore"):
    m = re.search(r"g_gameHandlers\[(\d+)\]\s*=\s*&(\w+)", line)
    if m:
        generated[int(m.group(1))] = m.group(2)
remain = []
for cmd in sorted(generated):
    if cmd not in exact:
        remain.append((cmd, generated[cmd]))
print("exact handlers:", len(exact), "generated-only:", len(remain))
print("generated-only commands:", [c for c, _ in remain])
