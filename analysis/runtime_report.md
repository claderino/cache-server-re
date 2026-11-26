# Runtime Forensics Report — CacheDaemon PID 1972 (Blade & Soul Cache Daemon)

**Date of collection:** 2026-11-26 (live system, afternoon session)
**Target:** live production process `CacheDaemon` PID **1972**, image `D:\service\CacheDaemon01\bin\CacheDaemon.exe`
**Config:** `D:\Service\CacheDaemon01\bin\cached.config.xml`
**Cert:** `D:\service\DBConfig\Cached.cfg`
**Role of this report:** read-only evidence collection for reverse engineering. **No production process, port, DB, or file was modified. No binary was executed, no production port was bound, no DB query was issued.**

---

## 0. Safety compliance

All operations were reads only:
- `Get-Process`, `Get-NetTCPConnection`, `netstat -ano`, `Get-ChildItem`, `Get-Content`, `Select-String`, `Get-Item ... .VersionInfo`.
- No `Start-Process`, `Stop-Process`, `Invoke-Sqlcmd`, or writes to `D:\...` were performed.
- All written artifacts live under `C:\serverside_re\cache\analysis\`.
- **Credentials are redacted throughout** (cert password, and other credential fields).

---

## 1. Process identity

```
Id           : 1972
ProcessName  : CacheDaemon
Path         : D:\service\CacheDaemon01\bin\CacheDaemon.exe
StartTime    : 11/26/2026 7:03:45 AM
CPU          : 12.703125
WorkingSet64 : 60567552
```

File version info (read-only metadata):

```
FileVersion      : 0, 0, 210, 828
ProductVersion   : 0, 0, 210, 828
ProductName      : Bloade & Soul Cache Daemon   (sic — typo in resource)
FileDescription  : Blade & Soul Cache Daemon
CompanyName      : NCSOFT
OriginalFilename : CacheDaemon.exe
```

Loaded modules of interest: `ODBC32.dll`, `CRYPT32.dll`, `DPAPI.DLL`, `WS2_32.dll`, `MSVCR100.dll`/`MSVCP100.dll` (VS2010 runtime), plus local DLLs `bsConsole_sv64.dll`, `GeoData_sv64.dll`, `XmlReader_sv64.dll`, `StsMsgSrv64.dll`, `ncguardserver64.dll`, `ggauth64_53.dll`. `ODBC32.dll` corroborates DB connectivity via ODBC.

Sibling DLL versions: `bsConsole_sv64.dll` and `XmlReader_sv64.dll` are `0,0,210,359` ("BnS Console Library" / XmlReader). Main exe is `0.0.210.828`, matching the log banner.

---

## 2. Network footprint (exact, correlated to PID 1972)

### 2.1 Port table — listeners (production ports, never bound by us)

| Protocol | Local address | Local port | State | Owning PID | Meaning |
|---|---|---|---|---|---|
| TCP | 0.0.0.0 | **20201** | LISTENING | 1972 | `gamed-listen-port` — GameDaemon-facing cache service |
| TCP | 0.0.0.0 | **20202** | LISTENING | 1972 | `economy-listen-port` — CacheGate-facing economy service |
| UDP | — | — | — | — | **No UDP endpoints owned by PID 1972** (`Get-NetUDPEndpoint` returned empty) |

`netstat -ano` confirmation (trimmed):

```
TCP    0.0.0.0:20201    0.0.0.0:0    LISTENING    1972
TCP    0.0.0.0:20202    0.0.0.0:0    LISTENING    1972
```

### 2.2 Inbound established sessions

Port **20201** (game-daemon port): 17–19 concurrent `ESTABLISHED` connections, all from `127.0.0.1` with ephemeral source ports `63684–63701`. Correlated remote owner:

```
port 63684..63701: PID 24160 name=GameDaemon path=D:\service\GameDaemon01\bin\GameDaemon.exe
```

Port **20202** (economy port): one long-lived connection:

```
127.0.0.1:20202  <-> 127.0.0.1:63058  ESTABLISHED
port 63058: PID 22792 name=CacheGate path=D:\service\CacheGate\bin\CacheGate.exe
```

### 2.3 Outbound connections

| Local | Remote | State | Remote owner / role |
|---|---|---|---|
| `172.17.86.194:63056` | `172.17.86.194:54101` | ESTABLISHED | PID 4540 `sqlservr.exe` — `C:\Program Files\Microsoft SQL Server\MSSQL16.SQLEXPRESS\MSSQL\Binn\sqlservr.exe` (production DB; internal IP = same host) |
| `127.0.0.1:<ephemeral>` (e.g. 58151) | `127.0.0.1:21102` | SYN_SENT (transient) | `alert-send-address` from config; **no listener on 21102** — retries observed from multiple daemons |

Exact first snapshot (Get-NetTCPConnection, PID 1972):

```
LocalAddress  LocalPort RemoteAddress RemotePort       State
0.0.0.0           63056 0.0.0.0                0       Bound
0.0.0.0           58151 0.0.0.0                0       Bound
172.17.86.194     63056 172.17.86.194      54101 Established
127.0.0.1         58151 127.0.0.1          21102     SynSent
127.0.0.1         20202 127.0.0.1          63058 Established   (CacheGate)
0.0.0.0           20202 0.0.0.0                0      Listen
127.0.0.1         20201 127.0.0.1       63684-63701 Established (GameDaemon, 18 sessions)
0.0.0.0           20201 0.0.0.0                0      Listen
```

Later recheck showed the 21102 attempt had recycled to a new ephemeral port (the alert sender is periodic and shared):

```
netstat -ano | 21102:
TCP  127.0.0.1:59561  127.0.0.1:21102  SYN_SENT  24048  (ArenaLobby)
TCP  127.0.0.1:59562  127.0.0.1:21102  SYN_SENT  24160  (GameDaemon01)
TCP  127.0.0.1:59563  127.0.0.1:21102  SYN_SENT  25080  (GameDaemon, ArenaDaemon01)
```

**Interpretation:** the daemon listens only on 20201/20202; it connects outbound to the local SQL Server instance (SQLEXPRESS, port 54101) and periodically attempts to send alert logs to `127.0.0.1:21102`, which is not currently listening. No connections to external hosts were observed.

Raw snapshots saved to `raw_tcp_pid1972.txt` and `raw_netstat_pid1972.txt` in this directory.

---

## 3. Configuration — `cached.config.xml` (full, no secrets in this file)

```xml
<?xml version='1.0' encoding='utf-8'?>
<config module='cached'>
	<option name='root-path' value='D:\Service\CacheDaemon01\'/>
	<option name='log-path' value='D:\log\CacheDaemon01\'/>
	<option name='cert' value='D:\service\DBConfig\Cached.cfg'/>
	<option name='worker-thread' value='0'/>
	<option name='dump-type' value='2'/>
	<option name='publisher' value='garena'/>
	<option name='gamed-listen-port' value='20201'/>
	<option name='economy-listen-port' value='20202'/>
	<option name='alert-send-address' value='127.0.0.1:21102'/>
	<option name='max-post-count' value='20'/>
	<option name='print-cache-sync-delay-log' value='yes'/>
	<option name='total-sync-delay-check-time' value='1500'/>
	<option name='dequeue-delay-check-time' value='500'/>
	<option name='db-sync-delay-check-time' value='500'/>
	<option name='callback-delay-check-time' value='500'/>
	<option name='print-sync-packet-receipt-log' value='yes'/>
	<option name='print-packet-handle-delay-log' value='yes'/>
	<option name='packet-handle-delay-check-time' value='1000'/>
</config>
```

(Original also contains inline comments: `worker-thread 0 = system recommend`; `dump-type 2 = full dump`; publisher options `default, tencent, innova, ncjapan, sea, nctaiwan, ncwest`; sync-delay defaults documented as 3000/1000/1000/1000 ms — this deployment tightens them to 1500/500/500/500.)

**Key takeaways:** publisher = `garena`, world cluster 7801 (from logs), two listen ports, alert sink 21102, three-tier async cache-sync instrumentation (dequeue → DB → callback), packet-handle-delay instrumentation, full minidumps enabled.

---

## 4. Cert / DB connection string — `D:\service\DBConfig\Cached.cfg` (REDACTED)

Raw structure (99 bytes, single line, semicolon-delimited ODBC connection string — **credentials redacted**):

```
DRIVER={SQL Server};SERVER=WIN-TCL813L8OKK\SQLEXPRESS;UID=<REDACTED>;PWD=<REDACTED>;DATABASE=BlGame01;
```

Reported per instructions:
- **Driver:** `{SQL Server}` — legacy Microsoft ODBC SQL Server driver
- **Server:** `WIN-TCL813L8OKK\SQLEXPRESS` (local machine, SQL Server Express; confirms port 54101 listener)
- **Database:** `BlGame01`
- **General structure:** flat `KEY=value;KEY=value;...` ODBC string, no XML, no comments, trailing semicolon. UID/PWD fields present (values withheld). Matches the sibling `SUGGESTIONS.md` description of all `<module>.cfg` cert files.

`csauth3.cfg` in `bin\` (4610 bytes) is a **GameGuard/CSAuth3 anti-cheat INI**, not a DB credential file — sections `[PROTOCOL]`, `[CONFIG]`, `[UPDATE]` with Korean comments and `StartProtocol=0`, `ConfigAutoLoadPeriod=30`. It is shared byte-identically with other daemons.

---

## 5. Log directory structure

**Location:** `D:\log\CacheDaemon01\` (config `log-path`). Flat directory, no subdirectories, no separate `fatal\` dumps for this daemon.

- **449 `.log` files, ~38.0 MB**, spanning `2023-08-01 11:56` → `2026-11-26 12:43`.
- **58 distinct session tags.**
- Naming convention: `cached(YYYYMMDD-HHMMSS,PID)YYYYMMDD-HH.log` — session start timestamp + PID embedded in every hourly-rotated file. The live process's files are `cached(20261126-070345,01972)20261126-07.log` … `-12.log` (PID `01972` = 1972).

Live session file sizes:

```
cached(20261126-070345,01972)20261126-07.log   92574
cached(20261126-070345,01972)20261126-08.log  145273
cached(20261126-070345,01972)20261126-09.log  120751
cached(20261126-070345,01972)20261126-10.log  175087
cached(20261126-070345,01972)20261126-11.log  184139
cached(20261126-070345,01972)20261126-12.log  110593   (total 4559 lines at collection)
```

Log line format: `timestamp,SourceFile.cpp,line,(level),[component], message` (levels seen: `debug`, `notice`, `error`; matches sibling notes that level numbering differs from the display strings).

### 5.1 Startup banner — exact lines from the live session

```
2026/11/26-07:03:46.038,Daemon.cpp,483,(debug),[cached], Starting, daemon: Blade&Soul Cache Daemon, version: 0.0.210.828, desc: Blade&Soul Cache Daemon
2026/11/26-07:03:46.038,Daemon.cpp,484,(debug),[cached], Network Configuration, daemon: Blade&Soul Cache Daemon, hostname: WIN-TCL813L8OKK, public: 0.0.0.0, internal: 172.17.86.194
2026/11/26-07:03:46.038,CacheDaemon.cpp,344,(debug),[cached], CacheDaemon::checkPublisher; succeeded to check publisher, publisher:garena, publisherCode:7
2026/11/26-07:03:46.117,CacheDaemon.cpp,389,(debug),[cached], CacheDaemon::loadWorldConfig; succeeded to load world cluster, worldClusterId:7801
2026/11/26-07:03:46.123,WorldManager.cpp,62,(debug),[world manager], WorldManager::AddWorld; succeeded to add world, worldId:7801
2026/11/26-07:03:46.123,CacheDaemon.cpp,396,(debug),[cached], CacheDaemon::loadWorldConfig; succeeded to load world list, worldCount:1
2026/11/26-07:03:46.137,JobContext.cpp,1105,(notice),[job context], RepairPropertyTransactionJob::handleJob; repair completed, loaded:0, repaired:0
2026/11/26-07:03:46.137,CacheDaemon.cpp,332,(notice),[cached], CacheDaemon::initialize; daemon initialization success
2026/11/26-07:03:47.152,CacheDaemon.cpp,432,(notice),[cached], CacheDaemon::initNetwork; opened gamed port successfully, portId:1, portNumber:20201
2026/11/26-07:03:47.154,CacheDaemon.cpp,445,(notice),[cached], CacheDaemon::initNetwork; network initialization success
2026/11/26-07:03:47.154,CacheDaemon.cpp,482,(notice),[cached], CacheDaemon::openListenPort; opened economy port successfully, portId:2, portNumber:20202
2026/11/26-07:03:47.154,CacheDaemon.cpp,472,(notice),[cached], CacheDaemon::onStart; service ready
2026/11/26-07:03:47.154,Daemon.cpp,530,(debug),[cached], start, daemon: Blade&Soul Cache Daemon, version: 0.0.210.828, loading time: 1172
```

Only one daemon version appears in all 449 logs: **0.0.210.828**. Older sessions (2023 / 2026-08) logged `internal: 10.0.2.15` or `192.168.88.240`; the current host NIC is `172.17.86.194`. No full config-dump section (`==== ... ====`) or version component table is present in the log files — those come from the `--version` CLI path described in the sibling suggestions, which we deliberately did not invoke on production.

### 5.2 Economy / CacheGate handshake and keepalive — exact lines

```
2026/11/26-07:03:48.963,Port.cpp,648,(debug),[session], created, port-id:2, session-id:200000001, session:00000000031C0000
2026/11/26-07:03:48.963,EconomyChannel.cpp,213,(notice),[economy channel], EconomySessionHandler::OnAccept; accepted economy session, sessionId:0x200000001, portId:2, sessionIndex:1
2026/11/26-07:03:48.963,Session.cpp,471,(debug),[session], accepted from, port id: 2, session id:200000001, this:00000000031C0000, ip:127.0.0.1, port:63058, socket:0000000000000A88
2026/11/26-07:03:48.965,EconomySessionHandler.cpp,55,(debug),[economy packet handler], HandleCacheGateHello; decomposed packet, cache-gate-packet-version:4, economy-common-packet-version:10, wid:7801
2026/11/26-07:03:48.965,EconomySessionHandler.cpp,108,(notice),[economy packet handler], HandleCacheGateHello; sent hello success ack, wid:7801
2026/11/26-07:03:52.163,EconomySessionHandler.cpp,146,(debug),[economy packet handler], HandleCacheGateRelay; recv relay, relay-from:0, relay-to:7801, relay-tid:1, relay-hint:1031, relay-reserved:0, command:1031
2026/11/26-07:03:52.163,EconomySessionHandler.cpp,317,(debug),[economy packet handler], HandleCacheEconomyPingReq; decomposed packet, pingSeq:1
2026/11/26-07:03:52.163,EconomySessionHandler.cpp,321,(notice),[economy packet handler], HandleCacheEconomyPingReq; sent ping success ack, pingSeq:1, relay-from:7801, relay-to:0, relay-tid:1, relay-hint:1032, relay-reserved:0, ...
```

Keepalive is exactly **once per minute** (07:03:52, 07:04:52, …, 12:39:52), `command:1031` request / `relay-hint:1032` ack, `pingSeq` monotonically increasing (337 by 12:39).

### 5.3 GameDaemon handshake and character cache — exact lines

```
2026/11/26-07:06:26.904,Port.cpp,648,(debug),[session], created, port-id:1, session-id:100000001, session:0000000001050000
2026/11/26-07:06:26.904,Session.cpp,471,(debug),[session], accepted from, port id: 1, session id:100000001, ... ip:127.0.0.1, port:63684, socket:0000000000000884
2026/11/26-07:06:26.904,CachePacketHandler.cpp,73,(debug),[cache packet handler], HandleCacheGame_HelloReq; decomposed packet, cache-game-packet-version:109, economy-common-packet-version:10, ipAddress:172.17.86.194, portNo:10100, publisher:garena
2026/11/26-07:06:26.904,CachePacketHandler.cpp,128,(notice),[cache packet handler], HandleCacheGame_HelloReq; sent hello success ack
2026/11/26-07:06:26.905,CachePacketHandler.cpp,5147,(debug),[cache packet handler], HandleCacheGame_LoadRaidDungeonListReq; <BEGIN PACKET HANDLER>
```

End of live session (character load/unload cycle):

```
2026/11/26-12:38:16.117,PcCache.cpp,944,(debug),[pc cache], PcCache::loadChildren; succeeded to load data, pcId:0xA1, type:21, typeName:AcquiredSkill1, count:2
2026/11/26-12:38:16.121,CachePacketHandler.cpp,1055,(notice),[cache packet handler], HandleCacheGame_LoadCharacterReq; sent load character ok ack, gameTid:0x3F, pcId:0xA1, guildId:0x0
2026/11/26-12:40:05.108,CachePacketHandler.cpp,1093,(debug),[cache packet handler], HandleCacheGame_UnloadCharacterReq; decomposed packet, tid:0x40, pcId:0xA1
2026/11/26-12:40:05.108,CacheMain.cpp,134,(debug),[cache], succeeded to unload character, key:0xA1
2026/11/26-12:40:05.117,CacheMain.cpp,831,(debug),[cache], remove root object success, key:0xA1
```

### 5.4 Handlers observed across the archive (functionality map)

Counts of `<BEGIN PACKET HANDLER>` occurrences in all 449 logs:

| Handler | Count | Handler | Count |
|---|---:|---|---:|
| HandleCacheEconomyPingReq | 23843 | HandleCacheGame_LoadGuildMemberListReq | 225 |
| HandleCacheGame_HelloReq | 1573 | HandleCacheGame_LoadGuildContentsListReq | 225 |
| HandleCacheGame_RecoverUncompletedCraftReq | 738 | HandleCacheGame_LoadGuildListReq | 150 |
| HandleCacheGame_RetryTakeAchievementRewardReq | 738 | HandleCacheGame_LoadRaidDungeonListReq | 83 |
| HandleCacheGame_LoadCharacterReq | 738 | HandleCacheGame_RetrieveFactionStatisticsReq | 75 |
| HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq | 738 | HandleCacheGame_InitializeSeasonContentsScheduleReq | 75 |
| HandleCacheGame_InitializeCharacterReq | 738 | HandleCacheGateHello | 63 |
| HandleCacheGame_PreLoadSeasonContentsCombatRecordReq | 738 | HandleCacheGame_FinishWarehouseItemAcquisitionNotify | 6 |
| HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq | 738 | HandleCacheGame_TryWarehouseItemAcquisitionReq | 6 |
| HandleCacheGame_RetryTakeRankingRewardReq | 738 | HandleCacheGame_RegisterCraftReq | 3 |
| HandleCacheGame_LoadSeasonContentsRankingLogListReq | 738 | HandleCacheGame_TakeCraftReq / RemovePawnReq / DeliverPostReq / UpdateSeasonContentsTimeAttackRecordReq / RegisterPawnReq / CheckPostCapacityReq | 1 each |
| HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq | 727 | | |
| HandleCacheGame_UnloadCharacterReq | 726 | | |
| HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq | 422 | | |

Backing jobs: `InitializeSeasonContentsCombatRecordJob`, `InitializeSeasonContentsTimeAttackRecordJob`, `RepairUncompletedWeaponAppearanceChangeJob`, `RecoverUncompletedCraftJob`, `PreLoadSeasonContentsCombatRecordJob`, `LoadUncompletedWarehouseItemAcquisitionJob`, `LoadSeasonContentsGuildRankingLogListJob`, `InitializeSeasonContentsScheduleJob`, `RetrieveFactionStatisticsJob`, `RepairPropertyTransactionJob`, `Try/FinishWarehouseItemAcquisitionJob`, `Register/TakeCraftJob`, `UpdateSeasonContentsTimeAttackRecordJob`.

`PcCache::loadChildren` child types (type id → name), observed verbatim:

```
WeaponProperty, CostumeProperty, AccessoryProperty, GemProperty, GroceryProperty,
QuestProperty, QuestList, EffectProperty, RecycleTimeProperty, DiscoveryArea,
ActivatedTeleport, ClientOption, ExtraCreatureProperty, ContentQuotaProperty,
SkillPage, AcquiredSkill1..5, RandomStore, RaidDungeonBindProperty, RaidDungeonUnbindProperty
```

### 5.5 Async cache sync / delay instrumentation — exact lines

`print-cache-sync-delay-log=yes` and `print-packet-handle-delay-log=yes` produce these:

```
2026/08/21-20:38:03.509,CacheMain.cpp,1523,(debug),[CacheSyncDelayLog], Update; db sync delay, delayTime:1735, pcId:0x0, type:2, key:0xA5
2026/08/21-20:38:03.509,CacheMain.cpp,1512,(debug),[CacheSyncDelayLog], Update; dequeue delay, delayTime:1594, pcId:0xA5, type:2, key:0xA5
2026/08/24-23:15:24.612,CacheMain.cpp,1523,(debug),[CacheSyncDelayLog], Update; db sync delay, delayTime:6062, pcId:0x0, type:3, key:0x1E79000000003933
2026/08/21-20:38:01.801,GamedChannel.cpp,123,(debug),[PacketHandleDelayLog], cache game packet handle delay, command:282, delayTime:3906
2026/08/24-23:14:51.831,GamedChannel.cpp,123,(debug),[PacketHandleDelayLog], cache game packet handle delay, command:228, delayTime:11578
2026/11/25-07:09:36.081,GamedChannel.cpp,123,(debug),[PacketHandleDelayLog], cache game packet handle delay, command:228, delayTime:1016
```

This confirms a **multi-stage asynchronous write-behind cache**: client/game packet → queue (`dequeue delay`) → DB write (`db sync delay`) → callback, with `pcId`, cache `type`, and object `key` tracked per item. The live session had zero `[CacheSyncDelayLog]` records (no slow writes at collection time). Packet command ids seen include **25, 228, 282** on the game channel and **1031/1032** on the economy relay.

### 5.6 DB evidence — stored procedures and ODBC errors (historical, 2026-08-21)

Only one `CacheDB::` function logs directly; the failure chain is captured exactly:

```
2026/08/21-15:39:32.055,Db.cpp,186,(error),SQLExecute(): [10054] 01000, [Microsoft][ODBC SQL Server Driver][DBMSLPCN]ConnectionWrite (send()).
2026/08/21-15:39:32.055,Db.cpp,186,(error),SQLExecute(): [11] 08S01, [Microsoft][ODBC SQL Server Driver][DBMSLPCN]General network error. Check your network documentation.
2026/08/21-15:39:32.055,CacheDB.cpp,7749,(error),[cache db], CacheDB::LoadSeasonContentsGuildRankingLogList; failed to execute stored procedure, dbRetValue:0
2026/08/21-15:39:32.055,JobContext.cpp,4549,(error),[job context], LoadSeasonContentsGuildRankingLogListJob::handleJob; failed to load season contents guild ranking log list, dbRetValue:0
```

Evidence: the daemon calls **SQL Server stored procedures** through ODBC (`Db.cpp:186 SQLExecute`), wraps them in `CacheDB::*` methods and `JobContext` jobs, and checks a `dbRetValue`. The legacy `{SQL Server}` driver produced transient network errors in August; the current session shows no DB errors.

### 5.7 Other error messages in the archive (all non-fatal to current process)

```
2026/08/21-12:56:45.411,GamedChannel.cpp,192,(error),[gamed channel], GamedChannel::onCloseAll; all gamed session closed
2026/08/21-20:41:08.333,EconomyChannel.cpp,157,(error),[economy channel], EconomyChannelManager::AddEconomyChannel; failed to add world channel, wid:7801
2026/08/21-20:41:08.333,EconomySessionHandler.cpp,91,(error),[economy packet handler], HandleCacheGateHello; economy channel duplication; kick old economy channel, wid:7801
2026/08/21-20:41:08.333,Session.cpp,964,(error),[session], packet handler failed, id:200000002, ... port-running:true
2026/08/24-23:16:06.692,PipeConsole.cpp,311,(error),[thread], thread frozen, name:IoWorker, id:0x00004770, frozen-seconds:68, max-frozen-seconds:60
2026/08/24-23:34:34.972,PipeConsole.cpp,311,(error),[thread], thread frozen, name:Log, id:0x00004738, frozen-seconds:63, max-frozen-seconds:60
```

Categories: all-game-session-closed on GameDaemon reconnect; duplicate economy channel replacement; packet handler failures; watchdog "thread frozen" warnings (IoWorker / Log) during heavy load. **The live 2026-11-26 session contains zero `error`, `warn`, `fail`, or `exception` lines.**

---

## 6. Other data files read by the daemon

- Under `D:\Service\CacheDaemon01\` there is **only** `bin\` — no `data\`, `config\`, or XML files:

```
bin\bsConsole_sv64.dll              121856  2017-06-20
bin\cached.config.xml                 2460  2023-05-08
bin\CacheDaemon.exe                3511296  2019-12-18
bin\csauth3.cfg                       4610  2017-04-14
bin\dbghelp.dll                    1410984  2017-04-14
bin\GeoData_sv64.dll                 25600  2017-06-20
bin\ggauth64_27.dll                 114688  2016-12-15
bin\ggauth64_53.dll                 231936  2017-04-14
bin\ncguardserver64.dll            1799792  2017-04-14
bin\StsMsgSrv64.dll                 390144  2017-06-20
bin\XmlReader_sv64.dll             2037760  2017-06-20
```

- **`D:\Service\data` does not exist.**
- No file paths with `.xml` are logged by CacheDaemon; all cache payloads come from GameDaemon over 20201 and from SQL Server. The `root-path` config value is used as a base for logs/state, not for bundled XML game data.
- Nearby modules do have static XML data (e.g. `D:\Service\GameDaemon01\data\GameData_GARENA.zip\zone\*.xml` zone configs, `D:\Service\LobbyDaemon\data\BnSFilterName.txt` 334 KB, `D:\Service\RankingDaemon\data\RankingRewardGroupData.xml` 8.6 KB) — these are **GameDaemon/Lobby/Ranking** data, not loaded by CacheDaemon.
- `D:\service\DBConfig\` holds one flat ODBC cert per daemon (`Cached.cfg` 99 B, `Craftd.cfg`, `RankingDaemon.cfg`, etc.); `Cached.cfg` is the one referenced by this daemon.

---

## 7. Context from sibling suggestions (read as requested)

- `C:\serverside_re\SUGGESTIONS.md` (ranking module) and `C:\serverside_re\achievement\suggestions.md` confirm:
  - shared BloodLib framework + `XmlReader_sv64.dll` + `bsConsole_sv64.dll`; GameGuard DLLs unreferenced;
  - wire format `[u16 len][u16 cmd][fields...]` little-endian, max 4000, fragment headers `[u16 len][u16 cmd][u32 total]`;
  - `--version` prints a component table byte-for-byte (must be replicated), CLI parsing only when a console exists, `runMode=0` service when no console;
  - logs preserve original `file,line,(level),tag` strings; DB access is via ODBC stored procedures (`Db.cpp` / `CacheDB.cpp` here fit that pattern);
  - test discipline: offset ports, copied DB, oracle differential tests, normalized log diffs.
- These match what the runtime evidence shows for CacheDaemon: same version family `0.0.210.x`, same DLL set, same ODBC/stored-procedure pattern, same log line grammar, `publisher=garena`, world id 7801.

---

## 8. Conclusions — what the live daemon does

1. **Identity:** Blade & Soul Cache Daemon v0.0.210.828 (NCSOFT), Garena publisher code 7, world cluster/world id 7801, single world.
2. **Listeners:** TCP 20201 (game cache API, 17–19 live GameDaemon sessions) and TCP 20202 (economy API, one CacheGate session). No UDP.
3. **Outbound:** persistent ODBC/SQL connection to local `WIN-TCL813L8OKK\SQLEXPRESS` DB `BlGame01` via legacy `{SQL Server}` driver; periodic failed alert sends to `127.0.0.1:21102` (no listener — shared with other daemons).
4. **Function:** in-memory cache of player characters backing GameDaemon — load/unload character, 23 typed child collections (inventory/properties/quests/skills/etc.), guild lists, raid dungeon lists, faction statistics, craft/warehouse recovery, season-contents (combat/time-attack/ranking/guild-ranking) records, ranking/achievement/duel-bot reward retries, post-capacity checks, pawn operations.
5. **Consistency model:** async write-behind with dequeue/DB/callback delay instrumentation; stored procedures invoked through `Db.cpp:186 SQLExecute` and `CacheDB::*` methods with `dbRetValue` checks; startup `RepairPropertyTransactionJob`.
6. **Protocol:** two custom binary channels — game (`cache-game-packet-version:109`) and economy relay (`cache-gate-packet-version:4`, `economy-common-packet-version:10`, relay commands 1031/1032, one-minute keepalive). Handshake exchanges include publisher/ip/port/world id.
7. **Health:** current session clean (no errors); historical issues: transient ODBC network failures on stored procedure, duplicate economy channel, all-game-session-closed events, thread-frozen watchdog warnings. Full minidumps configured (`dump-type=2`) but none exist for this daemon.

---

## Appendix A — commands used (all read-only)

```
New-Item -ItemType Directory -Force -Path C:\serverside_re\cache\analysis
Get-Process -Id 1972 | Format-List ...; Get-Process -Id 1972 | Select -ExpandProperty Modules
Get-NetTCPConnection -OwningProcess 1972; Get-NetUDPEndpoint -OwningProcess 1972; netstat -ano | Select-String 1972
Get-NetTCPConnection -LocalPort <port>  (remote PID correlation)
Get-ChildItem D:\log\CacheDaemon01 -Recurse; Get-Content <log> -TotalCount 120 / -Tail 30
Get-Content D:\Service\CacheDaemon01\bin\cached.config.xml
Get-Content D:\service\DBConfig\Cached.cfg   (password redacted in this report)
Get-Content C:\serverside_re\SUGGESTIONS.md; Get-Content C:\serverside_re\achievement\suggestions.md
(Get-Item ...CacheDaemon.exe).VersionInfo
Select-String over all logs for: procedure, ODBC, error, failed to, CacheSyncDelay, sync delay, handle delay, config, version
```

## Appendix B — artifacts written

- `C:\serverside_re\cache\analysis\runtime_report.md` (this file)
- `C:\serverside_re\cache\analysis\raw_tcp_pid1972.txt` (first Get-NetTCPConnection snapshot)
- `C:\serverside_re\cache\analysis\raw_netstat_pid1972.txt` (first netstat snapshot)
