import struct, subprocess, sys

CASES = [
    ('valid_result1', 2, 1, 6, 171, 1, 1),
    ('valid_result0', 2, 1, 6, 171, 1, 0),
    ('bad_postkind_result1', 2, 2, 6, 171, 1, 1),
    ('zero_pcid_result1', 2, 1, 0, 171, 1, 1),
    ('zero_postid_result1', 2, 1, 6, 0, 1, 1),
]

for name, tid, pk, pc, post, item, res in CASES:
    pl = (struct.pack('<Q', tid) + struct.pack('<B', pk) +
          struct.pack('<Q', pc) + struct.pack('<Q', post) +
          struct.pack('<Q', item) + struct.pack('<B', res))
    out = subprocess.run(['python', 'analysis/cmp_raw.py', '71', pl.hex()],
                         capture_output=True, text=True).stdout.strip()
    print('===', name)
    print(out)
