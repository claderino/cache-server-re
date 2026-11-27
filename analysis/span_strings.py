import struct
d = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(d):
    (ln,) = struct.unpack_from("<H", d, off)
    out += d[off + 8:off + ln]
    off += ln
span = out[11522:13002]
# find length-prefixed UTF-16 strings
for i in range(len(span) - 4):
    (n,) = struct.unpack_from("<H", span, i)
    if 1 <= n <= 40 and i + 2 + n * 2 <= len(span):
        raw = span[i + 2:i + 2 + n * 2]
        try:
            s = raw.decode("utf-16le")
        except UnicodeDecodeError:
            continue
        if all(ch.isprintable() for ch in s):
            print("offset %d rel %d len %d: %r" % (11522 + i, i, n, s))
