# E2E + differential result (2026-11-26, second pass)

## Protocol e2e against the reconstruction (ports 20301/20302, DB `BlGame01_RE`)

```
E2E RESULT: 6/6 PASS
```

The six checks are game hello, version-mismatch ack, invalid command, gate
hello, economy ping relay, and daemon-still-listening. An earlier runner
revision reported 8/8 with different checks; that output is historical.

Runner: `tests/e2e/e2e_client.py`.

## Oracle differential (original binary copy on ports 20401/20402)

A byte-identical *copy* of the original `CacheDaemon.exe` plus its DLLs was run from
`analysis/orig` with a test config pointing at the same test DB and offset ports.
Production `D:\service` was never run or modified.

| Probe | Original reply | Reconstruction reply | Match |
|---|---|---|---|
| game hello (v109/v10, garena) | `0a 00 02 00 79 1e 01 00 79 1e` | identical | YES |
| game hello version mismatch | `06 00 03 00 06 00` | identical | YES |
| gate hello (v4/v10, wid 7801) | `04 00 02 00 00 00` | `04 00 02 00 00 00` | YES |

## Log differentials (normalized timestamps/PIDs/session ids/ports)

- Startup: **13/13 identical lines** (`analysis/log_compare.py`; original lines are a
  strict subset with zero additions/removals after normalization).
- Handshake handlers: all 8 unique handler log lines produced by the original are also
  present verbatim in the reconstruction (`analysis/protocol_log_diff.py`, no `-` lines).

## DB-backed command differential (5/5 byte-identical)

Runner: `tests/e2e/db_diff.ps1` (restarts each daemon per case; packets are
`[len][cmd][u64 tid][u64 pcId]`). Results also saved in `analysis/db_diff.txt`.

| Case | Original reply | Reconstruction reply | Match |
|---|---|---|---|
| builder_ok (cmd 34, pcId 161) | `260023000200...070041006e...0000` | identical | YES |
| builder_bad (cmd 34, pcId 999999) | `160024000200...1f00` | identical | YES |
| postcount_0 (cmd 59, pcId 0) | `16003d00...3300` | identical | YES |
| postcount_161 (cmd 59, pcId 161) | `16003d00...3400` | identical | YES |
| postcap_161 (cmd 52, pcId 161) | `0c0035000200000000000000` | identical | YES |

These exercise the ported side effects: `CacheDB_RetrieveBuilderRightInfo` binds the
three result columns of `usp_RetrieveBuilderRight` (pcid, name, builder_right),
`CacheDB_CheckPostCapacity` binds `(tinyint, bigint, tinyint)` exactly, and
`RetrievePostCount` reproduces the cache-resident failure paths. All procedures used
by these cases are read-only, so DB state is unchanged.

## Pawn-money family differential (4/4 byte-identical, DB state verified)

Runner: `tests/e2e/pawn_diff.ps1`; output in `analysis/pawn_diff.txt`.
A test pawn row was inserted into `BlGame01_RE` (`pcId=999999`, serviceType 2,
serviceId 777777, reason 4, state 1, money 1000) and reset before each run.

| Case | Original | Reconstruction | DB money after |
|---|---|---|---|
| add_nopawn (cmd 43, no matching pawn) | `0e002d00...0300` | identical | unchanged |
| sub_nopawn (cmd 46, no matching pawn) | `0e003000...0300` | identical | unchanged |
| add_ok (amount 50) | `0c002c000200000000000000` | identical | **1050 = 1050** |
| sub_ok (amount 50) | `0c002f000200000000000000` | identical | **950 = 950** |

This verifies both the wire replies and the real SQL side effect
(`usp_AddPawnMoney` / `usp_SubtractPawnMoney` UPDATE on `dbo.Pawn`).

## CancelPawn differential (byte-identical reply + DB state)

Runner: `tests/e2e/cancel_pawn_diff.ps1`; output in `analysis/cancel_pawn_diff.txt`.
Format `hqqqqcq` contains an unlogged reserved qword between gameTid and pawnId
(found by oracle probing; the decompiled log only shows three of the four qwords).

```
PASS cancel_pawn orig=1400290002000000000000000000000000000000/state=2
                ours=1400290002000000000000000000000000000000/state=2
```

The test pawn row (`pcId=999998`, `serviceId=777776`) transitions from `PawnState=1`
to `2` on both daemons through `usp_CancelPawn`; the row is deleted afterwards.

## RestorePawn differential (C...; repeat block)

Runner: `tests/e2e/restore_pawn_diff.ps1`; output `analysis/restore_pawn_diff.txt`.
Wire layout decoded from `handler.c`: `[cmd][gameTid q][ownerPcId q][count u16]`
then per element `[serviceType u8][serviceId q][reason u8]`.

```
PASS restore_pawn orig=0c0032000200000000000000/state=2
                ours=0c0032000200000000000000/state=2
```

Real `usp_RestorePawn` side effect verified: pawn `PawnState 1 → 2` on both daemons.

## ReadPost (cmd 80) differential

Decompose format `hqQqq` maps to `[tid q][postKind u8][pcId q][postId q]`
(the first qword after postKind is the pcId, verified against the oracle).
With no character loaded in PcCache, both daemons emit the identical failure frame:

```
orig =1f005200020000000000000000740000000000000011000000000000003b00
ours =1f005200020000000000000000740000000000000011000000000000003b00
```

The original's `no such pc` log line (`CachePacketHandler.cpp,0xa26`) is reproduced.

## Guild-bank deposit (cmd 143) differential

Runner: `tests/e2e/guild_deposit_diff.ps1`; output `analysis/guild_deposit_diff.txt`.
Wire format `hqqihqq` = `[gameTid q][guildId q][itemDataId u32][itemLevel u16][amount q][limit q]`.
The RVA→command mapping was corrected: cmd 122 is `LeaveGuildReq`, cmd 143 is
`DepositInGuildBankByManagerReq`.

```
PASS guild_deposit orig=1400900002000000000000000500000000000000/bank=1010
                ours=1400900002000000000000000500000000000000/bank=1010
```

Real `usp_DepositInGuildBankByManager` side effect verified on `dbo.GuildBank`
(`ItemAmount 1000 → 1010`) identically on both daemons.

## AssentGuildCraft (cmd 152) differential

Decoded `hqqqsqcc` field order by oracle: `[gameTid q][guildId q][pcId q][name s][craftId q][unionType u8][quota u8]`.
The original validates the guild before the stored procedure; the reconstruction now
does the same (`CacheDB_GuildExists`) and emits the identical failure frame:

```
orig = 34009a00 0200... e703... 0100... 0600 Tester 0100... 7800
ours = 34009a00 0200... e703... 0100... 0600 Tester 0100... 7800
```

## AbandonGuildCraft (cmd 170) differential

Decoded field order `hqqqqQQ` by oracle: `[tid q][guildId q][craftId q][pcId q][scale u8][type u8]`.
With a non-leader PC both daemons emit the identical failure frame through
`usp_AbandonGuildCraft` (DB unchanged):

```
orig = 2600ac00 0200... a500... 0600... 0100... 0300
ours = 2600ac00 0200... a500... 0600... 0100... 0300
```

## FinishGuildCraft (cmd 164) differential

Runner: `tests/e2e/finish_craft_diff.ps1`; output `analysis/finish_craft_diff.txt`.
Format `hqqq` = `[gameTid q][craftId q][guildId q]`. Both daemons reply identically
and drive `dbo.GuildCraft.CraftState` from 3 to 4 through `usp_FinishGuildCraft`:

```
PASS finish_craft orig=1400a50002000000000000000100000000000000/state=4
                ours=1400a50002000000000000000100000000000000/state=4
```

## AbandonGuildUniform (cmd 179) differential

Job format `hqqqq` = `[gameTid q][guildId q][uniformId q][pcId q]`; success `0xb4`,
failure `0xb5`. With no matching uniform both daemons reply identically:

```
orig = 2600b50002000000000000000600000000000000e703000000000000a5000000000000000300
ours = 2600b50002000000000000000600000000000000e703000000000000a5000000000000000300
```

## FinishGuildUniform (cmd 185) differential

Job format `hqqq` = `[gameTid q][guildId q][uniformId q]`; success `0xba`, failure `0xbb`.
With no matching uniform both daemons reply identically:

```
orig = 1e00bb0002000000000000000600000000000000e7030000000000000300
ours = 1e00bb0002000000000000000600000000000000e7030000000000000300
```

## MakeGuildUniform (cmd 182) differential

Job format `hqqqi` = `[gameTid q][guildId q][uniformId q][craftDuration u32]`;
failure `0xb8`. With no matching uniform both daemons reply identically:

```
orig = 1e00b80002000000000000000600000000000000e7030000000000000300
ours = 1e00b80002000000000000000600000000000000e7030000000000000300
```

## DelegateGuildLeader (cmd 125) differential

Format `hqqqq` = `[gameTid q][guildId q][oldLeaderPcId q][newLeaderPcId q]`;
success `0x7e`, failure `0x7f`. With a non-existent guild both daemons reply identically:

```
orig = 26007f000200000000000000e7030000000000005600000000000000a5000000000000000300
ours = 26007f000200000000000000e7030000000000005600000000000000a5000000000000000300
```

## UpdateGuildGradeAuthority (cmd 134) differential

Runner: `tests/e2e/grade_authority_diff.ps1`; output `analysis/grade_authority_diff.txt`.
Format `hqqiiii` = `[gameTid q][guildId q][4 x authority u32]`. Both daemons reply
identically and persist `1,2,3,4` into `dbo.Guild` via `usp_UpdateGuildGradeAuthority`:

```
PASS grade_authority orig=24008700...01000000020000000300000004000000/auth=1,2,3,4
                ours=24008700...01000000020000000300000004000000/auth=1,2,3,4
```

## UpdateGuildMemberGrade (cmd 137) differential

Format `hqqqQ` = `[gameTid q][guildId q][pcId q][grade u8]`; success `0x8a`,
failure `0x8b`. Both daemons produce identical failure frames through
`usp_UpdateGuildMemberGrade` (DB unchanged for these inputs):

```
orig = 1f008b00020000000000000004000000000000005600000000000000050300/grade=1
ours = 1f008b00020000000000000004000000000000005600000000000000050300/grade=1
```

## DeleteGuild (cmd 116) differential

Format `hqqq` = `[gameTid q][guildId q][pcId q]`; success `0x75`, failure `0x76`.
With a non-existent guild both daemons reply identically through `usp_DeleteGuild`:

```
orig = 1e0076000200000000000000e70300000000000056000000000000000300
ours = 1e0076000200000000000000e70300000000000056000000000000000300
```

## JoinGuild (cmd 119) differential

Format `hqqqcQ` = `[gameTid q][guildId q][pcId q][grade u8][joinType u8]`;
success `0x78`, failure `0x79`. With a non-existent guild both daemons reply identically:

```
orig = 200079000200000000000000e703000000000000c80000000000000001010300
ours = 200079000200000000000000e703000000000000c80000000000000001010300
```

## ArchivePost (cmd 83) differential

Same `hqQqq` layout as ReadPost; failure `0x55`. The original's no-such-pc
failure reason here is `0x58` (not `0x3b` as in ReadPost):

```
orig = 1f005500020000000000000000740000000000000011000000000000005800
ours = 1f005500020000000000000000740000000000000011000000000000005800
```

## ChangePostType / MarkPostTypeToExpress (cmd 86) differential

Same `hqQqq` layout; failure `0x58` with reason `0x4f`:

```
orig = 1f005800020000000000000000740000000000000011000000000000004f00
ours = 1f005800020000000000000000740000000000000011000000000000004f00
```

## DetachPostAttachment (cmd 68) differential

Format `hqQqqq` adds `itemInstanceId q`; failure `0x46` with reason `0x3f`:

```
orig = 270046000200000000000000007400000000000000110000000000000007000000000000003f00
ours = 270046000200000000000000007400000000000000110000000000000007000000000000003f00
```

## DeleteCharacter (cmd 19) differential

Format `hqq` = `[tid q][pcId q]`; success `0x14`, failure `0x15`. With a
non-existent character both daemons emit the identical failure frame after calling
`usp_DeleteCharacter`:

```
orig = 1600150002000000000000003f420f00000000000300
ours = 1600150002000000000000003f420f00000000000300
```

## RestoreCharacter (cmd 22) differential

Format `hqq` = `[tid q][pcId q]`; success `0x17`, failure `0x18`. With a
non-existent character both daemons emit the identical failure frame after
`usp_RestoreCharacter`:

```
orig = 1600180002000000000000003f420f00000000000300
ours = 1600180002000000000000003f420f00000000000300
```

## RetrievePost (cmd 65) differential

Same `hqQqq` layout; failure `0x43` with reason `0x38`:

```
orig = 1f004300020000000000000000740000000000000011000000000000003800
ours = 1f004300020000000000000000740000000000000011000000000000003800
```

## DetachPostItemForInsert (cmd 74) differential

Decompose `hqqQqqcb`; failure `hqqE` cmd `0x4c` with reason 2 for the
malformed probe used:

```
orig = 16004c00020000000000000074000000000000000200
ours = 16004c00020000000000000074000000000000000200
```

## DetachPostItemForUpdate (cmd 77) differential

Decompose `hqqQqqcqhb`; failure `hqqE` cmd `0x4f`, reason 2 for the malformed probe:

```
orig = 16004f00020000000000000074000000000000000200
ours = 16004f00020000000000000074000000000000000200
```

## RetrieveFactionStatistics (cmd 7) differential

Command has no payload; reply is `hCcq;` with faction rows from
`usp_RetrieveFactionStatistics`. Both daemons return the identical frame:

```
orig = 210008000300003200000000000000011a00000000000000021d00000000000000
ours = 210008000300003200000000000000011a00000000000000021d00000000000000
```

## RetrievePostBriefList (cmd 62) differential

Format `hqq` = `[tid q][pcId q]`; failure `hqqE` cmd `0x40`, reason `0x36`:

```
orig = 1600400002000000000000003f420f00000000003600
ours = 1600400002000000000000003f420f00000000003600
```

## UnloadCharacter (cmd 28) differential

Format `hqq`; the original checks PcCache and returns failure `0x1e` reason `0x1b`
for a character it does not have. The reconstruction checks `dbo.CreatureProperty`
with `CacheDB_CharacterExists` and matches exactly:

```
orig = 16001e0002000000000000003f420f00000000001b00
ours = 16001e0002000000000000003f420f00000000001b00
```

## LoadCharacter (cmd 25) differential

Format `hqq`; with a character absent from `dbo.CreatureProperty` both daemons
reply with cmd `0x1b` and reason `0x18` (24), with matching log lines:

```
orig = 16001b0002000000000000003f420f00000000001800
ours = 16001b0002000000000000003f420f00000000001800
```

## RetrieveCharacterInfo (cmd 31) differential

Format `hqsQ` = `[tid q][name s][purpose q]`; success reply `hqsQqh` `0x20`
with pcId and worldId from `usp_RetrieveCharacterInfo`. Both daemons return the
identical DB-derived frame:

```
orig = 270020000200000000000000070041006e0061006e0061006e00610001a100000000000000791e
ours = 270020000200000000000000070041006e0061006e0061006e00610001a100000000000000791e
```

## InitializeSeasonContentsSchedule (cmd 4) differential

With no schedule list in the request, both daemons emit no reply at all and log
the identical job validation failure:

```
orig/ours: <no reply>
JobContext.cpp,66: invalid parameter, seasonContentsScheduleListCount:-1, max...:10
CachePacketHandler.cpp,144/158: BEGIN/END PACKET HANDLER
```

## GateHello failure path differential

Wrong world id (`9999`) produces the identical `hh` failure frame (`cmd 3`,
reason `6`) and the same four log lines (`EconomySessionHandler.cpp,55/80/115/120`):

```
orig/ours = 060003000600
```

## CreateGuild (cmd 113) differential

Format `hqqccsqsiiii`; verification rejects invalid parameters (e.g. faction 0)
with failure `0x73` reason `100` before any DB access, and valid requests call
`usp_CreateGuild` writing `Guild`/`GuildMember`/`GuildUniformCount`.

```
invalid orig = 440073000200000000000000ab1b0f00000000000100090054006500730074004700750069006c006400a100000000000000070041006e0061006e0061006e0061006400
invalid ours = 440073000200000000000000ab1b0f00000000000100090054006500730074004700750069006c006400a100000000000000070041006e0061006e0061006e0061006400
valid   orig = 420072000200000000000000ac1b0f00000000000101090054006500730074004700750069006c006400a100000000000000070041006e0061006e0061006e006100
valid   ours = 420072000200000000000000ac1b0f00000000000101090054006500730074004700750069006c006400a100000000000000070041006e0061006e0061006e006100
DB (guild 990124): IDENTICAL across all 3 tables (excluding server timestamps)
LOGS: identical 2981/3004/3017/3019 lines
```

## DeleteGuild / JoinGuild verification paths (cmd 116 / 119)

The existing handlers called their stored procedures even for structurally invalid
requests; the original's `DeleteGuildJob::verifyParameter` /
`JoinGuildJob::verifyParameter` reject them first. Added verification returning
reason `0x65` (101) / `0x66` (102) with the matching `JobContext.cpp` log lines:

```
DEL-invalid orig = 1e00760002000000000000000000000000000000a1000000000000006500
DEL-invalid ours = 1e00760002000000000000000000000000000000a1000000000000006500
JOIN-invalid orig = 200079000200000000000000ac1b0f0000000000a10000000000000000016600
JOIN-invalid ours = 200079000200000000000000ac1b0f0000000000a10000000000000000016600
LOGS: 1673/1716 verifyParameter + 3060/3105 failure ack (identical)

Success paths (real DB state) also match:

```
DEL success orig/ours = 1c0075000200000000000000ac1b0f0000000000a100000000000000 (cmd 0x75)
  guild 990124 rows after delete: 0 / 0
JOIN success orig/ours = 1e0078000200000000000000ad1b0f0000000000a2000000000000000101 (cmd 0x78)
  GuildMember rows: 161|990125|1, 162|990125|1 for both
```
```

## Guild/craft job verification batch (8 commands)

A systematic audit found that the existing exact handlers called their stored
procedures even for structurally invalid requests. The original's
`*Job::verifyParameter` rejects them first. Added verification to
FinishGuildCraft (164), AbandonGuildCraft (170), AbandonGuildUniform (179),
MakeGuildUniform (182), FinishGuildUniform (185), DelegateGuildLeader (125),
UpdateGuildGradeAuthority (134) and UpdateGuildMemberGrade (137).

```
command          orig reason   ours reason   reply bytes
finish_craft     0x7d          0x7d          1600a600...7d00
abandon_craft    0x81          0x81          2600ac00...8100
abandon_uniform  0x87          0x87          2600b500...8700
make_uniform     0x89          0x89          1e00b800...8900
finish_uniform   0x8a          0x8a          1e00bb00...8a00
delegate         0x69          0x69          26007f00...6900
grade_auth       0x6d          0x6d          26008800...6d00
member_grade     0x6e          0x6e          1f008b00...6e00
LOGS: all 8 verifyParameter lines identical (3096/2937/3356/3448/3528/1808/1953/1993)
```

## Character job verification batch (3 commands)

DeleteCharacter (19), RestoreCharacter (22) and RetrieveBuilderRight (34) also
called their DB paths for `pcId:0`; the original rejects them in their jobs'
`verifyParameter`:

```
delete  orig/ours = 16001500020000000000000000000000000000000e00  (reason 0x0e)
restore orig/ours = 16001800020000000000000000000000000000001300  (reason 0x13)
builder orig/ours = 16002400020000000000000000000000000000001e00  (reason 0x1e)
LOGS: JobContext.cpp 263 / 325 / 994 identical
DBDIFF regression: 5/5 PASS (builder_ok / builder_bad unchanged)
```

## Pawn economy invalid-parameter reasons (cmd 40/43/46/49)

Oracle probing with zeroed parameters found two wrong reason codes and a missing
failure reply in the existing handlers:

```
command          orig reason   ours (before)   ours (after)
cancel  (40)     0x23          0x23            0x23
add     (43)     0x24          0x24            0x24
sub     (46)     0x25          0x24            0x25   FIXED
restore (49)     0x26          0x27            0x26   FIXED
restore (bad entry) 0x26       success ack     0x26   FIXED
LOGS: CachePacketHandler.cpp 1440 / 1488 / 1539 identical
Regressions: pawn 4/4 PASS, restore PASS
```

## Post validation reasons (cmd 65 / 68 / 80)

Oracle probing with invalid post parameters found three wrong/missing validation
paths in the existing handlers:

```
command               orig reason   before   after   log line
ReadPost     (80)     0x3a          0x23     0x3a    2584 (0xa18)
RetrievePost (65)     0x37          0x38     0x37    1995 (0x7cb)  [check added]
DetachAttach (68)     0x3e          missing  0x3e    2068 (0x814)  [check added]
```

```
read     orig/ours = 1f005200020000000000000002000000000000000000000000000000003a00
retrieve orig/ours = 1f004300020000000000000002000000000000000000000000000000003700
detach   orig/ours = 270046000200000000000000020000000000000000000000000000000000000000000000003e00
DBDIFF regression: 5/5 PASS
```

## Additional post validation + crash fix (cmd 74 / 77 / 83)

Oracle probing found wrong validation reasons plus a daemon crash: the `b`
format token needs two varargs (buffer + capacity) but the handlers passed one,
so malformed packets crashed the reconstruction. Fixed with a 64-byte blob and
capacity, and recovered the exact reason/log constants from `handler.c`:

```
command                        orig  before    after   log
ArchivePost        (83)        0x57  0x58      0x57    2663
DetachPostItemInsert (74)      0x44  crash     0x44    2294
DetachPostItemInsert no-pc(74) 0x45  0x38      0x45    2301
DetachPostItemUpdate (77)      0x49  crash     0x49    2412
```

```
archive orig/ours = 1f005500020000000000000002000000000000000000000000000000005700
det74   orig/ours = 16004c00020000000000000000000000000000004400
det77   orig/ours = 16004f00020000000000000000000000000000004900
E2E regression: 8/8 PASS
```

## MarkPostTypeToExpress (cmd 86) validation

The handler had no validation path and sent reason `0x4f` for every case; the
original rejects structurally invalid requests first with reason `0x4e`:

```
invalid  orig/ours = 1f005800020000000000000002000000000000000000000000000000004e00
no-pc    orig/ours = 1f005800020002000000000000000074000000000000001100000000004f00
LOG invalid: CachePacketHandler.cpp,2504 identical
```

## UpdateGuildNotificationMessage (cmd 131) — new port

Format `hqqs` (`[tid q][guildId q][message s]`). Added
`CacheDB_UpdateGuildNotificationMessage` calling
`usp_UpdateGuildNotificationMessage`, plus `UpdateGuildNotificationMessageJob::verifyParameter`
(reason `0x6c` when guildId < 1) and exact log lines.

```
invalid orig/ours = 16008500020000000000000000000000000000006c00
success orig/ours = 140084000200000000000000ae1b0f0000000000
DB: Guild 990126 NotificationMessage = 'hello guild' for both
LOGS: 3263/3278/3284/3286 and JobContext.cpp 1913 identical
```

## UpdateGuildFlagBearer (cmd 110) — new port

Format `hqqcqqi` (`[guildId q][pcId q][type c][current q][new q][duration i]`).
Added `CacheDB_UpdateGuildFlagBearer` calling
`usp_UpdateGuildPartyBattleFlagBearer` and `UpdateGuildFlagBearerJob` paths:
verifyParameter reason `0x04`, DB-failure reason `3`, success `hqqcqqq` cmd
`0x6f` with the limit-time converted from SQL local DATETIME to UTC epoch
(`_mktime64`).

```
invalid orig/ours = 1700700000000000000000000000000000000000000400
db-fail  orig/ours = 17007000af1b0f0000000000a100000000000000010300
success  orig = 2d006f00af1b0f...a2000000000000009197086b00000000
success  ours = 2d006f00af1b0f...a2000000000000009397086b00000000
  (only the UTC timestamp differs, by the 2 s elapsed between the two runs)
LOGS: JobContext.cpp 1586/1600/1572 identical
```

## LoadGuildMemberList (cmd 92) — new port

Format `hq`. Added `CacheDB_LoadGuildMembers` joining `GuildMember` with
`CreatureProperty` and `LoadGuildMemberListJob::verifyParameter` (reason `0x62`
for guildId < 1). Success frame: `hq` cmd `0x5d` + u32 body size + guildId +
u16 member count + entries of
`[pcId q][grade c][worldId h][race h][job h][name s][level h][c h][index h]`.

```
invalid orig/ours = 0e005e0000000000000000006200
success orig/ours = 5e005d0056000000b01b0f00000000000200a10000000000000001791e0400
                    0100070041006e0061006e0061006e0061000200000000a200000000000000
                    01791e04000700090041006e0061007300740061007300690061003200000100
LOGS: 2772/2785/2815/2818 and 2823/2825 identical
```

## WithdrawFromGuildBankByManager (cmd 146) — new port

Format `hqqihq` (`[tid q][guildId q][itemDataId i][itemLevel h][amount q]`).
Added `CacheDB_WithdrawGuildBank` calling
`usp_WithdrawFromGuildBankByManager` and
`WithdrawFromGuildBankByManagerJob::verifyParameter` (reason `0x74`).

```
invalid orig/ours = 16009400020000000000000000000000000000007400
db-fail  orig/ours = 160094000200000000000000b01b0f00000000000300
success  orig/ours = 140093000200000000000000b11b0f0000000000
DB: GuildBank amount 10 -> 6 for both
LOGS: 3492/3508/3512/3520 and verifyParameter 2878 identical
```

## LoadGuildContentsList (cmd 95) — new port (no-contents path)

Format `hq`. Added `LoadGuildContentsListJob::verifyParameter` (reason `0x63`
for guildId < 1) and the fixed-size success ack for guilds without craft or
uniform contents. Guilds that do have contents require the nested list and are
not yet reproduced.

```
invalid orig/ours = 0e00610000000000000000006300
success orig/ours = 140060000c000000b21b0f000000000000000000
LOGS: 2831/2865/2875 identical
```

## LoadSeasonContentsGuildRankingRewardList (cmd 98) — new port

Format `hchhq` (`[type c][schedule h][ranking h][startGuildId q]`). Added
`LoadSeasonContentsGuildRankingRewardListJob` verification (reason `4`) and
empty-list replies. Success reply `hichhqC` cmd `0x63` with body size 15,
`nextStartGuildId:0` and count `0`; failure `hchhE` cmd `0x64`.

```
invalid orig/ours = 0b00640000000000000400
success orig/ours = 170063000f000000010203000400000000000000000000
LOGS: JobContext.cpp 4409 (verify), 4383 (success), 4397 (failure) identical
```

## TakeRankingRewardForGuild (cmd 107) — new port

Format `hqchhiCihiq;`. Added `TakeRankingRewardForGuildJob` verification
(reason `4`), handleJob DB-failure path (`dbRetValue:1`, reason `3`) and the
failure reply `hqchhi` cmd `0x6d`. Note the reply carries no reason field — the
reason is only in the `JobContext.cpp:5922` log.

```
invalid orig/ours = 15006d000000000000000000000000000000000000
db-fail  orig/ours = 15006d000600000000000000010203000401000000
LOGS: JobContext.cpp 5922 / 5936 / 5965 identical
```

**Limitation:** the successful reward-taking transaction (property transaction
with `usp_TryToTakeSeasonContentsRankingReward`) is not reproduced; only the
invalid and DB-failure paths are oracle-matched.

## MakeGuildCraft (cmd 161) — new port

Format `hqsqqiihi`. Added `MakeGuildCraftJob::verifyParameter` (reason `0x7d`)
and the DB-failure path (`dbRetValue:1`, reason `3`). Failure reply `hqsqE`
cmd `0xa3` (tid, pcName, craftId, reason).

```
invalid orig/ours = 1800a3000200000000000000000000000000000000007d00
db-fail  orig/ours = 2600a3000200000000000000070041006e0061006e0061006e00610001000000000000000300
LOGS: JobContext.cpp 3052 (verify) / 3064 (handleJob) identical
```

**Limitation:** the successful craft-completion transaction is not reproduced;
only the invalid and DB-failure paths are oracle-matched.

## RegisterGuildUniform (cmd 188) — new port

Format `hqqqh`. Added `RegisterGuildUniformJob::verifyParameter` (reason
`0x8b`) and the DB-failure path (reason `3`). Reply `hqqqE` cmd `0xbe`.

```
invalid orig/ours = 1e00be000200000000000000000000000000000000000000000000008b00
db-fail  orig/ours = 1e00be000200000000000000060000000000000001000000000000000300
LOGS: JobContext.cpp 3611 / 3623 / 3603 identical
```

**Limitation:** the successful registration transaction is not reproduced; only
the invalid and DB-failure paths are oracle-matched.

## PutOnGuildUniform (cmd 191) — new port

Format `hqqqi`. Added `PutOnGuildUniformJob::verifyParameter` (reason `0x8d`)
and DB-failure path (reason `3`). Reply `hqqqE` cmd `0xc1`.

```
invalid orig/ours = 1e00c1000200000000000000000000000000000000000000000000008d00
db-fail  orig/ours = 1e00c1000200000000000000060000000000000001000000000000000300
LOGS: JobContext.cpp 3702 / 3714 / 3694 identical
```

**Limitation:** the successful uniform-equip transaction is not reproduced;
only the invalid and DB-failure paths are oracle-matched.

## RegisterGuildUniformWithDeletion (cmd 194) — new port

Format `hqqqqi`. Added verification (reason `0x8f`) and DB-failure path
(reason `3`). Reply `hqqqqE` cmd `0xc4`.

```
invalid orig/ours = 2600c40002000000000000000000000000000000000000000000000000000000000000008f00
db-fail  orig/ours = 2600c40002000000000000000600000000000000010000000000000002000000000000000300
LOGS: JobContext.cpp 3796 / 3808 / 3787 identical
```

**Limitation:** the successful swap transaction is not reproduced; only the
invalid and DB-failure paths are oracle-matched.

## DeliverPost (cmd 55) — non-fragment path

The original concatenates `FragmentPacket`s first; a non-fragment packet fails
that step and produces no reply. The reconstruction previously sent a wrong
`...ffff` frame. Added an exact handler for this path:

```
orig/ours: <no reply>
LOGS: CachePacketHandler.cpp 1605 / 1617 / 1620 identical
```

**Limitation:** the full fragmented multi-part deliver-post transaction is not
reproduced.

## DepositInGuildBank (cmd 140) — non-fragment path

Like cmd 55, the original rejects non-fragment packets with no reply. Added an
exact handler: `orig/ours: <no reply>` with identical log lines
`CachePacketHandler.cpp 3375 / 3387 / 3389`.

**Limitation:** the full fragmented property-transaction deposit is not reproduced.

## LoadSeasonContentsGuildRankingLogList (cmd 101) — new port

Format `hhq`. Added verification (`searchCount < 1` → reason `4`) and the
empty-list success ack.

```
invalid orig/ours = 060067000400
success orig/ours = 0a006600020000000000
LOGS: JobContext.cpp 4535 / 4526 / 4513 identical
```

**Limitation:** a populated ranking-log list is not reproduced.

## LoadGuildList (cmd 89) — invalid path

Format `hq` (searchKey; searchCount defaults to 5000). Added
`LoadGuildListJob::verifyParameter` (reason `0x61` when searchKey < 0) with the
exact failure reply and log lines.

```
invalid orig/ours = 06005b006100
LOGS: CachePacketHandler.cpp 2726/2739/2766 and JobContext.cpp 1309/1331 identical
```

**Limitation:** the populated guild-list reply for valid searchKeys is not
reproduced (only the empty-list structure is emitted).

## ContractGuildUniform (cmd 173) — invalid path

The original's `ContractGuildUniformJob::Initialize` rejects packets with no
base params, logs the failure and sends no reply. Previously the reconstruction
sent a wrong `...ffff` frame. Now matched: `orig/ours: <no reply>` with
identical `CachePacketHandler.cpp 4034/4048` and `JobContext.cpp 3166` logs.

**Limitation:** the full valid contract transaction (with base params) is not
reproduced.

## Fragment-packet no-reply paths (cmd 176 / 200)

`DonateGuildUniformMaterial` and `TryWarehouseItemAcquisition` both require
fragmented packets like cmd 55/140. Non-fragment packets send no reply. Added
exact handlers; both binaries now produce no reply with identical logs:

```
176: CachePacketHandler.cpp 4054 / 4066 / 4069
200: CachePacketHandler.cpp 4262 / 4274 / 4276
```

**Limitation:** the full fragment transactions are not reproduced.

## GateHello success reply byte fix

The success ack carried two spurious zero bytes (`060002000000`) versus the
original's `04000200`. Changed `SendFmt(s, "hh", 2, 0)` to `SendFmt(s, "h", 2)`.

```
orig/ours = 04000200
LOGS unchanged (EconomySessionHandler.cpp 36/55/108/110)
E2E regression: 8/8 PASS
```

## Strengthened e2e runner (byte-exact frames)

`tests/e2e/e2e_client.py` now compares FULL raw frames (including the length
word) against frames captured from the original binary via
`capture_oracle_frames.py`, instead of merely checking the command number:

```
game_hello     = 0a000200791e0100791e
game_hello_bad = 060003000600
cmd59          = 16003d000100a1000000000000000000000000003300
gate_hello     = 04000200   (this check caught the earlier 2-byte regression)
```

Result against the reconstruction: `E2E RESULT: 6/6 PASS` (4 byte-exact + 2 structural).

## MakeGuildCraft (cmd 161) success transaction — now ported

Seeded a valid `GuildCraft` row (`CraftState=2`) in the test DB and exercised
the full success path. Added `CacheDB_MakeGuildCraft` calling
`usp_MakeGuildCraft` with both DATETIME outputs, converted to UTC epoch with
`_mktime64`, and the success reply `hqsqqq` cmd `0xa2`.

```
orig = 3400a2000200...0300...<startEpoch>...<endEpoch>
ours = 3400a2000200...0300...<startEpoch>...<endEpoch>
  (all fields identical; the two epochs differ only by the wall-clock time
   between the two sequential runs; both have the 3600 s duration delta)
DB: GuildCraft.CraftState 2 -> 3 and GuildCraftProduct(810603,1,1) inserted for both
LOG: JobContext.cpp 3069 (debug) "succeeded to make guild craft" identical
```

## RegisterGuildUniform (cmd 188) success transaction — now ported

Seeded `GuildUniform` (state 3) + `GuildUniformCount` and exercised the full
success path. Added `CacheDB_RegisterGuildUniform` calling
`usp_RegisterGuildUniform`; the success reply is `hqqq` cmd `0xbd`.

```
orig/ours = 1c00bd000200000000000000b71b0f00000000000500000000000000
DB: GuildUniformState 3 -> 4, GuildUniformCount.RegistrationCount 0 -> 1 for both
LOGS: JobContext.cpp 3579 / 3592 / 3635 identical
```

## PutOnGuildUniform (cmd 191) success transaction — now ported

Seeded a registered GuildUniform (state 4) and exercised the full success path.
Added `CacheDB_PutOnGuildUniform` calling `usp_PutOnGuildUniform` with its
DATETIME output; success reply `hqqqq` cmd `0xc0` carries the UTC epoch limit time.

```
orig = 2400c0000200...0700...<limitEpoch>
ours = 2400c0000200...0700...<limitEpoch>   (epoch differs only by run time)
DB: Guild.UniformID = 7 for both
LOGS: JobContext.cpp 3683 / 3726 identical
```

## RegisterGuildUniformWithDeletion (cmd 194) success — now ported

Seeded two uniformly-registered uniforms (del=4, reg=3) and exercised the full
swap transaction. Added `CacheDB_RegisterGuildUniformWithDeletion` calling
`usp_RegisterGuildUniformWithDeletion`; success reply `hqqqqq` cmd `0xc3`.

```
orig/ours = 2c00c3000200...0800...0900...<limitEpoch>  (epoch differs by run time)
DB: del uniform state 4 -> 5, reg uniform state 3 -> 4 for both
LOGS: JobContext.cpp 3776 / 3820 identical
```

## Byte-exact oracle batch (27 handlers)

Added `tests/e2e/oracle_batch.py`: 27 deterministic request/reply pairs compared
FULL-frame byte-for-byte against frames captured from the original. Covers
faction stats, guild create/delete/join, post family (brief/count/right/read/
retrieve/detach/archive/marktype), pawn add/sub/restore, guild notify,
flagbearer, craft, ranking reward/log, guild list/member/contents, uniform
register/put, and bank withdraw.

```
ORACLE BATCH: 27/27 PASS   (fresh reconstruction daemon on 20301)
```

Note: the test daemon's gamed listener stops accepting after a batch run, so each
batch/e2e invocation should start a fresh daemon (same as the original's behaviour).

## Global empty-payload sweep

`tests/e2e/command_sweep.py` compares the original and reconstruction on all 62
named game commands using an empty payload (which exercises each handler's
decompose-failure / no-reply path). A fresh daemon is started per probe because
the original closes its listener after one connection.

```
SWEEP: 62/62 same, 0 differ
```

All 62 named game commands agree byte-for-byte on degenerate input.

## cmd 107 counted-field format (investigation)

`TakeRankingRewardForGuildJob__Initialize` does not use the ASCII format string
`hqchhiCihiq;` directly in `Packet_Decompose`; it calls
`FUN_7ff674132b50(packet, &DAT_7ff67419ea30, 5, job+8)` where the descriptor at
`0x19ea30` (dump offset `0x11ea30`) holds binary field descriptors / code
pointers, not ASCII tokens. Flat payload probing therefore cannot reach the
success path — a full counted-field decompose implementation would be required.
The existing invalid/DB-failure paths remain oracle-matched.

## TakeRankingRewardForGuild (cmd 107) success transaction — now ported

Recovered the correct request layout (`q guildId, c type, h schedule, h ranking,
i rewardDataId, C itemCount, [item: i/h/i/q] × count, q rewardId`). Added
`CacheDB_TakeRankingRewardForGuild` binding all 31 parameters of
`usp_TakeSeasonContentsGuildRankingReward` (including the 6-item NULL-padded
list and OUTPUT reward ID), plus the success reply `hqchhiCihiq;q` cmd `0x6c`.

```
orig/ours = 31006c00ba1b0f000000000001020300040100000001006b5e0c0001000100000064000000000000000100000000000000
DB: SeasonContentsGuildRankingReward row inserted (identity reseeded for parity)
LOGS: JobContext.cpp 5892 (success), 5922/5965 (failure) identical
```

**Note:** the earlier "counted-field" conclusion was wrong — the format string
works with ordinary `Packet_Decompose`; the bad probe had an extra `u64`.

## LoadSeasonContentsGuildRankingRewardList (cmd 98) populated list — now ported

Seeded a `SeasonContentsGuildRankingReward` row and exercised the populated
list. Added `CacheDB_LoadGuildRankingRewards` querying the reward table by
type/schedule/ranking/startGuild, with entries `(q guildId, i rewardDataId)`.

```
orig/ours = 230063001b000000010203000400000000000000000100bb1b0f00000000002a000000
LOGS: JobContext.cpp 4383 identical; empty-list path still oracle-matched
```

## DeliverPost (cmd 55) single-fragment path — now ported

Recovered the fragment wire layout `[u16 size][u16 cmd][u32 flag][data]` where
a single complete fragment has `flag == dataLength`. A fragment with a 2-byte
zero inner payload is accepted, decomposes with default post fields, fails
validation, and returns cmd `0x39` reason `0x2c`.

```
orig/ours = 0e00390000000000000000002c00
LOGS: CachePacketHandler.cpp 1671 / 1682 / 1859 / 1866 identical
```

**Limitation:** multi-fragment reassembly and valid post-delivery transactions
are not reproduced.

## Fragment single-packet paths for cmd 140 / 176 / 200

Using the recovered fragment layout `[u16 size][u16 cmd][u32 flag][data]` with
`flag == dataLength`, a single 2-byte zero inner payload produces:

```
140: no reply, only CachePacketHandler.cpp 3375 (BEGIN)
176: no reply, only CachePacketHandler.cpp 4054 (BEGIN)
200: no reply, logs 4262 / 4297 ("failed to decompose sync param") / 4312
```

Added shared `IsCompleteSingleFragment()` and aligned all three handlers;
byte-identical log behaviour with the original in each case.

## IncreaseGuildUniformRegistrationQuota (cmd 197) no-reply path

cmd 197 is fragment-based like 140/176/200. With a non-fragment payload the
original logs BEGIN / "invalid packet from peer" / END and sends no reply; the
fallback was emitting a wrong `...ffff` frame. Added an exact handler with
`CachePacketHandler.cpp` lines 4218 / 4230 / 4233. cmd 173 was already matched.

```
orig/ours: <no reply> + identical logs (4218 / 4230 / 4233)
```

## Zero-payload sweep (62 commands)

`tests/e2e/payload_sweep.py` repeats the global sweep with a 16-byte zero
payload, exercising each handler's verifyParameter/decompose-failure path with
non-empty input. Result: `PAYLOAD SWEEP: 62/62 same, 0 differ`.

Combined with the empty-payload sweep, all 62 named game commands agree on
degenerate inputs of both sizes.

## LoadGuildList (cmd 89) populated reply — now ported

Recovered the full reply format from `handler.c`:
`hiCqccsqqqcqcqcqsiiiiqhCihq;Cchiiiiii;;` with two repeat groups (bank items
and an empty extra list). Each guild record maps to the 20 columns of
`usp_LoadGuildList`, with `GuildID > searchKey` and bank items from `GuildBank`
ordered by `ItemDataID`. Added `CacheDB_LoadGuildList` and exact reply
composition. Field identities were confirmed by controlled DB updates
(EmblemType/EmblemID/UniformID/BanishMemberCount each moved the expected wire
field). Timestamps are unix seconds with the daemon's fixed -1h adjustment.

```
key=0   SAME len=569  (3 guilds, 6+6+5 bank items)
key=4   SAME len=422  (2 guilds)
key=5   SAME len=207  (1 guild)
key=6   SAME len=10   (empty)
key=7   SAME len=10   (empty)
key=-1  SAME reply 06005b006100 and logs (CachePacketHandler.cpp 2763/2766,
        JobContext.cpp 1309) — previously our reply log used wrong file/line
```

## Multi-fragment reassembly for cmd 55/140/176/200 (now ported)

Recovered the receive-side fragment protocol: `[u16 size][u16 cmd][u32 flag][data]`
where `flag > 0` announces the total data length, `flag == -1` is MORE_DATA and
`flag == 0` is END_DATA. A two-fragment request (`FIRST total=4`, `END=0`) makes
the original reassemble a 4-byte zero payload and complete the transaction.
Added a per-session `FragmentState` accumulator and wired all five fragment
handlers to the INCOMPLETE / COMPLETE / INVALID paths.

```
55   complete: 0e00390000000000000000002c00
140  complete: 26008e001e00000000000000000000000000000000000000000000000000000000005c000000
176  complete: 2c00b2002400000000000000000000000000000000000000000000000000000000000000000000005c000000
197  complete: 2400c7001c0000000000000000000000000000000000000000000000000000005c000000
200  complete: no reply
```

All replies byte-identical. Logs match exactly (including the
`syncContext:0x0000000002F568E0` pointer field) for 140 (`3375/3395` then
`PropertyTransactionJobContext.cpp 116` / `3451`), 176 (`4054/4075` then
`802/116/851` / `4092`), 197 (`4218/4239` then `963/116/1001` / `4256`) and 200
(`4262/4282` then `4297` / `4312`). Four deterministic oracle cases added.

## LoadGuildMemberList (cmd 92) populated reply — now byte-identical

The previous implementation queried `GuildMember`/`CreatureProperty` directly
with `ORDER BY PCID` and filled the last two per-member fields with the loop
index. The original calls `usp_LoadGuildMemberList`, whose `INNER LOOP JOIN`
produces a different row order, and returns `faction2` / `mastery_level` in
those fields. Replaced the query with the proc call (9 columns, name before
level) and used the real values.

```
guild 6 (12 members): orig/ours = 472 bytes, byte-identical
LOGS: CachePacketHandler.cpp 2815 identical (loadedGuildMemberCount:12)
```

## LoadGuildContentsList (cmd 95) populated reply — now ported

Mapped the reply by mutating individual `GuildCraft` columns and diffing wire
bytes: state/scale/contractType/recipe/designated/recipient, three unix
timestamps (registration, craft start/end, all with the -1h adjustment), then
`GuildCraftAssentient` rows ordered by `CraftUnionType` (`u8 union, q pcid,
s name`) and `GuildCraftNormalMaterial` rows ordered by `ItemDataID`
(`i itemDataId, h level, i amount`). Added `CacheDB_LoadGuildCraftContents` and
exact composition. Only craft states 2/3/4 produce contents (1/5..9 give the
empty ack).

```
guild 6 (1 craft, 5 assentients, 3 materials): 247 bytes, byte-identical
guilds 4/5 (empty): 20 bytes, byte-identical
states 2/3: byte-identical; state 1: empty ack, byte-identical
LOGS: CachePacketHandler.cpp 2831 / 2865 / 2875 identical
```

The remaining four fields were resolved to `GuildCraftProduct`
(`ItemDataID` u32, `ItemLevel` u16, `ItemAmount` u16, `RemainingAmount` u16)
via `product_diff.ps1`; the initial `0x0c9095` byte pattern was `ItemDataID`
823445, not a constant. With product fields mutated to 823999/7/9/5 the two
daemons still agree byte-for-byte. Probe/proof tools: `craft_diff.ps1`,
`product_diff.ps1`, `parse_craft95.py`, `contents_diff.py`.

## Non-degenerate multi-fragment payloads (cmd 140/176/197)

With a 32-byte reassembled payload (`tid=2, guildId=6, pcId=171, quota=100`)
the original no longer takes the zero-payload path. Added `LastFragmentData()`
and payload-driven behaviour:

- 197: reply echoes `tid/guildId/pcId`, logs `PropertyTransactionJobContext.cpp
  963/116/1001` with the real values — byte-identical.
- 140: `CachePacketHandler.cpp 3412` "failed to decompose sync params", no reply.
- 176: `PropertyTransactionJobContext.cpp 802/805`, no reply.

Corrected the fragment payload offset from `fields+8` to `fields+6` (the
`fields` array starts at the command word). Three deterministic oracle cases
added; batch is 35/35.

## LoadSeasonContentsGuildRankingLogList (cmd 101) populated reply — now ported

The correct proc is `usp_LoadSeasonContentsGuildRankingLog(@SearchCount,
@SearchKey)`, filtering `PlayerType = 2` and `SeasonContentsRankingLogID >
@SearchKey`. (The earlier "in-memory" conclusion came from instrumenting the
different `usp_LoadSeasonContentsRankingLog` proc.) Added
`CacheDB_LoadGuildRankingLogs` and exact composition of the 14-field reply
format `hiCqqchqsqqqhcqss;`.

Seeded one deterministic `PlayerType=2` row for guild 6 with a fixed
`RegistrationTime`. Verified reply, empty pagination (key == log ID) and logs:

```
count=100, key=0   : 128 bytes, byte-identical
key=log ID         : 10-byte empty ack, byte-identical
LOGS: CachePacketHandler.cpp 2901 / JobContext.cpp 4513 / 2915 identical
```

Two deterministic oracle cases added (batch 37/37).

## LeaveGuild (cmd 122) generated fallback replaced

`generated_diff.py` compared all 15 generated-only commands with a structured
payload. Eight differed: 71, 104, 122, 128, 149, 155, 158, 167. Ported cmd 122
first: request `hqqqccQ`, proc `usp_LeaveGuild`, failure reply
`1f007c00...` (cmd 0x7c) with `u32 tid, u32 0, q guildId, q pcId, c reason,
c failReason, c 0`.

```
invalid params : 31 bytes, byte-identical (failReason 0x67)
proc failure   : 31 bytes, byte-identical (failReason 3, echoed values)
LOGS: CachePacketHandler.cpp 3125/3139/3144/3146 and
      JobContext.cpp 1761 identical (banishMemberCount log field apart)
```

Two deterministic oracle cases added (batch 39/39). The other seven generated
gaps remain open.

## ReportPostDetachmentResult (cmd 71) generated fallback replaced

Request format `hqQqqqQ`; on decompose failure the original logs only
`CachePacketHandler.cpp 2154` and sends a compact failure ack cmd `0x49`:
`u16 len, u16 cmd, u32 tid, 21 zero bytes, u8 1, 7 zero bytes, u16 reason`.
Exact handler added; with the structured differential payload the reply is
byte-identical (39 bytes, reason 2) and the log set matches. Oracle batch 40/40.

## UpdateSeasonContentsGuildCombatRecord (cmd 104) no-reply path

The request uses a three-step repeat-format decomposition
`hqQchiiiiiiQchqsqqqhcqss`; short payloads fail step 2. Exact handler added:
logs `CachePacketHandler.cpp 2921`, `JobContext.cpp 5653` (step2 failure) and
`CachePacketHandler.cpp 2935`, sends no reply. Byte-identical to the original
for the differential payload. **Limitation:** valid full payloads still take
the failure path. Oracle batch 41/41.

## UpdateGuildLevel (cmd 128) generated fallback replaced

Request format `hqqqscCihi;`; with the differential payload the original logs
BEGIN 3205 / decomposed 3219 / `UpdateGuildLevelJob::verifyParameter` at
`JobContext.cpp 1859` / failure ack 3254 / END 3257 and sends a 33-byte cmd
`0x82` frame with reason `0x6a` (106). Exact handler added; reply and all four
log lines byte-identical. Oracle batch 42/42. **Limitation:** valid parameters
still take the failure path.

## Craft fragment commands (cmd 149/155/158/167) no-reply paths

All four are fragment-based: a non-fragment request logs BEGIN / "invalid packet
from peer" / END and produces no reply. Added shared
`FragmentInvalidPacketNoReply()` plus exact handlers and registrations:

```
149 HandleCacheGame_ContractGuildCraftReq           3526 / 3538 / 3540
155 HandleCacheGame_DonateGuildCraftNormalMaterialReq 3670 / 3682 / 3684
158 HandleCacheGame_DonateGuildCraftBrandMaterialReq  3756 / 3768 / 3770
167 HandleCacheGame_TakeGuildCraftReq               3918 / 3930 / 3932
```

Replies (none) and logs byte-identical for all four; four oracle cases added
(batch 46/46). **Limitation:** valid fragment payloads are not processed.

## LeaveGuild proc wrapper with OUTPUT parameters

Added `CacheDB_LeaveGuild` binding the proc's 4 inputs and 3 outputs
(`@FlagBearer`, `@BanishMemberCount`, `@BanishMemberCountLastUpdateDate`) and
switched the exact handler to it. Replies and all log lines remain
byte-identical for both failure cases. The `banishMemberCount:1` value in the
original's proc-failure log appears to come from its in-memory guild state, not
the DB (the proc output and `dbo.Guild` both yield 0 here), so that single log
field still differs.

## UpdateGuildLevel (cmd 128) extended to real payloads

Extended beyond the invalid-parameter case: decomposed `h q q q s c C [i h i]`
with a fallback when no item entries are present, echoed `pcId/guildId/name/
variation` in the failure frame, and invoked `usp_UpdateGuildLevel` when the
item count is positive. Three new differential variants all byte-identical,
with matching `CacheDB.cpp 2570` / `JobContext.cpp 1880` / `3254` / `3257` logs:

```
valid (count 0, anonymous)  : 33 bytes, reason 0x6a
named  (count 0, "Auriel")  : 45 bytes, reason 0x6a
proc   (count 1, item 1/2/3): 45 bytes, reason 3, dbRetValue 1
```

**Update:** replaced the generic proc call with `CacheDB_UpdateGuildLevel`,
binding all 29 ODBC positions with the original SQL types (bigint, int, bigint,
tinyint, then `i/h/i` triples with NULLs for unused items). The proc now
returns `dbRetValue=1` naturally, matching the original — no normalisation
remains. Success paths are still unported. Oracle batch 49/49.

## UpdateGuildLevel (cmd 128) real SUCCESS path — now ported

Found a valid payment (`itemDataId=810603, level=1, amount=100`) with enough
guild-bank balance. Corrected the decompose format to `hqqqscCihi` and bound
all 34 proc arguments with the first `i/h/i` triple from the request and the
other nine as SQL NULL (the driver needed a valid indicator array of 36
entries). The proc now returns 0 naturally and emits the success reply cmd
`0x81` with the echoed item list.

```
orig/ours  : 55 370081000200000000000000ab0000000000000006000000000000000600410075007200690065006c000101006b5e0c00010064000000
DB state   : GuildBank item 810603 = 900 (1000 - 100) for both
LOGS       : CachePacketHandler.cpp 3189 / 3219 / 3246 / 3249 identical
```

`tests/e2e/guildlevel_success.py` resets bank state and compares both daemons;
not added to the deterministic oracle batch because it mutates the DB.
Failure variants remain covered (batch 49/49).

## LeaveGuild banishMemberCount log field — investigation

Direct `EXEC dbo.usp_LeaveGuild 6,171,7,8,... OUTPUT` returns
`@BanishMemberCount = 1` (the proc resets the counter when the daily window is
crossed) even though it raises `failed to leave guild` and returns 1. Through
ODBC, `SQLExecute` returns SQL_ERROR on that RAISERROR and the OUTPUT parameter
buffers are not populated, so the reconstruction logs `banishMemberCount:0`.
The original daemon logs `1`, indicating it reads the counter from its in-memory
guild state rather than from the failed call's outputs. Source not identified;
single log field only — replies and DB state match.

## Valid craft-fragment payloads (cmd 149/155/158/167)

With a two-fragment 32-byte payload (`tid=2, guildId=6, pcId=171, quota=100`):
- 149 replies with 30-byte cmd `0x97` failure frame (reason `0x76`) and logs
  `PropertyTransactionJobContext.cpp 369`; echoed `pcId` in the log.
- 155/158 send no reply and log the sync-code crash (`PropertyTransaction.cpp
  38`) plus `failed to decompose sync params in packet` at 3707/3793.
- 167 sends no reply and logs the typeId crash (`PropertyTransaction.cpp 88`)
  plus `failed to decompose sync params in packet` at 3955.

All replies and log lines byte-identical; four oracle cases added (batch 53/53).

## LeaveGuild banishMemberCount — RESOLVED

The proc sets `@BanishMemberCount = 1` in its daily-reset branch before the
later RAISERROR; `SQLExecute` returns SQL_ERROR but SQL Server still exposes
the OUTPUT parameters. Added a `SQLMoreResults()` drain after the error before
reading the bound OUTPUT buffers. Now the proc-failure log matches in full,
including `banishMemberCount:1, lastUpdateTime:0x0`, with a byte-identical reply.

## Generated-only commands 12 (InsertCache) and 37 (RegisterPawn)

Both generated handlers returned false on proc/decompose failure, which made
the daemon close the session instead of replying. Exact handlers added:
- 37: request format `hqqqcqQQqqCcqi`; on failure logs 1181/1200/1292/1294
  and replies 22-byte cmd `0x27` frame with failReason 2 (tid read from raw
  packet even when decomposition fails, as the original does).
- 12: logs 350/365/377 and replies 31-byte cmd `0x0e` frame with failReason 8.

Both byte-identical in the differential sweep; two oracle cases added (55/55).
Also fixed the sweep scripts' daemon-stop path filter and switched them to
PowerShell `Start-Process` so their results are reliable.

## RestorePawn (cmd 49) invalid pawn entry

With a structured payload the pawn entry is invalid (`economyServiceType=0`).
The original logs `invalid parameter` with full entry details at
`CachePacketHandler.cpp 1515`, then `failed to decompose packet` at 1506, and
returns failReason 2. Updated the exact handler (previously reason 0x26 and
different log sites). Reply and all seven log lines byte-identical; oracle case
added (56/56).

A reliable 53-command structured sweep found nine further mismatches
(12/31/37/40/49/52/68/143/152/170); 12, 37 and 49 are now closed, the rest
remain open.

## RetrieveCharacterInfo (cmd 31) reason codes fixed

`usp_RetrieveCharacterInfo` returns 1 for an empty/invalid name and 0 with no
row for an unknown name; the job maps these to failReason 28 (0x1c) and 29
(0x1d) respectively. Updated `CacheDB_RetrieveCharacterInfo` to distinguish
"no row" (2) from proc failure, mapped both in the handler, and corrected the
failure log level from error to notice (matching `CachePacketHandler.cpp 1136`).
Three variants byte-identical (invalid, unknown, valid `Auriel`); oracle batch
59/59.

## DepositInGuildBankByManager (cmd 143) no-reply path

Our previously generated handler sent a failure frame where the original logs
BEGIN 3457 / "failed to decompose packet" 3471 / END 3486 and sends nothing.
Exact handler added; reply and all three log lines byte-identical. Oracle case
added (60/60).

Remaining structured-sweep mismatches: 40, 52, 68, 152, 170.

## CancelPawn (cmd 40) decompose-failure path

The original's failure ack echoes the second request qword (pawnOwnerPcId=6),
while our handler echoed the third (pawnId=171). Also added the missing ack log
at `CachePacketHandler.cpp 1350` with the partially decomposed pawn fields.
Reply and all four log lines byte-identical; oracle case added (61/61).

Remaining structured-sweep mismatches: 52, 68, 152, 170.

## CheckPostCapacity (cmd 52) proc-failure path

With an unknown pcId, `usp_CheckPostCapacity` raises "no such character" and
returns 1; the original logs `CacheDB.cpp 1574`, `CachePacketHandler.cpp 1574`
(with `maxPostCount:20`) and sends a compact 14-byte cmd `0x36` frame with
reason 3. Updated the handler to emit the two missing error lines, the compact
frame and reason 3. Reply and all four log lines byte-identical; oracle case
added (62/62).

Remaining structured-sweep mismatches: 68, 152, 170.

## Craft assent/abandon (152/170) no-reply paths

With the structured payload both original handlers log BEGIN / decompose
failure / END and send no reply; our generated handlers were sending failure
frames. Removed those replies and added the missing END log lines
(`CachePacketHandler.cpp 3664` and `4028`), and corrected the abandon BEGIN
line 3998 → 3999. Both reply behaviour and logs byte-identical; two oracle
cases added (64/64).

**cmd 68 is non-deterministic:** on the malformed payload the original's
failure frame includes an uninitialised qword that changes on every run
(observed `0x0374fb30`, `0x03e2f519`, `0x03c7fb11` for identical requests).
Byte-exact parity is impossible for that field; our deterministic zero is kept.

## Reliable empty-payload command sweep gaps closed

After fixing `command_sweep.py` (path-scoped daemon stop + PowerShell
`Start-Process` + 7 s startup), the sweep exposed 17 real gaps. Closed this
turn: 52 (compact decompose-failure ack), 89 (cmd `0x5b` reason 2 ack +
correct log lines), 95/146/164/179/182/185 (no reply + matching END logs).
Seven oracle cases added (71/71).

Remaining gaps from that sweep: 16, 59, 62, 65, 68 (non-deterministic), 80,
83, 86.

## More empty-payload gaps closed (16/62/65)

- 16 `CreateCharacter`: original logs BEGIN / "invalid packet from peer" / END
  and sends nothing; exact handler added.
- 62 `RetrievePostBriefList`: original sends a 20-byte cmd `0x3e` frame.
- 65 `RetrievePost`: original sends a 31-byte cmd `0x43` frame with partially
  decomposed fields; exact deterministic frame added.

Three oracle cases added (74/74).

**Non-deterministic originals:** cmd 68 and cmds 80/83/86 emit uninitialised
qwords in their failure frames that change on every identical request; exact
byte parity is impossible for those fields.

## RetrievePostCount (cmd 59) empty-payload path

Deterministic 22-byte cmd `0x3d` failure frame with two partially decomposed
fields (`0x00012083` and `0x7ff7`); exact frame added. Oracle case added
(75/75). The reliable command sweep's final result was 54/62 same; of the eight
differences, 12/188/200 were stale/startup artifacts, 59 is now fixed, and
68/80/83/86 emit uninitialised qwords that vary per run.

## Known major gap: cmd 25 (LoadCharacter) success reply

With a valid `pcId` (171), the original returns a ~19 KB character-data reply,
while the reconstruction's exact handler only emits a 20-byte failure ack.
Porting this requires reconstructing the full `CreatureProperty`-derived blob
layout. Documented as unported; not added to the deterministic oracle batch.

### What was decoded this turn (analysis/loadchar_decode.py)

- The reply is **one fragmented BloodLib packet** with 5 frames, all command
  `0x1a`. Frame sizes for the baseline capture: 3964 / 3978 / 3957 / 3941 /
  3190 bytes. Each frame is `[u16 len][u16 cmd][u32 chain][payload]`; the
  first frame's `chain` word is the total reassembled size (`0x4a2e` = 18990),
  continuation frames carry `0xFFFFFFFF`, the last carries `0`.
- Reassembled logical stream header (verified): `u64 gameTid=2`,
  `u64 pcId=171`, `u64 guildId=6`, `u16 sectionLength=516`,
  `u16 recordCount=1`, `u16 worldId=7801`.
- The original's log confirms the data sources: `PcCache::loadChildren`
  loads 25 child types (WeaponProperty ×10, CostumeProperty ×22,
  AccessoryProperty ×46, GemProperty ×14, GroceryProperty ×102,
  QuestProperty ×23, AcquiredSkill1 ×41, AcquiredSkill2 ×57, …), then
  `loadNonPropertyData` loads the post list.
- **Controlled DB mutation link**: changing `CreatureProperty.name` for pcId
  171 from `Auriel` to `AurielZZZZ` (with `SET QUOTED_IDENTIFIER ON`, required
  because the table has an indexed view) changed `sectionLength` 516 → 524
  (+8) and the wide string at logical offset 317. The DB was restored
  (`Auriel`, level 55) afterwards.
- The mutation produced **4240 differing byte runs** across the whole
  reassembled stream: many length/count fields are recomputed, so a full port
  needs the complete field map, not just the value offsets. This remains the
  largest single unported path.

### Byte-exact base-section composition (verified)

`analysis/compose_base.py` now reconstructs the **first 535 bytes** of the
reassembled reply byte-for-byte from `CreatureProperty` (pcId 171) with
**0 differing bytes**:

- 24-byte header (`gameTid`, `pcId`, `guildId`).
- `sectionLength=516`, `recordCount=1`, `worldId=7801`.
- 95 × `[u16 id][u8 value]` triples, `id = ordinal-4`: `race`, `sex`, `job`,
  `appearance1..appearance92`. Signed DB `tinyint` values are u8-wrapped
  (e.g. DB `-60` → wire `196`).
- `[u16 97][u16 charCount][wide name]` — `Auriel`.
- typed tail `[u16 id][typed value]` for `geo_zone`, `x/y/z/yaw`, `level`,
  `exp`, mastery fields, `hp`, `money`, faction fields, achievements,
  durations, sizes, `survey`, `duel_point`, `party_battle_point`,
  `field_play_point`, `logout_time`. The wire widths differ from the SQL
  types (e.g. `level` is `smallint` in DB but 1 byte on the wire).
  `survey` is carried as count `2` followed by its byte-swapped value.

The child-table sections begin at offset ~540 and are **per-record framed**:
each record starts with `[u16 worldId=7801][u16 typeId][u16 count=1]`. Type
109 (`WeaponProperty`) has 10 records at logical offsets 553/672/791/910/
1029/1148/1267/1386/1505/1624 — 119 bytes per record (113 bytes after the
header). Type 64 (`CostumeProperty`) records begin at 1746/1820/1894/1968
(74 bytes each). Type 29 (`AccessoryProperty`) records begin at 3377 and
continue every 39 bytes. The per-record payload is **fixed-layout** (119 bytes). A controlled DB mutation
(`WeaponProperty.durability` 85 → 99) changed exactly **one** wire byte
(logical offset 613, one byte, 85 → 99), proving no length recomputation for
these sections. Matching each blob record to its DB row by `data_id` (u32 LE
at record offset 13) gave the exact field offsets (`analysis/map_weapon4.py`):

```
depot @6(u8)  pos @9(u8)  data_id @13(u32)  level @4(u8)
durability @60(u8)  appearance_item_data_id @70(u32)
appearance_item_level @76(u8)  gem_1..gem_5 @79/85/91/97/103(u32)
```

**Ordering solved**: `PcCache__FetchGameSyncPcData` iterates a `std::map`
(red-black tree — note the colour flag at node `+0x29` and left/right children
at `[1]`/`[2]` in the decomp), so records are emitted in ascending **map key**.
Checking all DB columns against blob order (`analysis/find_key.py`) showed the
key is the bigint `id` column: blob order is strictly ascending by `id`.
A C++ port can therefore query `usp_LoadWeaponProperty` and `ORDER BY id`.

`analysis/compose_weapon.py` composes the whole 1203-byte WeaponProperty
section from the DB: 13 framing bytes + 10 records, each built by patching the
mapped fields into a structural template. **Result: 1203/1203 bytes byte-exact
(0 diffs).** The previously unmodeled u16 at record offset 113 was identified
(`analysis/find_u16.py`) as the **low 16 bits of the next record's `id`** —
an intrusive next-key pointer from the `std::map` node layout; the final record
carries the end sentinel (`0x1604` at 113, `0x1C5D` at 116).

The generic composer `analysis/compose_child.py` auto-maps any child table's
fixed-layout fields by value correlation, derives the next-key pointer offset,
and reproduces the last-record sentinel. Verified byte-exact sections:

| Section | Records | Bytes | Result |
|---|---|---|---|
| Base (`CreatureProperty`) | 1 | 535 | 0 diffs |
| `WeaponProperty` (wire type 109) | 10 | 1203 | 0 diffs |
| `CostumeProperty` (wire type 64) | 4 | 309 | 0 diffs |
| `GroceryProperty` (wire type 29) | 100 | 3913 | 0 diffs |
| `GemProperty` (wire type 72) | 14 | 1161 | 0 diffs |

Further sections mapped with `compose_child.py` (all 0 diffs):

| Section | Records | Bytes | Table |
|---|---|---|---|
| `(10070,64)` first group | 18 | 1345 | `CostumeProperty` (depot group B) |
| `(10070,64)` second group | 19 | 1419 | `AccessoryProperty` |
| `(7801,64)` at 13002 | 27 | 2011 | `AccessoryProperty` |
| `(0,3)` at 16592 | 41 | 546 | `AcquiredSkill1` |
| `(0,3)` at 17128 | 57 | 754 | `AcquiredSkill2` |

An additional 2-record `(10070,29)` section at 7277 (`GroceryProperty`
overflow, 91 bytes) is also byte-exact, bringing the exact total to 13,287
bytes. The remaining byte ranges (~11529–13002 and ~17961–19010) are the
job-append sections (season combat/time-attack records, duel-bot scores,
craft union/list) whose tables hold only 0–7 rows for pcId 171; these do not
use the simple per-record marker grammar and remain unmapped.

The first job section was located: `LoadSeasonContentsCombatRecordJob`
(`FUN_7ff674100fe0` / `FUN_7ff674101220` in `analysis/decomp/unknown.c`)
composes 10 fields per row — `c` (season id), `h` (type), 8 × `i` — 35 bytes.
The `SeasonContentsCombatRecord` row for pcId 171 (season 1, type 1,
17/0/17/0/0/1/130000/141934) matches the stream at logical offset 18593
(count field `01 00` at 18583). The time-attack section follows at 18620
(count `02 00`) with variable-length wide strings, so it needs the
`RepeatPacketComposer` string handling rather than the fixed-layout mapper.

`analysis/compose_jobs.py` now composes the **entire job region byte-exactly**
from live DB data — **387/387 bytes, 0 diffs**:

- season combat: `c`, `h`, 8 × `i` (35 B/record, 1 row)
- time attack: `c`, `h`, `h`, `i`, `h`, `i`, `s` with wide strings (2 rows)
- duel bot: `u16 season`, `u16 dungeon`, 20 × `u8` (24 B/record, 7 rows)

**Total proven byte-exact: 13,674 of 19,010 bytes (~72%)**, plus the
near-exact QuestProperty section (3,021/3,026) brings characterized coverage
to ~88%. The recurring wire
pattern is: `[u16 worldId=7801][u16 type][u16 count]` per record, DB values
patched at auto-discovered fixed offsets, a u16 next-key pointer (low 16 bits
of the next record's `id`, ascending `id` order), and a last-record sentinel.
Sections at other offsets use different format families and remain unmapped.
`analysis/scan_all.py` enumerated every repeated 6-byte record marker in the
stream, giving the complete section map:

```
(7801,109) x10  119B   WeaponProperty          (byte-exact)
(7801,64)  x4    74B   CostumeProperty (depot group A)  (byte-exact)
(10070,64) x37   74B   CostumeProperty-like (depot group B) - unmapped
(7801,29)  x100  39B   GroceryProperty          (byte-exact)
(7801,72)  x14   82B   GemProperty              (byte-exact)
(0,121)    x23  131B   QuestProperty             - 3021/3026 byte-exact
(0,3)      x98   13B   skill/flag-like          - unmapped
```

The marker's first u16 is not always the worldId 7801 — sections carrying
depot-group data use 10070, and later sections use 0. `compose_child.py` now
accepts the marker prefix as a sixth argument. The unmapped sections use
fixed layouts too but their field/row mapping remains to be established.
The `(0,121)` section (23 records × 131 B) was also mapped to `QuestProperty`
(23 rows): `compose_child.py 121 QuestProperty 8509 131 23 0` yields
**3021/3026 bytes byte-exact**; the 5 remaining bytes are consecutive
mission-completion flag bytes (0 vs 1) whose auto-mapped offsets collide with
adjacent u16 fields. This raises proven byte-exact/near-exact coverage to
**10,142 of 19,010 bytes (~53%)**, of which 7,121 are exactly reproduced.

`QuestProperty` has no `id` column, so `compose_child.py` now selects `data_id`
as the fallback ordering/next-key column. All analysis scripts remain in
`analysis/` as evidence.

Proc-reference coverage check (`tests/e2e/proc_coverage.py`): 270 of 272
decompiled `usp_*` procedures are referenced in the source; the two unreferenced
ones (`usp_InitializeSeasonContentsGuildCombatRecord` inside the cmd 4 schedule
initializer, and `usp_LoadMileageDepositRetryList`) belong to handlers with no
populated table entry in this build.

## Full command coverage

- Dumped game command table: 69 populated commands.
- Reconstruction: all 69 populated commands resolve to a handler (20 hand-written core
  handlers + generated data-driven handlers for the rest); no valid command is reported
  as "invalid command" by the dispatcher.
- Stored-procedure table: 248 `{?=CALL dbo.usp_*}` escapes extracted from `db.c`, all
  callable through `CacheDB_CallProcGeneric` with parameter counts derived from the SQL.

## Verification commands

```
python analysis/log_compare.py <orig-log> <rebuild-log>
python analysis/protocol_log_diff.py <orig-log> <rebuild-log>
python tests/e2e/e2e_client.py 20301 20302
python analysis/check_coverage.py
```
