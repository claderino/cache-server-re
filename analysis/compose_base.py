"""Compose cmd 25's base section from CreatureProperty and verify byte-exactness.

Reassembled logical stream layout (verified against original on 20401):

  u64 gameTid, u64 pcId, u64 guildId
  u16 sectionLength, u16 recordCount, u16 worldId
  [u16 id][u8 value] x 95        ids 2..96 -> race,sex,job,appearance1..92
  [u16 97][u16 count][wide name]
  [u16 id][typed value] ...      typed tail (id/width table below)

All 95 byte triples match CreatureProperty after u8-wrapping signed tinyint.
"""
import struct
import subprocess

SQL = ["sqlcmd", "-S", "localhost\\SQLEXPRESS", "-E", "-d", "BlGame01_RE",
       "-I", "-h", "-1", "-W", "-Q"]

# (protocol id, byte width, CreatureProperty column)
TAIL = [
    (98, 4, "geo_zone"), (99, 2, "x"), (100, 2, "y"), (101, 2, "z"),
    (102, 2, "yaw"), (103, 1, "level"), (104, 4, "exp"), (105, 4, "exp_boost"),
    (106, 1, "mastery_level"), (107, 8, "mastery_exp"),
    (108, 8, "mastery_penalty_exp"), (109, 8, "hp"), (110, 8, "money"),
    (111, 8, "money_diff"), (112, 1, "faction"), (113, 1, "faction2"),
    (116, 4, "faction_reputation"), (117, 2, "achievement_id"),
    (118, 2, "achievement_step"), (119, 2, "ability_achievement_id"),
    (120, 2, "ability_achievement_step"), (142, 4, "enter_world_duration"),
    (143, 4, "combat_duration"), (144, 1, "inventory_size"),
    (145, 1, "depository_size"), (146, 1, "wardrobe_size"),
    (147, 1, "builder_right"), (148, 1, "production_1"),
    (149, 1, "production_2"), (150, 1, "gathering_1"), (151, 1, "gathering_2"),
    (152, 2, "production_1_exp"), (153, 2, "production_2_exp"),
    (154, 2, "gathering_1_exp"), (155, 2, "gathering_2_exp"),
    (156, 4, "survey"),                      # wire = byte-swapped survey | count<<16
    (163, 4, "duel_point"), (164, 4, "party_battle_point"),
    (165, 4, "field_play_point"), (179, 8, "logout_time"),
]


def q(sql):
    return subprocess.run(SQL + [sql], capture_output=True, text=True).stdout


def defrag(path):
    blob = open(path, "rb").read()
    out = b""
    off = 0
    while off + 2 <= len(blob):
        (length,) = struct.unpack_from("<H", blob, off)
        out += blob[off + 8:off + length]
        off += length
    return out


cols = q("SELECT COLUMN_NAME FROM INFORMATION_SCHEMA.COLUMNS "
         "WHERE TABLE_NAME='CreatureProperty' ORDER BY ORDINAL_POSITION").strip().splitlines()
row = q("SET QUOTED_IDENTIFIER ON; SELECT * FROM dbo.CreatureProperty "
        "WHERE pcid=171").strip().split()
values = dict(zip(cols, row))


def num(name):
    raw = values[name]
    return int(raw, 0) if raw.lower().startswith("0x") else int(raw)


def compose():
    o = bytearray()
    o += struct.pack("<QQQ", 2, 171, 6)          # gameTid, pcId, guildId
    o += struct.pack("<HHH", 516, 1, 7801)       # sectionLength, recordCount, worldId
    for ordinal in range(6, 101):                # race .. appearance92
        o += struct.pack("<HB", ordinal - 4, num(cols[ordinal - 1]) & 0xFF)
    name = values["name"]
    o += struct.pack("<HH", 97, len(name)) + name.encode("utf-16le")
    for idv, width, col in TAIL:
        if col == "survey":
            # DB stores 0xAA2A; wire carries count 2 then the byte-swapped value
            survey = num("survey")
            swapped = ((survey & 0xFF) << 8) | ((survey >> 8) & 0xFF)
            v = (swapped << 16) | 2
        else:
            v = num(col)
        o += struct.pack("<H", idv) + (v & ((1 << (8 * width)) - 1)).to_bytes(width, "little")
    return bytes(o)


want = defrag("analysis/lc_base.bin")
got = compose()
n = min(len(got), len(want))
diffs = [i for i in range(n) if got[i] != want[i]]
print("composed %d bytes; compared %d; diffs=%d" % (len(got), n, len(diffs)))
print("first diffs:", diffs[:20])
if diffs:
    i = diffs[0]
    print("got :", got[i - 4:i + 20].hex(" "))
    print("want:", want[i - 4:i + 20].hex(" "))
