#!/usr/bin/env python3
"""Build a curated functions.tsv from Ghidra decompilation + __FUNCTION__ literals.

Reads mem/CacheDaemon.strings.txt (RVA -> string) and decomp/unknown.c, finds
functions that reference name-like string literals, and writes:
  functions_named.tsv   full table (rva, module, name) with recovered names
  names_recovered.json  rva -> recovered name (for manual editing)
"""
import glob
import json
import os
import re
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
STRINGS = os.path.join(HERE, "mem", "CacheDaemon.strings.txt")
DECOMP = os.path.join(HERE, "decomp")
TSV = os.path.join(HERE, "functions.tsv")
OUT_TSV = os.path.join(HERE, "functions_named.tsv")
OUT_JSON = os.path.join(HERE, "names_recovered.json")
BASE_TSV = os.path.join(HERE, "functions_discovered.tsv")  # pristine Ghidra names

NAME_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_:~<>.,()\- ]{3,140}$")
LIT_RE = re.compile(r'L"((?:[^"\\]|\\.)*)"')


def module_of(name):
    if "::" in name:
        cls = name.split("::")[0]
        if cls.endswith("Db") or cls.endswith("DB"):
            return "db"
        if cls in ("CacheDaemon", "Daemon", "CacheMain"):
            return "daemon"
        if cls in ("PcCache", "CacheSync", "Cache"):
            return "cache"
        if "Network" in cls or "Channel" in cls or "Session" in cls:
            return "net"
        return "framework"
    if name.startswith(("Handle", "QHandle", "Send", "Reply")):
        return "handler"
    if name.endswith(("Job",)):
        return "job"
    if "Db" in name or "DB" in name:
        return "db"
    return "app"


def main():
    names = {}
    for line in open(STRINGS, encoding="utf-8", errors="replace"):
        m = re.match(r"([0-9A-F]{8}) W (.*)", line.rstrip("\n"))
        if not m:
            continue
        s = m.group(2)
        if NAME_RE.fullmatch(s) and ("::" in s or s.startswith((
                "Handle", "QHandle", "CacheDaemon", "CacheSync", "PcCache", "Create", "Load"))):
            names[s] = int(m.group(1), 16)

    rows = {}
    for line in open(BASE_TSV, encoding="utf-8", errors="replace"):
        if line.startswith("#"):
            continue
        p = line.rstrip("\n").split("\t")
        if len(p) >= 2:
            rows[int(p[0], 16)] = (p[1], p[2] if len(p) > 2 else "-")
    # add extra function starts that Ghidra discovered only after ApplyNames
    # created them (e.g. the config visitor callback)
    for line in open(TSV, encoding="utf-8", errors="replace"):
        if line.startswith("#"):
            continue
        p = line.rstrip("\n").split("\t")
        if len(p) >= 2 and int(p[0], 16) not in rows:
            rows[int(p[0], 16)] = (p[1], p[2] if len(p) > 2 else "-")

    # map decomp line -> function
    starts = []
    cur = None
    body = []
    for path in sorted(glob.glob(os.path.join(DECOMP, "*.c"))):
        cur = None
        for line in open(path, encoding="utf-8", errors="replace"):
            m = re.match(r"// ===== sub_([0-9A-F]+)\s+(.*?)\s+size=", line)
            if m:
                cur = int(m.group(1), 16)
                starts.append((cur, []))
            elif cur is not None:
                starts[-1][1].append(line)

    hits = defaultdict(list)
    for rva, lines in starts:
        text = "".join(lines)
        for lit in LIT_RE.findall(text):
            if lit in names:
                hits[rva].append(lit)

    manual = {
        0x18AF0: "main",
        0xBCCC0: "Daemon_Main",
        0xBD710: "Daemon_Start",
        0xBCA60: "Daemon_Usage",
        0xC2080: "Config_LoadXml",
        0xCADA0: "Service_Install",
        0xCB240: "Service_BuildCommandLine",
        0xC03F0: "Network_OpenPort",
        0xC0670: "Network_ReopenPort",
        0xC2450: "Config_VisitDefinitions",
        0xD7D70: "__tmainCRTStartup",
        0x18FD0: "CacheDaemon_initLog",
    }

    recovered = {}
    for rva, lits in hits.items():
        # Prefer the most specific name: exact class::method, then longest.
        best = sorted(set(lits), key=lambda s: (s.count("::"), len(s)), reverse=True)[0]
        # Avoid renaming when the literal is only a format placeholder argument
        # shared by many functions (e.g. generic class name).
        if sum(1 for r, ls in hits.items() if best in ls) > 12:
            continue
        recovered[rva] = best
    recovered.update(manual)

    with open(OUT_JSON, "w", encoding="utf-8") as fh:
        json.dump({"%05X" % k: v for k, v in sorted(recovered.items())}, fh, indent=1)
    with open(OUT_TSV, "w", encoding="utf-8") as fh:
        fh.write("# rva\tmodule\tname   (curated from __FUNCTION__ literals; copy to functions.tsv)\n")
        for rva, (mod, old) in sorted(rows.items()):
            if rva in recovered:
                nm = recovered[rva]
                mod = module_of(nm)
                nm = re.sub(r"[^A-Za-z0-9_]", "_", nm)
            else:
                nm = old if old != "-" else "sub_%05X" % rva
            fh.write("%05X\t%s\t%s\n" % (rva, mod, nm))
    print("recovered %d names from %d name literals / %d functions" % (len(recovered), len(names), len(rows)))


if __name__ == "__main__":
    main()
