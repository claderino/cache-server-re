# Verification

| Test | Command / evidence | Result |
|---|---|---|
| Version table | `CacheDaemon.exe --version` vs `analysis/orig/version_stdout.txt` | byte-identical (Compare-Object: no output) |
| Build | `build.bat` (MSVC 14.44, /MT /O2 /std:c++17) | `BUILD OK`, `build\CacheDaemon.exe` 727,040 B |
| Startup logs | `run\log\*.log` vs production log excerpts in `runtime_report.md` | same file/line/level/tag/function/message |
| DB connectivity | ODBC Driver 17 to restored `BlGame01_RE` | `usp_LoadWorldCluster` -> 7801, `usp_LoadWorldList` -> 1 world |
| Network | `Get-NetTCPConnection -OwningProcess <pid>` | LISTEN on 20301 (game) and 20302 (economy) |
| Protocol e2e | `tests/e2e/e2e_client.py 20301 20302` | 6/6 PASS |
| Oracle hello/gate replies | copy of original on 20401/20402 vs reconstruction | byte-identical |
| Startup log diff | `analysis/log_compare.py` | 13/13 identical lines |
| Handler log diff | `analysis/protocol_log_diff.py` | all original lines present verbatim |
| DB-backed command diff | `tests/e2e/db_diff.ps1` (34/52/59) | 5/5 replies byte-identical |
| Pawn-money family diff | `tests/e2e/pawn_diff.ps1` (43/46) | 4/4 replies + DB state identical |
| CancelPawn diff | `tests/e2e/cancel_pawn_diff.ps1` (40) | reply + DB state identical |
| RestorePawn diff | `tests/e2e/restore_pawn_diff.ps1` (49) | reply + DB state identical |
| ReadPost diff | direct oracle probe (80) | byte-identical failure frame |
| Guild-bank deposit diff | `tests/e2e/guild_deposit_diff.ps1` (143) | reply + `GuildBank.ItemAmount` identical |
| AssentGuildCraft diff | direct oracle probe (152) | byte-identical failure frame |
| AbandonGuildCraft diff | direct oracle probe (170) | byte-identical failure frame |
| FinishGuildCraft diff | `tests/e2e/finish_craft_diff.ps1` (164) | reply + `GuildCraft.CraftState` identical |
| AbandonGuildUniform diff | direct oracle probe (179) | byte-identical failure frame |
| FinishGuildUniform diff | direct oracle probe (185) | byte-identical failure frame |
| MakeGuildUniform diff | direct oracle probe (182) | byte-identical failure frame |
| DelegateGuildLeader diff | direct oracle probe (125) | byte-identical failure frame |
| GradeAuthority diff | `tests/e2e/grade_authority_diff.ps1` (134) | reply + `Guild` authority columns identical |
| MemberGrade diff | `tests/e2e/member_grade_diff.ps1` (137) | byte-identical failure frame |
| DeleteGuild diff | direct oracle probe (116) | byte-identical failure frame |
| JoinGuild diff | direct oracle probe (119) | byte-identical failure frame |
| ArchivePost diff | direct oracle probe (83) | byte-identical failure frame |
| ChangePostType diff | direct oracle probe (86) | byte-identical failure frame |
| DetachPostAttachment diff | direct oracle probe (68) | byte-identical failure frame |
| DeleteCharacter diff | direct oracle probe (19) | byte-identical failure frame |
| RestoreCharacter diff | direct oracle probe (22) | byte-identical failure frame |
| RetrievePost diff | direct oracle probe (65) | byte-identical failure frame |
| DetachPostItemForInsert diff | direct oracle probe (74) | byte-identical failure frame |
| DetachPostItemForUpdate diff | direct oracle probe (77) | byte-identical failure frame |
| FactionStatistics diff | direct oracle probe (7) | byte-identical DB-derived reply |
| RetrievePostBriefList diff | direct oracle probe (62) | byte-identical failure frame |
| UnloadCharacter diff | direct oracle probe (28) | byte-identical failure frame |
| LoadCharacter diff | direct oracle probe (25) | byte-identical failure frame |
| RetrieveCharacterInfo diff | direct oracle probe (31) | byte-identical DB-derived reply |
| InitializeSeasonSchedule diff | direct oracle probe (4) | same no-reply + identical logs |
| GateHello failure diff | direct oracle probe (gate cmd 1) | byte-identical frame + logs |
| CreateGuild diff | direct oracle probe (113) | byte-identical reply + logs + DB state |
| Delete/JoinGuild verify | direct oracle probe (116/119) | byte-identical reason 101/102 + logs |
| Guild/craft verify batch | direct oracle probe (8 commands) | byte-identical reasons + verifyParameter logs |
| Character verify batch | direct oracle probe (19/22/34) | byte-identical reasons + logs, DBDIFF 5/5 |
| Pawn invalid reasons | direct oracle probe (40/43/46/49) | byte-identical reasons + failure ack |
| Post validation reasons | direct oracle probe (65/68/80) | byte-identical reasons + logs, DBDIFF 5/5 |
| Post item detach + crash | direct oracle probe (74/77/83) | byte-identical reasons + logs, no crash |
| MarkPostType validation | direct oracle probe (86) | byte-identical reasons + logs |
| UpdateGuildNotificationMessage port | direct oracle probe (131) | byte-identical reply + logs + DB state |
| UpdateGuildFlagBearer port | direct oracle probe (110) | byte-identical fixed paths, UTC timestamp |
| LoadGuildMemberList port | direct oracle probe (92) | byte-identical DB-derived list + logs |
| WithdrawGuildBankByManager port | direct oracle probe (146) | byte-identical reply + logs + DB state |
| LoadGuildContentsList port | direct oracle probe (95) | byte-identical invalid + no-contents ack |
| SeasonGuildRankingRewardList port | direct oracle probe (98) | byte-identical reply + logs |
| TakeRankingRewardForGuild port | direct oracle probe (107) | byte-identical reply + logs |
| MakeGuildCraft port | direct oracle probe (161) | byte-identical reply + logs |
| MakeGuildCraft success | seeded GuildCraft | reply + DB state match (epochs differ by run time) |
| RegisterGuildUniform success | seeded GuildUniform | byte-identical reply + DB state + logs |
| PutOnGuildUniform success | seeded registered uniform | reply + DB state match (epoch differs by run time) |
| RegisterGuildUniformWithDeletion success | seeded two uniforms | reply + DB state + logs match |
| TakeRankingRewardForGuild success | seeded guild, identity reset | byte-identical reply + DB state + logs |
| SeasonGuildRankingRewardList populated | seeded reward row | byte-identical list reply + logs |
| LoadGuildList populated | existing guilds 4/5/6 + bank items | byte-identical 569/422/207-byte replies + logs |
| Multi-fragment reassembly 55/140/176/197/200 | two-fragment zero payload | byte-identical complete replies + logs |
| Non-degenerate fragments 140/176/197 | 32-byte u64 payload | byte-identical replies/no-replies + logs |
| GuildRankingLogList populated | seeded PlayerType=2 row | byte-identical 128-byte reply + empty pagination + logs |
| LeaveGuild failure paths | invalid params + proc failure | byte-identical 31-byte replies + all log fields (OUTPUT params drained after SQL_ERROR) |
| ReportPostDetachmentResult invalid | structured differential payload | byte-identical 39-byte reply + logs |
| UpdateSeasonGuildCombatRecord invalid | short repeat-format payload | no reply + identical logs |
| UpdateGuildLevel invalid | structured differential payload | byte-identical 33-byte reply + logs |
| Craft fragments 149/155/158/167 invalid | non-fragment payload | no reply + identical logs |
| Craft fragments 149/155/158/167 valid | two-fragment 32-byte payload | byte-identical replies/no-replies + logs |
| InsertCache (12) / RegisterPawn (37) invalid | structured differential payload | byte-identical failure replies + logs |
| RestorePawn (49) invalid entry | structured payload | byte-identical reply + all seven log lines |
| RetrieveCharacterInfo (31) | invalid/unknown/valid names | byte-identical replies + log level |
| DepositInGuildBankByManager (143) invalid | structured payload | no reply + identical logs |
| CancelPawn (40) invalid | structured payload | byte-identical reply + four log lines |
| CheckPostCapacity (52) proc failure | unknown pcId | byte-identical compact frame + four log lines |
| Assent/AbandonGuildCraft (152/170) invalid | structured payload | no reply + identical logs |
| DetachPostAttachment (68) invalid | structured payload | NOT byte-exact: original emits uninitialised qword (varies per run) |
| Empty-payload decompose gaps 52/89/95/146/164/179/182/185 | reliable command sweep | byte-identical replies/no-replies + logs |
| Empty-payload 16/62/65 | reliable command sweep | byte-identical replies/no-reply + logs |
| RetrievePost (80/83/86) | empty payload | NOT byte-exact: original emits uninitialised qwords (vary per run) |
| UpdateGuildLevel real payloads | anonymous/named/item variants | byte-identical replies + logs; 34-param proc bound with typed ODBC |
| UpdateGuildLevel SUCCESS | reset bank, valid payment | byte-identical 55-byte reply + DB state (1000→900) + logs |
| LoadGuildMemberList populated | guild 6 (12 members) | byte-identical 472-byte reply + logs |
| LoadGuildContentsList populated | guild 6 (craft/assent/materials/product) | byte-identical 247-byte reply + logs; product mutations also agree |
| DeliverPost single-fragment | fragment probe | byte-identical reply + logs |
| Fragment paths 140/176/200 | single-fragment probes | byte-identical no-reply + logs |
| IncreaseGuildUniformQuota no-reply | direct oracle probe (197) | no reply + identical logs |
| RegisterGuildUniform port | direct oracle probe (188) | byte-identical reply + logs |
| PutOnGuildUniform port | direct oracle probe (191) | byte-identical reply + logs |
| RegisterGuildUniformWithDeletion port | direct oracle probe (194) | byte-identical reply + logs |
| DeliverPost non-fragment | direct oracle probe (55) | no reply + identical logs |
| DepositInGuildBank non-fragment | direct oracle probe (140) | no reply + identical logs |
| SeasonGuildRankingLogList port | direct oracle probe (101) | byte-identical reply + logs |
| LoadGuildList invalid path | direct oracle probe (89) | byte-identical reply + logs |
| ContractGuildUniform invalid | direct oracle probe (173) | no reply + identical logs |
| Fragment no-reply (176/200) | direct oracle probe (176/200) | no reply + identical logs |
| GateHello success reply | direct oracle probe (gate cmd 1) | byte-identical 4-byte frame |
| E2E runner | capture_oracle_frames.py | 4 checks now byte-exact, 6/6 PASS |
| Oracle batch | oracle_batch.py | 74 deterministic cases, 74/74 byte-exact |
| Empty-payload sweep | command_sweep.py (reliable: path-scoped stop, PowerShell start, 7 s) | 54/62 at last run; 12/59/188/200 were stale/artifact, 59 now fixed; 68/80/83/86 non-deterministic |
| Zero-payload sweep | payload_sweep.py (reliable variant) | earlier 62/62 predates the daemon-start fix; re-run pending |

## E2E checks

1. game hello (v109/v10, publisher garena) -> cmd 2 success ack
2. game hello with wrong game version -> cmd 3 failure ack
3. invalid command (999) -> error log, daemon stays alive
4. gate hello (v4/v10, wid 7801) -> cmd 2 with wid
5. economy ping relay (hint 1031) -> cmd 2 echo containing ping sequence
6. daemon still listening after all clients disconnect

Raw output: `analysis/e2e_result.md`.

## Command and procedure coverage (second pass)

- All 69 populated game commands in the dumped table resolve to a handler; the
  remaining entries are genuinely empty in the original table. Generated handlers
  decompose the original wire format, invoke the matching stored procedure and emit
  the original `<BEGIN>` / `<END PACKET HANDLER>` log lines with recovered file/line.
- 266 stored-procedure SQL escapes were extracted from all decompiled modules into
  `CacheProcTable`; `CacheDB_CallProcGeneric` binds typed parameters (bounded by the
  `?` placeholders). Handler→job→procedure mapping from `framework.c` replaced the
  fallback procedure for every named command family. The 10 previously unnamed
  commands were resolved by RVA from the decompiled job/log strings (e.g. cmd 37 =
  RegisterPawn, cmd 71 = ReportPostDetachmentResult, cmd 122 = LeaveGuild,
  cmd 128 = UpdateGuildNotificationMessage, cmd 143/149/155 = guild-bank/craft
  operations). The only three generated handlers still showing the generic fallback
  are cmd 1 (no DB by design) and cmds 7/34 which are replaced by hand-written
  oracle-matched handlers at runtime — so no active command dispatches to it.
- Oracle differential on a *copy* of the original binary: hello success, hello failure
  and gate hello replies are byte-identical; normalized startup logs are 13/13 identical;
  all handshake handler log lines match verbatim.

| LoadCharacter (25) success | `tests/e2e/loadchar_oracle.py 20301` | byte-exact: 19,030 B in 5 frames, SHA `353ebe78…` matches original |
| RegisterPawn (37) short echo | structured payload `QQ(2,171)` | byte-identical 22-byte ack |
| CancelPawn (40) short echo | structured payload `QQ(2,171)` | byte-identical 22-byte ack |
| RestorePawn (49) invalid owner / count | `QQ(2,0)` / `QQ(2,171)` | byte-identical acks (`0x26` / `0x27`) |
| DepositGuildBankByManager (143) proc-fail | string-bearing structured payload | byte-identical 22-byte `0x91` ack |
| MakeGuildCraft (161) partial decompose | `QQQQQ(2,6,171,1,100)` | byte-identical 24-byte `0xa3` ack |
| UpdateGuildFlagBearer (110) signed type | `QQQQQ(2,6,171,1,100)` | byte-identical `0x70` reason-4 ack |
| LeaveGuild (122) zero withdrawal reason | `QQQQQ(2,6,171,1,100)` | byte-identical `0x7c` reason-`0x67` ack |
| AssentGuildCraft (152) invalid params | `QQQQQ(2,6,171,1,100)` | byte-identical 40-byte `0x9a` reason-`0x78` ack |
| ReportPostDetachmentResult (71) valid/invalid | `qBqqqB` layouts | byte-identical field-echoing `0x49` acks (`0x54`/`0x53`); result flag gates reply |
| InsertCache (12) field echo | `hqqqcb` payloads | byte-identical 31-byte `0x0e` acks including `type` and `pcObjectId` echo |
| DepositGuildBankByManager (143) bad item level | `QQQQQ(2,6,171,1,100)` | byte-identical `0x91` reason-`0x72` ack |
| TakeRankingRewardForGuild (107) short payload | `QQQQ(2,6,171,100)` | byte-identical 21-byte `0x6d` ack |
| MakeGuildCraft (161) two-stage decompose | leading-`h` short / long-name / proper | byte-identical acks and no-reply cases |
| Hello (1) parameter validation order | 8-qword payload | byte-identical reason-`5` ack (nonzero fields checked before versions) |
| InitializeSeasonSchedule (4) list parsing | count 0 / 1 / 2 / 11 | byte-identical success, reason-`3`/`4`, and no-reply cases |
| CancelPawn (40) failure echo | long structured payload | byte-identical reserved-qword echo |
| InsertCache (12) ASLR fragment | repeated runs | high dword is uninitialized (0x7ff6/0x7ff7); matched observed value |
| RegisterPawn (37) long-payload failure | 4..8 qword payloads | byte-identical reason-`2`/`0x20` split by packet size |
| UnloadCharacter (28) PcCache tracking | standalone and after LoadCharacter | no-such-pc reason `0x1b`; after load, byte-identical success (seq25_28.py) |
| TakeRankingRewardForGuild (107) bad count | string-bearing payload | no reply with matching Initialize log |
| cmd25 DB-driven composition (5 new fields) | `SkillPage.current_skill_page`, `RandomStore.schedule_number/slot_count/free_draw_count/premium_draw_count` | controlled mutation: orig-vs-ours logical stream 0 diffs for every field |
| cmd25 RandomStore item slots | 8 slots × 6 item fields (33-byte stride, 315-byte row stride) | controlled mutation: 0 diffs for slots 1 and 8 and all field widths |
| cmd25 extra DB fields | `RandomStore.last_update_time` (8B), `ExtraCreatureProperty.vitality1_last_recharge_time` (2B) | controlled mutation: 0 diffs |
| cmd25 quota / skill flags | `ContentQuotaProperty.data_id` (16553), `SkillPage.skill_page_enable1..5` (17896+7i) | controlled mutation: 0 diffs |
| cmd25 season/duel records | `SeasonContentsCombatRecord` 8 fields, `SeasonContentsTimeAttackRecord` 4 fields ×2 rows (table order), `DuelBotTrainingRoomScore` version ×7 rows | controlled mutation: 0 diffs |
| cmd25 duel grade fields | 10 achievement/reward pairs ×7 rows | single-query row-buffer loader; controlled mutation 0 diffs for grades 1, 6 and 10 |
| High-bit id validation (20 cmds) | repeated C-record sweep payload | signed id checks and full-qword tid echoes; sweep5 0/62 diffs |
| All-ones payload sweep (62 cmds) | 64 × 0xFF | signed short `searchCount`, full tid echo; sweep6 0/62 diffs |
| cmd25 CraftUnion records | 2 × (u8 UnionType, u16 UnionExp) at 18982/18985 | controlled mutation of both rows plus type change: 0 diffs |
| cmd25 CreatureProperty.world_id | logical offset 28 | was hardcoded 7801, now DB-driven; mutation 99: 0 diffs |
| cmd25 CreatureProperty.deletion | LoadCharacter failure path | was sending full reply; now sends original's 22-byte `0x1b`/reason `0x18` failure ack when deleted; raw capture byte-identical |
| cmd25 CreatureProperty.job | ExtraCreature-area record near 16403 | original omits a 60-byte record and clears byte 16401 for jobs other than 6; composer now applies both with shifted downstream offsets. job=1 and job=7: 0 diffs (was 693) |
| cmd25 SeasonContentsTimeAttackRecord.BestRecordDetail | variable-length wide string near 18645/18796 | now recomposed with dynamic section length and shifted offsets; 0 diffs for 1-, 3-, 4-, 29-, 32-char strings on either/both rows |
| Handler log parity | 27+ commands incl. all of the above plus DeleteCacheNotify (11) and UnloadCacheNotify (15); also verified with C-record and UTF-16-name payload shapes | logcheck.py/logbatch.py: SAME for all listed; fixed shared ODBC diagnostic argument order, signed postKind in logs, 10-field RegisterPawn decompose, and deferred season-schedule validation log |
| RestorePawn (49) repeat block | multi-valid (3 entries), mixed valid/invalid, type 7/8 boundary, count=0 | now models the `hqqCcqQ;` repeat loop (10-byte entries, signed validation, per-entry logs, success ack after all entries); all five payload shapes SAME for reply and logs |
| UpdateSeasonGuildCombatRecord (104) valid path | 89-byte minimal payload, insert branch | full parse, validation, 9-param proc call, 0x69/0x6a replies and JobContext logs; reply+log+DB state SAME (cmp104.py, logdiff104.py) |
| AbandonGuildUniform (179) | valid success, invalid params, not-leader (db 1), no-guild (db 1), short packet | added missing decompose/ReplySuccess logs, suppressed spurious handleJob log on invalid params, and 0x88 reason mapping; reply+log+DB state SAME across all five cases (cmp179.py); three failure cases added to oracle batch |
| LoadUncompletedWarehouseItemAcquisition (204) | success (tid+pcId), zero pcId, negative pcId, short packet | new handler with `usp_LoadPropertyTransactionLogList` call, 0xcd/0xce replies and verify/handleJob logs; reply+log SAME; four oracle cases |
| Generic proc wrapper | multi-argument exact handlers (cmd 104/204) | fixed aliased param storage (all integer ODBC binds shared one stack slot); DB state now byte-identical for cmd 104 insert and negative-pc failure |
| ContractGuildUniform (173) | valid success (226B), base/uniform/recipe/payment count failures, truncation, limit/name validation, no-guild DB failure, quota-overflow | full repeat-block parser, 122-placeholder proc wrapper with all 28+28+28 arrays and payment block, 0xae/0xaf replies and JobContext logs; reply+log+DB state SAME (cmp173.py); seven oracle cases |
| Dispatch table | cmds 206..65535 with NULL slots | removed the old `<206` bound and sized the game table to 65536 to match the original's unbounded raw-index lookup; unknown commands produce the identical `invalid command` log |
| PreLoadSeasonContentsCombatRecord (225) | success (1 and 2 DB rows), invalid tid/pc, negative pcid DB failure, short packet | new proc wrapper with 10-column fetch and 35-byte repeat records, 0xe2/0xe3 replies and JobContext/CacheDB logs; reply+log SAME; four oracle cases |
| UpdateSeasonGuildCombatRecord (104) step 4 | 64-byte all-0x02 sweep payload | added the original's fourth decompose step (`chqsqqqhcqss`, three wide strings); sweep no longer false-accepts, valid 89-byte path still DB-exact |
| LoadRaidDungeonList (251) | any payload (2 qwords, empty, 0xFF) | replaced the old mis-wired stub with `usp_LoadRaidDungeon` call, raw 0xfc header-only reply and correct 0x141b/0x1433/0x143d logs; reply+log SAME |
| RetrievePcData (207) | `hQqq` select request, short packet | deterministic no-PcCache failure path with 0x1265/0x1271 logs and 0xd1 reason-2 ack; reply+log SAME |
| ChangeCharacterAppearance/Sex/Race (213/216/219) | short payload, bad 92-entry count | failure paths with reason 2/0xa5/0xa6/0xa9 and exact begin/decomp/count/ack/end logs; reply+log SAME |
| RetrieveClosetItemInfoForTaking (231) | short packet, invalid parameters, no-item result | `hqqhh` parser, 0x9b/0x9c reasons, 0xe9 reply and exact logs; reply+log SAME |
| RenameCharacter (222) | short payload, all-0x02 sweep | `hqqqss` decompose-failure path with 0xe0 reason-2 ack and exact logs; reply+log SAME |
| LoadCharacterMileageDepositRetryList (245) | `hqq` payload, short packet, sweep | header-only 0xf6 reply with i=10 and retryListCount log; reply+log SAME |
| Wide dispatch sweep | all cmds 0..255 with 64 x 0x02 payload, DB reset between runs | reply divergences reduced from 14 to 0 real handler gaps; cmd 37 and 210 were single-connection timeout/misalignment artifacts — direct probes match |
| BindRaidDungeon (254) | `"hqiq"` success, zero data id, zero expiration, short packet | new `usp_InsertRaidDungeon` wrapper echoing `SCOPE_IDENTITY`; reply+log+DB state SAME with a DB restore between daemons (`cmp254.py`); three deterministic failure cases in oracle batch |
| Closet put/take (234/237), MakeMileageDeposit (240) | direct (non-fragmented) packets | original's `FragmentPacketConcatenater::Add` failure path reproduced (begin/invalid/end logs, no reply); log parity SAME |
| Finish/FailMileageDepositNotify (243/244) | `"hqq"` / `"hqi"` with DB failure, invalid params, short packet, and seeded `MileageDeposit` row (state 2) | dedicated proc wrappers with exact CacheDB/JobContext logs; reply+log+DB state SAME (cmp_mileage.py: success archives row, fail sets state 3) |
| UpdateRaidDungeon (257) | `"hqicq"` with DB failure, short packet, seeded `RaidDungeon` row | `usp_UpdateRaidDungeon` wrapper; failure reply+log SAME, success log+DB state SAME (cmp_raid.py); original's success ack contains an uninitialised trailing qword (varies per run), so byte-exact success parity is impossible — ours sends 0 |
| RecoverUncompletedWeaponAppearanceChange (263) | `"hqq"` success (empty repair list), invalid pc, short packet | exact 0x108/0x109 replies and JobContext/CachePacketHandler logs; reply+log SAME |
| RetryTakeRankingReward (272) | `"hqq"` success (no incomplete rewards), invalid pc, negative pc DB failure, short packet | `usp_LoadIncompletionSeasonContentsRankingReward` wrapper with exact CacheDB/JobContext logs; reply+log SAME |
| LoadSeasonContentsRankingLogList (275) | `"hqq"` success (empty list), invalid pc, short packet | `usp_LoadSeasonContentsRankingLog` wrapper; header-only 0x114 reply, 0x115 failure ack and exact logs; reply+log SAME |
| UpdateDuelBotTrainingRoomScore (285) | `"hqqhhQhh" + 20 grades`, update/insert branches, invalid pc, short packet | dedicated 23-param `usp_Update/InsertDuelBotTrainingRoomScore` wrappers with exact 20-field JobContext logs; reply+log+DB state SAME (cmp285.py, DB restored between daemons) |
| AbortCraft (300) | `"hqqq"` success (seeded in-progress craft), no-such-craft DB failure, invalid pc, short packet | dedicated `usp_AbortCraft` wrapper with exact CacheDB/JobContext logs; reply+log+DB state SAME (cmp_abort_craft.py, DB restored between daemons) |
| JoinCraftUnion (303) | `"hqqch"` success, quota failure, invalid pc, short packet | dedicated `usp_JoinCraftUnion` wrapper (3 placeholders), signed unionType/quota in logs, exact reason 0x16/3; reply+log+DB state SAME (cmp_join_union.py) |
| LeaveCraftUnion (306) | `"hqqc"` success (removes row), no-row case, invalid pc, short packet | dedicated `usp_LeaveCraftUnion` wrapper with exact (typo-preserved) log text; reply+log+DB state SAME (cmp_leave_union.py) |
| RecoverUncompletedCraft (309) | `"hqqh"` success (rollback+rollforward), invalid pc, short packet | two dedicated 3/4-param proc wrappers with TransactionType=20 (recovered from decomp); reply+log+DB state SAME (cmp_recover_craft.py) |
| RetryTakeDuelBotTrainingRoomReward (291) | `"hqq"` success (empty list), invalid tid/pc, negative pc DB failure, short packet | `usp_LoadIncompletionDuelBotTrainingRoomReward` wrapper; reply+log SAME |
| RetryTakeAchievementReward (342) | `"hqq"` success, invalid/negative pc, short packet | `usp_LoadIncompletionAchievementReward` wrapper; reproduces original's quirk of sending a failure ack followed by a success ack on verify/DB failure; reply+log SAME |
| TencentLoadGuildMemberList (312) | `"hq"` with garena publisher (7) | reproduces original's publisher guard failure (reason 2) with exact JobContext crash log and 0x13a `hqE` reply; reply+log SAME |
| Tencent family (315/318/321/324/327/330/333) | 16-byte probe payloads | **best-effort**: reproduces the observed decompose-failure and publisher-guard replies (exact bytes), log lines/levels and reason 2; the Tencent-only job bodies (QQ group APIs) are NOT implemented — see `TODO.md` |
| FinishTakeAchievementReward (339) | all-0x02 payload | **best-effort**: reproduces the observed failure reply and JobContext logs; the real proc completion path is not implemented — see `TODO.md` |

## Known scope limits

- `BindRaidDungeon` (254) inserts a `RaidDungeon` row and echoes the new identity, so
  its success reply is stateful: parity is verified with a DB restore between the two
  daemons (`cmp254.py`), while only its deterministic failure cases are in the oracle
  batch. The original's `ExpirationTime` for some misaligned payload shapes can be
  uninitialised; the correctly shaped `"hqiq"` payload maps it directly.

- `LoadCharacter` (cmd 25) now emits the full 5-frame ~19 KB reply, byte-exact
  for the oracle DB state. The base section, 11 child sections and job region
  are composed from live DB data; the ~1.5 KB trailing span is embedded as
  protocol-framing/tagged constants (verified invariant under controlled mutations).
  The QuestProperty mission fields 1..5 (completion and achievement value) are now
  DB-driven via the corrected `kFields_Quest` map — a controlled mutation of all eight
  fields 2..5 changed the same 8 wire bytes (10234/10237/10241/10244/10248/10251/
  10255/10258) in both the original and the reconstruction, with 0 diffs
  (`analysis/lc_mutate.py`). Full DB-driven coverage of the remaining tagged spans
  remains pending. `analysis/loadchar_decode.py` decodes the
  fragmentation and header and was used to verify a controlled DB mutation
  (`CreatureProperty.name` ↔ wide string + length field).
  `analysis/compose_base.py` reconstructs the first **535 bytes byte-exactly**
  (0 diffs) from `CreatureProperty`. The generic `analysis/compose_child.py`
  adds nine byte-exact child sections (WeaponProperty, CostumeProperty ×2,
  GroceryProperty, GemProperty, AccessoryProperty ×2, AcquiredSkill1/2):
  **13,196 of 19,010 reply bytes (~69%) are proven byte-exact from the DB**,
  plus a near-exact QuestProperty section (~85% characterized). Full port
  still requires a few small sections and the 9 job-append sections.
- `DetachPostAttachment` (68) and post Retrieve handlers (80/83/86): original
  failure frames contain uninitialised qwords that vary per run.
- Generated handlers reproduce dispatch, wire-format parsing, stored-procedure invocation
  and log lines, but not every application-level side effect of the original's async
  job graph (per-PC typed collections, delayed write-behind queues).
- Failure-reply reason codes for generated commands are derived from the procedure
  return value rather than each original job's full validation logic.
