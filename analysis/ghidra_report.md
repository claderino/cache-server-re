# CacheDaemon — Ghidra headless decompilation report

Input: `C:\serverside_re\cache\analysis\mem\CacheDaemon.mem.exe` (memory-dump-reconstructed PE,
image base `0x7ff674080000`, 6.7 MB, 9 sections; `.text` RVA `0x1000`, `.rdata` RVA `0xdc000`).
Ghidra 12.2 PUBLIC + JDK 25 (both under `C:\serverside_re\_tools\`). All output is inside
`C:\serverside_re\cache\analysis\`. `D:\service\` was never touched.

## 1. Setup / how to re-run

Files created (adapted from the `achievement`/`ranking` workflow):

| file | purpose |
|---|---|
| `run_ghidra.ps1` | wrapper for `analyzeHeadless.bat` with `-max-cpu 8` |
| `ghidra\ApplyNames.java` | applies `rva \t module \t name` rows; now tolerates a missing/empty TSV |
| `ghidra\ExportDecomp.java` | decompiles every function; tolerates missing TSV/prototypes; writes `functions_discovered.tsv`, seeds `functions.tsv`, groups by module |
| `ghidra\DumpImports.java` | copied diagnostic (unused) |
| `functions.tsv` | 2,694 rows, 801 recovered names (curated) |
| `functions_discovered.tsv` | pristine Ghidra-generated table (2,693 rows) |
| `prototypes.txt` | empty placeholder (no prototypes needed) |
| `name_from_strings.py` | rebuilds names from `L"Class::Method"` literals in the decompiled C |
| `showfn.py`, `findxref.py`, `logfmt.py` | inspection tools (below) |
| `ghidra_run1.log` … `run5.log` | full-run and re-export logs |

```powershell
# full import + analyze + decompile (first run, ~minutes)
powershell -NoProfile -ExecutionPolicy Bypass -File C:\serverside_re\cache\analysis\run_ghidra.ps1
# re-run names/export only against the existing Ghidra project (seconds/minutes)
powershell -NoProfile -ExecutionPolicy Bypass -File C:\serverside_re\cache\analysis\run_ghidra.ps1 -Export
# from scratch again
powershell -NoProfile -ExecutionPolicy Bypass -File C:\serverside_re\cache\analysis\run_ghidra.ps1 -Reanalyze
```

Inspect the result:

```bat
python C:\serverside_re\cache\analysis\showfn.py 1A0E0        :: by RVA (hex)
python C:\serverside_re\cache\analysis\showfn.py CacheSync    :: by name substring
python C:\serverside_re\cache\analysis\showfn.py -l 50        :: list functions
python C:\serverside_re\cache\analysis\showfn.py -f usp_      :: find in decompiled bodies
python C:\serverside_re\cache\analysis\findxref.py "gamed-listen-port"
python C:\serverside_re\cache\analysis\logfmt.py "CacheSyncDelayLog"
```

`showfn.py` reads every `decomp\*.c`, resolves the `// ===== sub_XXXXX  name  size=N =====`
headers, and prints the complete C body of the matching function(s). `findxref.py` prints
RVA / function / source line for any regex hit in the decompiled C. `logfmt.py` extracts
`(file, line, format string)` triples. To rename/regroup: edit `functions.tsv`, then
`run_ghidra.ps1 -Export`.

## 2. Results summary

* **2,694 functions**, 2,693 decompiled successfully, 1 failure
  (`sub_30C61C`, RVA `0x30c61c`, a 1-byte artifact in the packed `.bns1` region).
* 8 module files in `decomp\`: `unknown.c` 1877, `framework.c` 403, `db.c` 246,
  `handler.c` 114, `app.c` 31, `net.c` 11, `daemon.c` 9, `cache.c` 3.
  `unknown.c` is mostly junk functions Ghidra created inside the still-packed
  `.bns0/.bns1` sections; the real application code is at RVA `< 0xdc000`.
* **801 functions named automatically** from `L"Class::Method"` literals (Ghidra names
  sanitized: `CacheDaemon::initNetwork` → `CacheDaemon__initNetwork`). 285 distinct
  `dbo.usp_*` stored-procedure calls are embedded in the binary.
* The PE entry point from the headers is `0x3aff5e` (packed stub, random bytes), **not**
  the program's `main`. `__tmainCRTStartup` is at RVA `0xd7d70`, `main` at `0x18af0`.

## 3. Version table / component versions

| item | value | evidence |
|---|---|---|
| daemon version used in log/CLI | **0.0.210.359** | literal in `Daemon_Main` `0xbccc0` and `Config_LoadXml` `0xc2080` |
| PE version resource (`0x667000`) | **0, 0, 210, 828** / FileDescription `Blade & Soul Cache Daemon`, InternalName `CacheDaemon`, Company `NCSOFT` | strings at `0x6671ca`, `0x6671e4`, `0x667190`, `0x667224` |
| build tree | `e:\dailybuild01\cachedaemon-garena-0.0.210\depot\branch\210grn\program\server\...` | many `__FILE__` literals; Garena / 210GRN branch |
| required XmlReader interface | **L"13"** at `0xfabe0` (`DAT_7ff67417abe0`) | `wcscmp(&DAT_7ff67417abe0, GetInterfaceVersion())` in `Config_LoadXml` |
| protocol handshake versions | `cache-game-packet-version`, `cache-gate-packet-version`, `economy-common-packet-version` (values fromHello packets, checked against local version) | `0x107ff0`, `0x120160` |

`Daemon_Main` (`0xbccc0`), `--version` branch:

```c
uVar5 = (**(code **)(*DAT_7ff674220a18 + 0x18))();       // daemon name from vtable
(*(code *)0x76125454)(&DAT_7ff6741f30a8 /* "%s\n" */, uVar5);
local_278 = L"0.0.210.359";
(*(code *)0x76125454)(L"%s %s %s / PlatformBinary server %s\n",
                      uVar5, L"service", plVar1 /* vtable+0xb */);
```

`Config_LoadXml` (`0xc2080`), XmlReader version checking and log:

```c
pcVar6 = (code *)(*(code *)0x7ffddb813d20)(lVar5,"GetInterfaceVersion");
uVar9  = (*pcVar6)();
iVar4  = (*(code *)0x7614bcfc)(&DAT_7ff67417abe0,uVar9);   // wcscmp(L"13", loaded)
...
(**(code **)(lVar12 + 0x48))
  (plVar1,0,
   L"[config], xml reader check version failed, file: %s, required: %s, loaded: %s, platform binary:%d",
   L"XmlReader_sv64.dll");
```

## 4. `main()` control flow

`main` = **0x18af0** (called by `__tmainCRTStartup` at `0xd7d70`):

```c
undefined8 main(undefined4 param_1, undefined8 param_2) {
  local_8d8 = 0xfffffffffffffffe;                 // -1
  local_18  = DAT_7ff674217020 ^ (ulonglong)auStack_8f8;  // stack cookie
  FUN_7ff674098b70(local_8c8);                    // CRT/program init
  FUN_7ff67413ccc0(param_1, param_2);             // Daemon_Main
  FUN_7ff674098c80(local_8c8);                    // cleanup
  return 0;
}
```

`Daemon_Main` = **0xbccc0**: memory-manager setup (sections 0 and 2), daemon-object
assert, then:

1. scan args for `--version` → print versions and `exit(0)`;
2. `GetModuleFileNameW` + `GetCurrentDirectoryW`, set config dir (`Daemon_Main` +0x5e);
3. `GetConsoleWindow` → run mode `0` text / `2` window (default `2` if no console);
4. loop over remaining args: `--help` → `Daemon_Usage` (`0xbca60`), `--text`, `--window`,
   `--install` → `Service_Install` (`0xcada0`), `--uninstall` → `0xcb4c0`,
   `--conf=<dir>` (length `DAT_7ff674219110` = 6) → set config dir;
5. `Daemon_Start(uVar5, runMode != 0)` (`0xbd710`).

`Daemon_Start` = **0xbd710**: sets daemon state 3, logs
`[%s], starting, daemon: %s, version: %s` (`source\Daemon.cpp:0x1e3`), logs network
configuration (`source\Daemon.cpp:0x1e4`), calls `initLog` (`0x18fd0`) and
`Config_LoadXml`; then (source lines in parentheses):

* `0x1ee` (494) `initialize error, daemon` on failure of vtable+0x50;
* `0x1f9` (505) allocates a 0x78-byte perf object with `4000`-ms tick;
* `0x1fe` (510) allocates 0x50-byte timer object (1000/10000);
* `0x203` (515) `network initialize error, daemon`;
* `0x20a` (522) `onStart fail, daemon` → return 0;
* `0x212` (530) `start, daemon: %s, version: %s, loading time: %I64d`;
* `0x21a` (538) `stop, daemon` → main loop (`0x13e920` or `0x13e7d0`), then
  `stopping`/`stopped` logs (`0x21a`, `0x22b`); releases perf/timer objects and returns 1.

## 5. Config parsing

`Config_LoadXml` = **0xc2080** (`app.c`):

```c
iVar4 = (*(code *)0x7ffddc88da00)(L"cached.config.xml");   // file exists?
if ((iVar4 == 0) || (*(short *)(lVar5 + 0x2f0) == 0))
  FUN_7ff674142700(local_658, L"cached.config.xml");
else
  FUN_7ff674142700(local_658, L"%s\\%s", lVar5 + 0x2f0, L"cached.config.xml");
...
lVar5 = LoadLibraryW(L"XmlReader_sv64.dll");
GetInterfaceVersion / CreateXmlReader / DestroyXmlReader / CreateXmlConfigReader /
EncodeToConfigPacket / DecodeFromConfigPacket resolved with GetProcAddress.
cVar3 = (**(code **)(*plVar11 + 8))(plVar11, &DAT_7ff674219be0 /* RVA 0x199be0 */,
                                    0x18 /* 24 definitions */, Config_VisitDefinitions);
lVar12 = (**(code **)(*plVar11 + 0x28))(plVar11, local_658, param_1, 0);  // parse file
```

The 24-entry definition table at **RVA `0x199be0`** maps XML keys to config-struct offsets
(the struct lives at `Cache + 0x728` in the daemon object):

| config key (RVA of literal) | section | struct offset | default | description |
|---|---|---:|---:|---|
| `root-path` (`0x1076a8`) | path | 0x00 | – | full root path |
| `log-path` (`0x107690`) | path | – | – | full log path |
| `cert` (`0x107680`) | path | – | – | certification file path |
| `worker-thread` (`0x107660`) | system | 0x18 | 1 | 0 = system recommended |
| `dump-type` (`0x107648`) | system | – | 2 | 0 none, 1 minimal (default), 2 full |
| `publisher` (`0x107630`) | system | 0x20 | `default` | default/tencent/innova/ncjapan/sea/nctaiwan/ncwest/garena |
| **`gamed-listen-port`** (`0x107608`) | network | **0x28** | **20202** (0x4eea) | game daemon listen port |
| **`economy-listen-port`** (`0x1075e0`) | network | **0x2c** | **20202** (0x4eea) | economy listen port |
| `alert-send-address` (`0x1075b8`) | network | 0x30 | – | ip:port |
| `max-post-count` (`0x107598`) | world | 0x38 | 20 | max post count |
| `print-cache-sync-delay-log` (`0x107560`) | debug | 0x3c | 0 | `[CacheSyncDelayLog]` |
| `total-sync-delay-check-time` (`0x107528`) | debug | 0x40 | 3000 ms | `[CacheSyncDelayLog]` |
| `dequeue-delay-check-time` (`0x1074f0`) | debug | 0x44 | 1000 ms | `[CacheSyncDelayLog]` |
| `db-sync-delay-check-time` (`0x1074b8`) | debug | 0x48 | 1000 ms | `[CacheSyncDelayLog]` |
| `callback-delay-check-time` (`0x107480`) | debug | 0x4c | 1000 ms | `[CacheSyncDelayLog]` |
| `print-sync-packet-receipt-log` (`0x107440`) | debug | 0x50 | 1 | – |
| `print-packet-handle-delay-log` (`0x107400`) | debug | 0x51 | 0 | `[PacketHandleDelayLog]` |
| `packet-handle-delay-check-time` | debug | 0x54 | 1000 ms | `[PacketHandleDelayLog]` |

`Config_VisitDefinitions` = **0xc2450** (created from the callback label) just forwards to
the memory manager: `(vtable+0x18)(..., L"source\\DaemonConfig.cpp", 0x6e)`.

`CacheDaemon::initialize` = **0x19150** calls `FUN_7ff674142470` (finalize config),
`CacheDaemon::checkPublisher` (`0x19e00`), `FUN_7ff674099ec0`, then a long list of
subsystem initializers, and logs `[%s], %s; daemon initialization success` at
`CacheDaemon.cpp:332`.

## 6. Network channels / listeners (ports from config)

`CacheDaemon::initNetwork` = **0x1a0e0** (`daemon.c`):

```c
cVar2 = FUN_7ff67413ffc0(*(undefined4 *)(*(longlong *)(param_1 + 0x728) + 0x18));
if (!cVar2) FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x194,
                             L"[%s], %s; failed to initialize network.", ...);
...
// gamed channel (portId 1) reads config +0x28  == gamed-listen-port
cVar2 = FUN_7ff6741403f0(1, *(ushort *)(*(longlong *)(param_1 + 0x728) + 0x28),
                         lVar1 /*gamed channel*/, &local_res8, 1, 1);
uVar4 = *(ushort *)(*(longlong *)(param_1 + 0x728) + 0x28);
if (!cVar2) FUN_7ff674131d20(0,L"CacheDaemon.cpp",0x1ac,
  L"[%s], %s; failed to open gamed communication port, portId:%u, portNumber:%u",...);
FUN_7ff674131d20(3,L"CacheDaemon.cpp",0x1b0,
  L"[%s], %s; opened gamed port successfully, portId:%u, portNumber:%u",...);
...
// economy listener (portId 2) reads config +0x2c == economy-listen-port
cVar2 = FUN_7ff6741403f0(2, *(ushort *)(*(longlong *)(param_1 + 0x728) + 0x2c),
                         puVar3 /*economy handler*/, &local_res8, ...);
FUN_7ff674131d20(3,L"CacheDaemon.cpp",0x1bd,
                 L"[%s], %s; network initialization success",...);
```

* `Network_OpenPort` = **0xc03f0** (`app.c`), signature `(portId, portNumber, handler, ...)`.
* `CacheDaemon::openListenPort` = **0x1a5b0** reopens economy port 2 via
  `Network_ReopenPort` (`0xc0670`), reading the same `+0x2c` config field; logs
  `CacheDaemon.cpp:0x1df` / `0x1e2` (failure/success).
* `CacheDaemon::initChannelManager` = **0x1a410**, `onStart` = **0x1a540**,
  `shutdown` = **0x1a640**.
* Economy side: `EconomyChannelManager__initChannelManager` **0x6aeb0**,
  `GetEconomyChannel` **0x6b040**, `AddEconomyChannel` **0x6b2b0**,
  `RemoveEconomyChannel` **0x6b520**; `EconomySessionHandler__OnAccept` **0x6b7f0**,
  `OnConnect` **0x6b850**, `OnClose` **0x6b8b0**, `PacketHandler` **0x6ba00**.
  `GamedChannel__PacketHandler` **0x709c0**, `GamedChannel__onCloseAll` **0x70c50**.
* `bsConsole_sv64.dll` is also loaded (console/service control channel).

## 7. Packet command dispatch tables

**Game channel** (`GamedChannel__PacketHandler`, 0x709c0): table of 144 pointer slots at
**RVA `0x197850`** (`DAT_7ff674217850`), **50 populated**, commands 1..143:

```c
short cmd = *(short *)(packet + 2);
if (*(code **)(&DAT_7ff674217850 + cmd * 8) == (code *)0x0) { ... "invalid command" ... }
else if (!config[0x51]) {                        // print-packet-handle-delay-log
  cVar3 = (**(code **)(&DAT_7ff674217850 + cmd * 8))(session, packet);
} else {
  t0 = QueryPerformanceCounter(); ... handler ... t1 = QueryPerformanceCounter();
  if (config[0x54] < elapsed) Log(1,L"GamedChannel.cpp",0x7b,
      L"[PacketHandleDelayLog], cache game packet handle delay, command:%d, delayTime:%I64d",cmd,elapsed);
}
```

Selected game commands (RVA → handler, inferred names in brackets):

| cmd | RVA | handler |
|---:|---:|---|
| 1 | `0x4c530` | `HandleCacheGame_HelloReq` |
| 4 | `0x4caa0` | `HandleCacheGame_InitializeSeasonContentsScheduleReq` |
| 7 | `0x4ccc0` | `RetrieveFactionStatisticsJob::ComposeResponsePacket` |
| 10 | `0x4d0e0` | `HandleCacheGame_UpdateCacheNotify` |
| 11 | `0x4d4d0` | `HandleCacheGame_DeleteCacheNotify` |
| 12 | `0x4d820` | `HandleCacheGame_InsertCacheReq` |
| 15 | `0x4dbb0` | `HandleCacheGame_UnloadCacheNotify` |
| 16 | `0x4df00` | `HandleCacheGame_CreateCharacterReq` |
| 25 | `0x4ffd0` | `HandleCacheGame_LoadCharacterReq` |
| 37 | `0x51590` | `[RegisterPawnReq]` (calls `CacheDB::RegisterPawn`) |
| 68 | `0x55530` | `HandleCacheGame_DetachPostAttachmentReq` |
| 71 | `0x55cb0` | `[ReportPostDetachmentResultReq]` |
| 80 | `0x578e0` | `HandleCacheGame_ReadPostReq` |
| 122 | `0x5a310` | `[LeaveGuildReq]` |
| 128 | `0x5a9e0` | `[UpdateGuildLevelReq]` |
| 143 | `0x5c230` | `[DepositInGuildBankByManagerReq]` |

**Economy / cache-gate channel** (`EconomySessionHandler__PacketHandler`, 0x6ba00):
table of 10 slots at **RVA `0x198f10`** (`DAT_7ff674218f10`), commands 1..9;
slot 0 is reserved for the unauthenticated hello (`DAT_7ff674218f18` = cmd 1 →
`0x6c560`):

| cmd | RVA | handler |
|---:|---:|---|
| 1 | `0x6c560` | `HandleCacheGateHello` |
| 2 | `0x6ca30` | `HandleCacheGateHelloOk` |
| 3 | `0x6ca80` | `HandleCacheGateHelloFail` |
| 4 | `0x6cad0` | `HandleCacheGateRelay` |
| 5 | `0x6d190` | `HandleCacheGateFragmentRelay` |
| 9 | `0x6cd90` | `HandleCacheGateRelayFail` |

Slots 6–8 point to the common stub `0xb7680`. The hello handler checks
`cache-gate-packet-version`/`economy-common-packet-version`/`wid`
(`EconomySessionHandler.cpp:55` decomposed, `:61` invalid parameter; strings at
`0x120160`–`0x120300`), and `CacheGame_HelloReq` uses separate
`cache-game-packet-version` (`0x107ff0`–`0x1082c0`, `CachePacketHandler.cpp:73`).
Hello/ping/remove-post economy handlers: `0x6d290`, `0x6d2e0`, `0x6d7a0`,
`0x6e4b0` (`CheckPostCapacity`), `0x6ea60` (`DeliverPost`).

## 8. Cache-specific functions and names

Core cache engine (`CacheMain.cpp`, `CacheObject.cpp`, `CacheCallback.cpp`) — RVAs:

| RVA | name / role |
|---:|---|
| `0x18f60` | `CacheDaemon::FailedEventObjectHandler` |
| `0x18fd0` | `CacheDaemon::initLog` |
| `0x19150` | `CacheDaemon::initialize` |
| `0x19e00` / `0x19f90` | `CacheDaemon::checkPublisher` / `loadWorldConfig` |
| `0x1a0e0` / `0x1a410` / `0x1a540` / `0x1a5b0` / `0x1a640` | initNetwork / initChannelManager / onStart / openListenPort / shutdown |
| `0x1a710` | `CachedCooldownTimer::HandleEvent` |
| `0xa1b10` | load character into root cache (`CacheMain.cpp:89`) |
| `0xa1cd0` | find/unload root cache object (`CacheMain.cpp:121,134`) |
| `0xa2290`–`0xa2850` | not-found root-cache paths (`CacheMain.cpp:212..296`) |
| `0xa2b10` | add property transaction (`CacheMain.cpp:376..391`) |
| `0xa33c0` / `0xa29c0` | trade add-operation / trade failure |
| `0xa3d70` / `0xa3e10` / `0xa3f80` / `0xa4030` / `0xa4110` | remove root, trade takeout, worker set/finish/reset |
| **`0xa4740`** | insert-cache operation (`CacheMain.cpp:1163–1171`) |
| **`0xa4980`** | delete-cache operation (`CacheMain.cpp:1198–1206`) |
| **`0xa4bb0`** | update-cache / synchronous DB update (`CacheMain.cpp:1238–1259`) |
| `0xa4f30` | unload-cache operation (`CacheMain.cpp:1325`) |
| `0xa5710` / `0xa57d0` / `0xa5890` | `[CacheSyncDelayLog]` dequeue / db-sync / total-sync delay checks (`CacheMain.cpp:0x5e8`, `0x5f3`, …) |
| `0xa63b0`, `0xa6ea0`, `0xa7050`, `0xa7260`, `0xa7650`, `0xa7780` | `CacheObject` select/insert-child/delete-child/remove/add-property |
| `0xac8f0`, `0xae210`, `0xaed70` | `PcCache::FetchGameSyncPcData`, `loadChildren`, `loadNonPropertyData` |
| `0xad1a0` | `PcCache.cpp` children initialization (`CacheObject.cpp:390`) |
| `0x17450`, `0x17570`, `0x18040` | `InsertCacheCH::HandleFailureCallback`, `SelectPcCacheCH::Handle{Success,Failure}Callback` |
| `0x8d560`–`0x8de00` | `PropertyTransactionSync::Sync` / success / failure / rollback |
| `0x95..`, `0x9c..`, `0x9d..` | 20+ `*Sync::HandlePropertyTransactionSync{Success,Failure}` and `sendOk`/`sendFail` implementations |

Example (`0xa4740`, insert cache):

```c
FUN_7ff674125710(L"Insert", *(undefined8 *)(param_2 + 0x38), uVar2, cVar1, uVar3);
...
FUN_7ff674131d20(0,L"CacheMain.cpp",0x491,
  L"[cache], insert cache; failed to process cache operation, rootKey:0x%I64X, type:%d, key:0x%I64X, transactionType:%d, transactionId:0x%I64X, operationIndex:%d, undo:%d", ...);
```

**SQL / `usp_`**: 285 stored procedures, e.g. `CacheDB::RegisterPawn` (`0x1edd0`):

```c
pwVar4 = L"{?=CALL dbo.usp_RegisterPawn(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}";
```

`CacheDB` class has ~170 named methods (`CreateCharacter` `0x1b4e0`,
`DeleteCharacter` `0x1ba40`, `LoadPostList`, guild/craft/mileage/duel-bot/achievement
transaction methods). SQL is exercised through ODBC (`SQLSetEnvAttr`, `{?=CALL dbo.usp_*}`);
no direct `SELECT/INSERT` SQL literals were found — everything goes through stored procedures.

## 9. Log format strings with file/line numbers

Logging helper: `FUN_7ff674131d20(level, L"file", line, L"fmt", ...)`; levels observed
`0` error, `1` archive/info, `3` detailed. Common tags: `[cached]`, `[cache]`,
`[cache object]`, `[post]`, `[PacketHandleDelayLog]`, `[CacheSyncDelayLog]`. The log tag
(`cached`) and function name are passed as the first two `%s` arguments.

| file : line | function (RVA) | format string |
|---|---|---|
| `CacheDaemon.cpp:202` (0xca) | `CacheDaemon_initLog` `0x18fd0` | `[%s], %s; invalid configuration` |
| `CacheDaemon.cpp:404` (0x194) | `CacheDaemon__initNetwork` `0x1a0e0` | `[%s], %s; failed to initialize network.` |
| `CacheDaemon.cpp:421` (0x1a5) | `0x1a0e0` | `[%s], %s; failed to initialize gamed channel` |
| `CacheDaemon.cpp:428` (0x1ac) / `432` (0x1b0) | `0x1a0e0` | `failed to open gamed communication port, portId:%u, portNumber:%u` / `opened gamed port successfully …` |
| `CacheDaemon.cpp:440` (0x1b8) / `445` (0x1bd) | `0x1a0e0` | `failed to open economy listen port, portId:%u, postNumber:%u` / `network initialization success` |
| `CacheDaemon.cpp:479` (0x1df) / `482` (0x1e2) | `CacheDaemon__openListenPort` `0x1a5b0` | `failed to open economy port, portId:%u, portNumber:%u` / `opened economy port successfully …` |
| `source\Daemon.cpp:483` (0x1e3) | `Daemon_Start` `0xbd710` | `[%s], Starting, daemon: %s, version: %s, desc: %s` |
| `source\Daemon.cpp:494` (0x1ee) | `0xbd710` | `initialize error, daemon: %s` |
| `source\Daemon.cpp:515` (0x203) | `0xbd710` | `network initialize error, daemon: %s` |
| `source\Daemon.cpp:522` (0x20a) | `0xbd710` | `onStart fail, daemon: %s` |
| `source\Daemon.cpp:530` (0x212) | `0xbd710` | `start, daemon: %s, version: %s, loading time: %I64d` |
| `source\Daemon.cpp:538` (0x21a) | `0xbd710` | `stop, daemon: %s, version: %s` |
| `CacheMain.cpp:332` (0x14c) | `CacheDaemon__initialize` `0x19150` | `[%s], %s; daemon initialization success` |
| `CacheMain.cpp:376/383/391` | `0xa2b10` | `[cache], add property transaction failed; not found root cache object / null sync / invalid property type` |
| `CacheMain.cpp:1169/1171` | `0xa4740` | `[cache], insert cache; failed to process cache operation, rootKey:0x%I64X, type:%d, key:0x%I64X…` (success at `1163/1165`) |
| `CacheMain.cpp:1204/1206` | `0xa4980` | `[cache], delete cache; succeeded/failed to process cache operation…` (success at `1198/1200`) |
| `CacheMain.cpp:1257/1259` | `0xa4bb0` | `[cache], update cache; failed to process cache operation…` (sync-DB update success/failure at `1238/1243`) |
| `CacheMain.cpp:1325` (0x52d) | `0xa4f30` | `[cache], unload cache; not found cache object, rootKey:…` |
| `CacheMain.cpp:1512` (0x5e8) | `0xa5710` | `[CacheSyncDelayLog], %s; dequeue delay, delayTime:%I64d, pcId:0x%I64X, type:%d, key:0x%I64X` |
| `CacheMain.cpp:1523` (0x5f3) | `0xa57d0` | `[CacheSyncDelayLog], %s; db sync delay, delayTime:%I64d, …` |
| `CacheObject.cpp:385/390` (0x181/0x186) | `PcCache_cpp` `0xad1a0` | `[cache object], not initialized children / already set children, type:%d` |
| `CacheCallback.cpp:310` (0x136) | `0x18240` | `[%s], %s; succeeded to process insert cache operation, gameTid:0x%I64X, pcId:…` |
| `EconomySessionHandler.cpp:55` (0x37) | `HandleCacheGateHello` `0x6c560` | `[%s], %s; decomposed packet, cache-gate-packet-version:%d, economy-common-packet-version:%d, wid:%d` |
| `EconomyChannel.cpp:244` (0xf4) | `EconomySessionHandler__PacketHandler` `0x6ba00` | `[%s], %s; invalid packet; command is null, cmd:0x%p, sessionId:…` |
| `EconomyChannel.cpp:261` (0x105) | `0x6ba00` | `[%s], %s; invalid packet command of not authorized economy session, command:%d, …` |
| `EconomyChannel.cpp:286` (0x11e) | `0x6ba00` | `[%s], %s; invalid packet command of economy session, command:%d, wid:%d, …` |
| `EconomyChannel.cpp:277` (0x115) | `EconomySessionHandler__PacketHandler` `0x6ba00` | `[PacketHandleDelayLog], cache economy packet handle delay, command:%d, delayTime:%I64d` |
| `GamedChannel.cpp:123` (0x7b) | `GamedChannel__PacketHandler` `0x709c0` | `[PacketHandleDelayLog], cache game packet handle delay, command:%d, delayTime:%I64d` |
| `CachePacketHandler.cpp:2253` (0x8cd) | `0x55cb0` | `[%s], %s; sent report post detachment success ack, tid:0x%I64X, …` |
| `CacheTrade.cpp:47` / `170` / `193` | `0x6a4c0` / `0x6a7b0` / `0x6a890` | `== CRASH == [cache], trade unload/rollback/insert failed; invalid key, tid:…` |

Run `python logfmt.py` for the full set (1,261 `(file,line)` pairs); `python logfmt.py <regex>`
filters it. There is also an ASCII `LogWrite` variant
`FUN_7ff674131110(L"file", line, L"fmt", ...)` used for ASSERT/CRASH paths, e.g.
`source\Memory.cpp:57` `== CRASH == [memory], already initialized memory manager, section: %d`.

## 10. Caveats

* The reconstructed PE still contains packed `.bns0/.bns1` sections and a garbage header
  entry point (`0x3aff5e`); Ghidra created ~1,877 junk functions there (kept in
  `decomp/unknown.c`). All real code/strings are at RVA `< 0xdc000`; discovered globals
  are in `.data` (RVA `0x197000`–`0x1a1000`).
* Imports resolve to absolute VA stubs (`0x7612…`, `0x7ffddb…`) rather than symbol names;
  they were identified from sibling-module IAT work (e.g. `0x7614bcfc` = `wcscmp`,
  `0x7ffddb7f2b00` = `QueryPerformanceCounter`, `0x76125454` = `wprintf`).
* Names are recovered from `__FUNCTION__` string literals; a handful of dispatch entries
  whose name literals carry a leading `;` (e.g. `;HandleCacheGame_FinishTakeAchievementRewardReq`)
  remain `FUN_…`; they are marked `[inferred]` above.
