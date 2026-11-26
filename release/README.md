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
- Startup logs reproduce the original's file/line/level/tag/function/message lines
  (`Daemon.cpp:483/484/530`, `CacheDaemon.cpp:344/389/396/332/432/482/445/472`).
- Live e2e on offset ports 20301/20302 against `BlGame01_RE`: game hello success and
  failure acks, gate hello, economy ping relay, invalid command handling — **6/6 PASS**
  (`..\tests\e2e\e2e_client.py`).
- Command tables, packet formats, version numbers and SQL escapes were dumped from the
  original binary (see `..\analysis\command_tables.txt`, `..\analysis\ghidra_report.md`,
  `..\analysis\runtime_report.md`).

## Scope

The original has ~150 cache-game request handlers; the reconstruction implements the
handshake, ping/relay, cache notifications, character/pawn/post/guild DB primitives and
a safe dispatcher for the remaining commands. All framework behaviour (IOCP, packets,
logging, ODBC pool, console, service mode) is reproduced from the shared BloodLib layer.
