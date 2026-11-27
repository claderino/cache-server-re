"""Decoder for the original CacheDaemon's cmd 25 (LoadCharacter) reply.

The original sends the ~19 KB character blob as a *fragmented* packet: five
TCP frames with command 0x1a.  BloodLib's FragmentPacketSplitter writes a
4-byte word at the start of every fragment's data area:

  fragment 0 : total byte count of the reassembled stream (u32 LE)
  fragment 1..n-1 : 0xFFFFFFFF (continuation marker)
  fragment n : 0x00000000 (last-fragment marker)

Each fragment is therefore [u16 len][u16 cmd][u32 chain][payload], and the
logical stream is the concatenation of the payloads.

Logical stream header (verified against the original on 20401):

  u64 gameTid       (request echo)
  u64 pcId          (request echo)
  u64 guildId       (from usp_RetrieveGuildMember)
  u16 sectionLength (bytes following this field in the base section; grows
                     by the byte delta when a variable field such as the
                     character name is lengthened)
  u16 recordCount
  u16 worldId       (7801)
  ... tagged fields, then a wide-string name at a variable offset.

Controlled DB mutation confirmed the link: changing CreatureProperty.name
for pcId 171 from 'Auriel' (6 chars) to 'AurielZZZZ' (10 chars) increased
sectionLength 516 -> 524 (+8) and the embedded wide string at logical
offset 319 changed accordingly.

Usage:
  python analysis/loadchar_decode.py <capture.bin>
  python analysis/loadchar_decode.py <a.bin> <b.bin>   # diff logical streams
"""

import struct
import sys


def defragment(blob):
    """Return (logical_stream, [(frame_len, cmd, chain), ...])."""
    out = bytearray()
    meta = []
    off = 0
    while off + 2 <= len(blob):
        (length,) = struct.unpack_from("<H", blob, off)
        if length < 8 or off + length > len(blob):
            raise ValueError("bad frame length %d at offset %d" % (length, off))
        (cmd,) = struct.unpack_from("<H", blob, off + 2)
        (chain,) = struct.unpack_from("<I", blob, off + 4)
        out += blob[off + 8:off + length]
        meta.append((length, cmd, chain))
        off += length
    return bytes(out), meta


def header(stream):
    if len(stream) < 28:
        raise ValueError("stream too short for header")
    game_tid, pc_id, guild_id = struct.unpack_from("<QQQ", stream, 0)
    section_len, record_count, world_id = struct.unpack_from("<HHH", stream, 24)
    return {
        "gameTid": game_tid,
        "pcId": pc_id,
        "guildId": guild_id,
        "sectionLength": section_len,
        "recordCount": record_count,
        "worldId": world_id,
    }


def wide_strings(stream, minimum=2):
    """Yield (offset, text) for ASCII-ish UTF-16LE runs."""
    i = 0
    n = len(stream)
    while i + 4 <= n:
        (length,) = struct.unpack_from("<H", stream, i)
        if 2 <= length <= 64 and i + 2 + length * 2 <= n:
            raw = stream[i + 2:i + 2 + length * 2]
            try:
                text = raw.decode("utf-16le")
            except UnicodeDecodeError:
                i += 1
                continue
            if all(ch.isprintable() for ch in text):
                yield i, text
        i += 1


def diff_runs(a, b):
    runs = []
    i = 0
    while i < min(len(a), len(b)):
        if a[i] == b[i]:
            i += 1
            continue
        start = i
        while i < min(len(a), len(b)) and a[i] != b[i]:
            i += 1
        runs.append((start, i - 1))
    return runs


def main():
    if len(sys.argv) not in (2, 3):
        print(__doc__)
        return 1
    a, meta = defragment(open(sys.argv[1], "rb").read())
    print("frames:", meta)
    print("logical bytes:", len(a))
    raw = open(sys.argv[1], "rb").read()
    (total_field,) = struct.unpack_from("<I", raw, 4)
    print("total field:", hex(total_field))
    print("header:", header(a))
    names = list(wide_strings(a))
    safe_names = [(o, t.encode("ascii", "backslashreplace").decode("ascii"))
                  for o, t in names[:12]]
    print("wide strings (first 12):", safe_names)
    if len(sys.argv) == 3:
        b, _ = defragment(open(sys.argv[2], "rb").read())
        runs = diff_runs(a, b)
        print("logical bytes (b):", len(b))
        print("diff runs:", len(runs), "first 12:", runs[:12])
        for lo, hi in runs[:6]:
            print("  %d..%d  a=%s  b=%s" %
                  (lo, hi, a[lo:hi + 1][:24].hex(), b[lo:hi + 1][:24].hex()))
    return 0


if __name__ == "__main__":
    sys.exit(main())
