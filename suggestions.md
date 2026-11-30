# SUGGESTIONS — techniques that worked on CacheDaemon (applies to sibling NCSoft daemons)

Lessons from reconstructing `D:\service\CacheDaemon01\bin\CacheDaemon.exe`
(x64, packed `.bns0/.bns1`, Ghidra decomps, 266 stored procedures). Concrete
paths/ports are from this module; the techniques apply to any sibling in
`C:\serverside_re\<module>\` against `D:\service\<Module>\bin\`.

---

## 1. Safety and the oracle setup (do this first)

- `D:\service\` is **read-only**: read configs/binaries/logs freely; never run,
  stop, patch or overwrite anything there. The production daemon stays alive.
- Copy the original EXE + DLLs + config into `<module>\analysis\orig\` and run
  **that** as the oracle on offset ports. Here: original `20401/20402`,
  reconstruction `20301/20302`, production `20201/20202` untouched (PID 1972).
- Never write to a production DB. Restore a private copy:
  `BlGame01.bak` → `BlGame01_RE`, with a raw ODBC connection-string cert
  (no comments): `DRIVER={ODBC Driver 17 for SQL Server};SERVER=localhost\SQLEXPRESS;DATABASE=BlGame01_RE;Trusted_Connection=yes;`
- Treat `D:\service\DBConfig\*.cfg` as secret (`UID=sa;PWD=...`); don't print it.

## 2. Harness quirks that cost real time here

- **Kill test daemons by path, not name**:
  `Get-Process -Name CacheDaemon | ? { $_.Path -like 'C:\serverside_re\cache\*' } | Stop-Process -Force`.
  A name-only match kills production too. Kill before every rebuild or
  `build.bat` fails with LNK1104 (exe locked).
- **`subprocess.Popen` without a console makes the daemon take service mode and
  exit.** Use `Start-Process -WindowStyle Hidden -ArgumentList @('--text','--conf=<dir>')`.
  Add a 3–4 attempt connect retry loop: the port is not always bound after a
  fixed sleep, and one slow restore took 41 s.
- **One connection multiplexing many commands in a sweep is not trustworthy.**
  With 0.6 s timeouts, replies for no-reply commands misalign and produce
  phantom diffs. Any sweep diff must be confirmed with a direct one-shot
  `cmp_raw.py` probe before you change code. Several "gaps" here (cmds 37,
  210, 285) were pure sweep artifacts.
- The original closes its listener after one connection in many paths — start a
  fresh daemon for each suite; after ~70 sequential connections our own daemon
  also became unreliable.
- PowerShell here has no heredocs, no `&&`/`||`, no `sed`/`grep`; use
  `Select-String`, the grep tool, absolute paths, and `$env:PYTHONIOENCODING='utf-8'`.
  Use write/edit tools instead of shell redirection for source files.

## 3. Wire formats: recover the literal, don't guess

- Format chars (verified against the engine): `c Q` = **1 byte**, `h E U C u`
  = 2, `i d f` = 4, `q` = 8, `o` = 16, `s` = u16 char count + UTF-16,
  `b K` = u16 byte count + bytes, `C…;` = repeat block with a leading u16
  count. Getting `Q` wrong (thinking u64) silently misparses every field.
- When Ghidra shows `&DAT_7ff674179fdc`, read the literal from the read-only
  memory dump (`analysis/mem/image.raw`): file offset ≈ `address - ImageBase`
  (here subtract `0x7ff674000000 + 0x80000` after accounting for section RVA/
  file-offset skew). This is how we recovered `hqiq`, `hqi`, `hqqhhQhhcccc…`.
  Don't infer a format from a working-looking payload — several of ours were
  off by one field until we read the literal.
- Keep payload builders as functions in `tests/e2e/oracle_batch.py` and store
  the expected **full frame hex including the 2-byte length**. Reproducible
  expected frames beat ad-hoc probe notes.
- For raw replies use a `PacketBuffer` with
  `buf->size = body.size() + 2` (the size word counts itself); forgetting the
  `+2` silently truncates two bytes (bit us on cmd 225).

## 4. Logs are the fastest oracle

- Preserve the **original** file name, line number, level, tag and message
  verbatim — including typos (`laeve craft union`, `sent join craft union ok
  ack` inside `LeaveCraftUnion`, `recoord`). "Fixing" them creates diffs.
- Decomp prints line numbers in hex (`0x18a8`) but log files print decimal
  (6312). **Read the decimal value from the captured original log** when
  writing `LogLine(...)` instead of transcribing the hex constant — I repeatedly
  introduced off-by-8 line numbers with the latter.
- Normalize only timestamp / PID / test ports / pointers, then diff
  record-by-record. `analysis/logcheck.py` (needle-filtered) and
  `analysis/reqlog.py` (all lines after a request) were the two workhorses;
  `analysis/best_effort_probe.py` captures reply + all handler/job records for
  one command in one shot.
- The engine emits its own lines before job lines: `PacketBuffer.cpp:0x19d
  Decompose overflow.`, `...:0x116 length overflow`, `Packet.cpp:0x1c5
  pdr->offset ...`, `PacketUtil.cpp:0x108 invalid buffer size`. Reproduce them;
  they often explain an otherwise mysterious diff.

## 5. Stored procedures (the biggest source of silent wrongness)

- Export the actual definition read-only:
  `SELECT OBJECT_DEFINITION(OBJECT_ID('dbo.usp_X'))` via `sqlcmd -y 0`. The
  validation order, `@ERR_*` constants and OUTPUT params are authoritative
  there, not in the decomp.
- The `{?=CALL dbo.usp_X(?,?)}` string in `CacheProcTable.cpp` counts the
  return value as a placeholder: `?=CALL proc(?,?)` = **3** params. Bind
  exactly that many. A mismatch gives `07002 COUNT field incorrect` at
  `SQLExecute`, not at prepare.
- **Every `SQLBindParameter` needs its own `SQLLEN` indicator**. Reusing a
  loop-local `long long value` gives all arguments the same address and binds
  them to the final value (this corrupted cmd 104/204 DB state); sizing
  `ind[2]` for a third param corrupts memory (07002 on cmd 309).
- Mid-signature OUTPUT params break a generic wrapper — special-case the
  method (`CacheDB_CallProcGeneric` only handles trailing outputs). See also
  `C:\serverside_re\marketdealer\SUGGESTIONS.md` §3.4.
- Read the wrapper's locals: decomp often binds a **constant** not visible in
  the caller's signature (`TransactionType = 0x14` in the craft recovery
  wrappers). Missing it produces a proc error that looks like a logic bug.
- **Restore `BlGame01_RE` between original and ours for every DB-mutating
  probe**, otherwise the second daemon sees the first one's writes and you
  chase phantom reason codes. Use:
  `ALTER DATABASE ... SET SINGLE_USER WITH ROLLBACK IMMEDIATE;` → `RESTORE ... WITH REPLACE` → `SET MULTI_USER` → re-seed.

## 6. Reading the original's intent

- Failure reasons are **per-job constants** from each `verifyParameter`
  (e.g. 0x83, 0xc3, 0xd2, 4, 0x16). Extract them from decomp; never guess "2".
- Shared `verifyParameter` across a command family is a force multiplier:
  all Tencent handlers here fail with reason 2 under `publisher=garena`, which
  let one pattern implement eight commands.
- **Don't fix apparent bugs in the original**: cmd 342 sends a failure ack
  *followed by* a success ack on verify/DB failure; cmd 257's success ack ends
  in an uninitialised qword (varies per run). Reproduce the deterministic part
  and document the rest.
- For GETDATE/timestamp-carrying replies, byte-exact reply parity is
  impossible; verify logs + DB state and mask the dynamic field.
- For a large DB-composed reply (cmd 25), do **single-column controlled
  mutation**: change one DB value, capture both streams, diff. If both change
  the same bytes, the field is genuinely DB-driven. This found the wrong
  generated offsets for QuestProperty mission fields 3–5 (`analysis/lc_mutate.py`).

## 7. Scope discipline (copy the siblings)

- Siblings use **observable equivalence**, not full internal simulation:
  `game/SUMMARY.md`, `infogate/TODO.md`, `arenalobby/SUGGESTIONS.md`. Keep
  byte-verified and best-effort explicitly separated in `verification.md` and
  `TODO.md`; never present a guessed success reply as verified parity.
- When a handler's full job body is unreachable (e.g. publisher guard) or
  needs an external API, implement the observed failure/decompile path as
  **best-effort**, add oracle cases for it, and write the limitation down.
- Verify *before* committing: oracle batch, loadchar/large-reply hash, e2e,
  `--version` (free exact oracle), `build\exe` SHA == `release\bin\exe` SHA.
  Update `analysis/verification.md`, `SUMMARY.md`, `TODO.md` and the release
  README counts, then commit/push one descriptive increment.

## 8. Next tool if you get stuck

Siblings rebuild the unpacked image as an **oracle DLL at the original RVAs**
(`marketreader/analysis/rebuild_pe.py`, `ranking/SUMMARY.md`) and call original
functions directly by RVA — ideal when a format or composition routine stays
ambiguous after decomp + black-box probing. Cache has the read-only dump
(`analysis/mem/image.raw`) but no oracle DLL yet; that is the natural next
productivity step if field layouts block you.

See also the shared playbook `C:\serverside_re\SUGGESTIONS.md` and
`C:\serverside_re\marketdealer\SUGGESTIONS.md`.
