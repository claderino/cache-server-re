# CacheDaemon reconstruction — SUMMARY

## What the original is

`D:\service\CacheDaemon01\bin\CacheDaemon.exe` (NCSoft Blade & Soul, Garena `210GRN`
build, resource version 0.0.210.828, x64, VS2010 CRT) is the in-memory player/character
cache daemon. It listens on TCP 20201 (game cache API) and 20202 (economy relay),
talks to `BlGame01` on SQL Server through 285 stored procedures, and keeps character,
guild, post, pawn, season-contents, craft and warehouse state cached for GameDaemon.
Publisher code is 7 (`garena`), world cluster/world id 7801.

## How it was reverse engineered

1. Read-only `ReadProcessMemory` dump of the live process (PID 1972) rebuilt into
   `analysis/mem/CacheDaemon.mem.exe` — the on-disk `.text`/`.rdata` sections have raw
   size 0 (custom `.bns0/.bns1` packer).
2. Ghidra 12.2 headless decompilation of all 2,694 functions into
   `analysis/decomp/{app,daemon,net,cache,db,handler,framework}.c` (801 recovered names).
3. Command tables recovered directly from the dumped image:
   game table at RVA `0x197858` (commands 1..205), economy/gate table at `0x198f10`
   (commands 1..9); see `analysis/command_tables.txt` and `find_handlers_table.py`.
4. Runtime evidence: `analysis/runtime_report.md` (ports, logs, DB, publisher, world id).
   Exact version table captured by running a *copy* of the original with `--version`
   (`analysis/orig/version_stdout.txt`); production install was never run or modified.
5. Reused the proven BloodLib framework and the XmlReader/bsConsole DLL projects from
   the already-reconstructed `ranking` / `achievement` siblings.

## Reconstruction layout (`C:\serverside_re\cache`)

- `src/BloodLib` — IOCP network, packets, logging, threads/timers, config, ODBC glue.
- `src/Cache` — daemon lifecycle/CLI, config, CacheDB (ODBC pool + procs),
  packet/session handlers with the original command tables and log strings, glue.
- `src/DataReader` — shared data readers (unused by CacheDaemon but kept for parity).
- `build.bat`, `XmlReader_sv64/`, `bsConsole_sv64/` — MSVC 14.44 `/MT /O2 /std:c++17`.
- `release/` — ready-to-run folder with the reconstructed exe, byte-identical config,
  companion DLLs, test cert template and launcher.

Run: `build\CacheDaemon.exe [--text] [--conf=<dir>]`; `--version` prints the component table.

## Verification

- `--version`: byte-identical to the original (33 lines, 0 differences).
- Startup log lines match the original's file, line, level, tag, function and text.
- E2E on test ports 20301/20302 with `BlGame01_RE`: 8/8 PASS.
- Oracle differential on a copy of the original binary (20401/20402): hello/gate replies
  byte-identical; startup logs 13/13 identical after normalization; all handshake
  handler log lines present verbatim.
- All 69 populated game commands resolve to handlers; 248 stored procedures extracted
  from `db.c` are in the generated proc table (see `analysis/e2e_result.md`).
  Production ports and DB were never touched.

## Safety

`D:\service` was read-only throughout; the live production PID 1972 was left running.
Tests used offset ports and a restored copy `BlGame01_RE`. No credentials appear in
this repository (the production cert file is referenced by path only).
