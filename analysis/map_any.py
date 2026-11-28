#!/usr/bin/env python3
"""Generic single-value mutation diff for cmd25 (validates mutation harness)."""
import socket, struct, subprocess, sys, time
exec(open('analysis/map_quest_flags2.py').read().split("col, data_id, newval =")[0])

table, col, where, newval = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4]
old = sql("SET NOCOUNT ON; SELECT %s FROM dbo.%s WHERE %s" % (col, table, where))
print('baseline capture...', flush=True)
base = capture()
sql("SET NOCOUNT ON; UPDATE dbo.%s SET %s=%s WHERE %s" % (table, col, newval, where))
try:
    mut = capture()
    runs = diffs(base, mut)
    print('lengths', len(base), len(mut), 'diff runs', len(runs), flush=True)
    for lo, hi in runs[:40]:
        print('  %d..%d base=%s mut=%s' % (lo, hi, base[lo:hi+1][:16].hex(), mut[lo:hi+1][:16].hex()), flush=True)
finally:
    sql("SET NOCOUNT ON; UPDATE dbo.%s SET %s=%s WHERE %s" % (table, col, old, where))
    print('restored to', old, flush=True)
