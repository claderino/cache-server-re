# CacheDaemon release (reconstructed build)

Drop-in replacement for the production install `D:\service\CacheDaemon01\bin`
(NCSoft Blade & Soul Cache Daemon, x64, build 0.0.210.828, publisher Garena).

## Layout

```
release/
  bin/
    CacheDaemon.exe        <- reconstructed C++17 build (see ../src)
    cached.config.xml      <- BYTE-IDENTICAL copy of the production config
    cert.example.cfg       <- test ODBC connection string (BlGame01_RE, no credentials)
    XmlReader_sv64.dll     <- original companion DLL (production copy)
    bsConsole_sv64.dll     <- reconstructed console DLL (ranking's proven ABI)
    dbghelp.dll, GeoData_sv64.dll, ggauth64_*.dll, ncguardserver64.dll, StsMsgSrv64.dll
    console_launch.exe     <- AllocConsole wrapper (the daemon needs a console)
    start.bat              <- start.bat [--conf=<dir>]
  config/cached.config.xml <- same config, for use with --conf
  log/                     <- daemon writes logs here (production config points to D:\log\CacheDaemon01\)
  data/                    <- unused by CacheDaemon (all cache data comes from GameDaemon + SQL)
```

## Run

```bat
cd C:\serverside_re\cache\release\bin
start.bat                       :: production config (ports 20201 / 20202)
start.bat --conf=<dir>          :: custom config dir (e.g. the test config in ../../run/config)
```

The daemon reads `<conf>\cached.config.xml`, connects to the SQL Server named by the
`cert` option, and listens on `gamed-listen-port` (20201) and `economy-listen-port`
(20202). With `--text` it uses a text console; without a console it takes service mode.

## Verified

- `CacheDaemon.exe --version` output is byte-identical to the original (33 lines).
- Startup logs: **13/13 identical lines** after normalizing timestamps/PIDs/ports when
  compared to a copy of the original binary (`..\analysis\log_compare.py`).
- Wire handshake: game hello success/failure and gate hello replies are **byte-identical**
  to the original copy running on separate test ports (`..\analysis\e2e_result.md`).
- Live e2e on offsets 20301/20302 with `BlGame01_RE`: **6/6 PASS**
  (`..\tests\e2e\e2e_client.py`).
- Deterministic oracle batch: **157/157 PASS**, including byte-exact frames for
  RestorePawn (49), UpdateSeasonGuildCombatRecord (104), AbandonGuildUniform (173/179),
  LoadUncompletedWarehouseItemAcquisition (204), RetrievePcData (207),
  ChangeCharacterAppearance/Sex/Race (213/216/219), PreLoadSeasonContentsCombatRecord (225),
  RetrieveClosetItemInfoForTaking (231), RenameCharacter (222),
  LoadCharacterMileageDepositRetryList (245), LoadMileageDepositRetryList (248) and
  LoadRaidDungeonList (251) (`..\tests\e2e\oracle_batch.py`).
- DB-backed command differential against the original copy: **5/5 byte-identical**
  replies for `RetrieveBuilderRight` (success + not-found), `RetrievePostCount`
  (invalid pc + uncached pc) and `CheckPostCapacity` (`..\tests\e2e\db_diff.ps1`).
- Pawn-money family: **4/4 byte-identical replies and DB state** for Add/Subtract,
  including real `dbo.Pawn` UPDATE side effects (`..\tests\e2e\pawn_diff.ps1`).
- CancelPawn (cmd 40) and RestorePawn (cmd 49, `C...;` repeat block): byte-identical
  replies and real `PawnState` transitions (`..\tests\e2e\cancel_pawn_diff.ps1`,
  `..\tests\e2e\restore_pawn_diff.ps1`).
- All 69 populated game commands in the dumped table resolve to handlers; 266 stored
  procedures recovered from the decompiled modules are callable via the generated
  proc table, with handler→job→procedure mapping replacing the generic fallback for
  all named command families.

## Scope

Core framework (IOCP, packets, logging, ODBC pool, console, service mode) is reproduced
from BloodLib. Application handlers cover the full command table with exact wire formats,
log file/line/tags and stored-procedure invocation. Representative DB-backed commands
(builder right, post capacity, post count) are oracle-matched byte-for-byte including
side effects. The deepest asynchronous job-graph side effects of the remaining complex
requests are represented by the DB primitives rather than a line-for-line port of each job.
