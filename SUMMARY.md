# SUMMARY — CacheDaemon reconstruction

## What the original is

`D:\service\CacheDaemon01\bin\CacheDaemon.exe` (Blade & Soul Cache Daemon,
service 0.0.210.828 / publisher Garena) is the DB-backed cache server for the
game daemons. A private copy under `analysis/orig/` is the behavioural oracle.

The shipped `release/bin/cached.config.xml` is byte-identical to production
(SHA256 `6F5ABD12AF90CB3ADAA9FCADBC301F867EE8CF24A82B07E91E3D97FA20F73C73`)
and points at the production ports/DB, so the release is self-locating in the
production layout. Test instances use offsets 20301/20302 and the private
`BlGame01_RE` database; production PID 1972 and ports 20201/20202 are never touched.

## How it was reverse engineered

1. Read-only Ghidra decomps in `analysis/decomp/{handler,framework,db,unknown}.c`
   are the source of truth for wire formats, log file/line/level/tag, reason
   codes and stored-procedure binding order.
2. The packed image was snapshotted read-only (`analysis/mem/image.raw`) to
   recover literal format strings (e.g. `hqiq`, `hqqhhQhhcccc…`) and the
   65536-entry game handler table (raw u16 index, no upper-bound check).
3. Raw wire + normalized log + DB-state differentials against the private
   original on 20401/20402, restoring `BlGame01_RE` between runs for any
   DB-mutating case. See `analysis/verification.md` for the matrix.

## Implementation

```
src/BloodLib/          IOCP, packets, logging, ODBC, console (reused from siblings)
src/Cache/
  CacheSessionHandler.cpp    exact overrides installed in g_gameHandlers[cmd]
  CacheGeneratedHandlers.cpp  generated fallbacks (1..200, every 3rd cmd)
  CacheReplyAssembly.cpp     cmd25 DB-driven composition + 5-frame fragmentation
  CacheProcTable.cpp         266 ODBC {?=CALL …} strings
release/bin/           CacheDaemon.exe + byte-identical config + original DLLs
```

## Build & run

```
cd C:\serverside_re\cache && .\build.bat        -> build\CacheDaemon.exe
release\bin\start.bat [ --conf=<dir> ]          -> production or private config
release\bin\CacheDaemon.exe --version            -> exact 33-line table
```

## Verification (evidence, not claims)

* `--version`: byte-identical (33 lines).
* Deterministic oracle batch: **155/155 PASS** (`tests/e2e/oracle_batch.py`).
* LoadCharacter (cmd 25): **19,030 B, md5 `353ebe7886fd55ecc1f0108870b249ff`**.
* E2E: **6/6 PASS**; `release/bin/CacheDaemon.exe` SHA256 equals `build/`.
* DB-state parity with a restore between daemons: pawn, uniform, mileage,
  raid-dungeon and duel-bot-score handlers (`analysis/cmp*.py`).
* Controlled DB mutation proves many cmd25 fields track live data, including
  QuestProperty mission fields 1..5 after correcting `kFields_Quest`.

## Scope decisions (observable equivalence)

The criterion used here and in the sibling reconstructions is **observable**
equivalence: CLI, startup/wire/log behaviour and DB side effects that the
original actually exposes. Byte-verified items are listed in
`analysis/verification.md`. Best-effort items, unported procedures and
nondeterministic fields are listed in `TODO.md`; they are not presented as
verified parity.

`D:\service` was read-only. Only private test daemons were started/stopped,
identified by path; production PID 1972 was never touched.
