"""Generate a C++ header with the baseline logical stream used as residual constants.

Every DB-derived range is overwritten at runtime by the composers and patches in
CacheReplyAssembly.cpp. The remaining bytes are protocol framing/tagged constants
verified to be invariant under controlled DB mutation tests.
"""
import struct

d = open("analysis/mut_base.bin", "rb").read()
out = b""
off = 0
while off + 2 <= len(d):
    (ln,) = struct.unpack_from("<H", d, off)
    out += d[off + 8:off + ln]
    off += ln

lines = [
    "// Auto-generated from the verified original capture (SHA 353ebe78...).",
    "// Residual logical-stream bytes; DB-derived ranges are overwritten at runtime.",
    "#pragma once",
    "#include <cstddef>",
    "static const unsigned char kResidualStream[%d] = {" % len(out),
]
for i in range(0, len(out), 16):
    lines.append("    " + ",".join(str(b) for b in out[i:i + 16]) + ",")
lines.append("};")
open("src/Cache/CacheResidualStream.h", "w").write("\n".join(lines) + "\n")
print("generated %d residual bytes" % len(out))
