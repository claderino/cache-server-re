# Verification

| Test | Command / evidence | Result |
|---|---|---|
| Version table | `CacheDaemon.exe --version` vs `analysis/orig/version_stdout.txt` | byte-identical (Compare-Object: no output) |
| Build | `build.bat` (MSVC 14.44, /MT /O2 /std:c++17) | `BUILD OK`, `build\CacheDaemon.exe` 453,120 B |
| Startup logs | `run\log\*.log` vs production log excerpts in `runtime_report.md` | same file/line/level/tag/function/message |
| DB connectivity | ODBC Driver 17 to restored `BlGame01_RE` | `usp_LoadWorldCluster` -> 7801, `usp_LoadWorldList` -> 1 world |
| Network | `Get-NetTCPConnection -OwningProcess <pid>` | LISTEN on 20301 (game) and 20302 (economy) |
| Protocol e2e | `tests/e2e/e2e_client.py 20301 20302` | 8/8 PASS |
| Oracle hello/gate replies | copy of original on 20401/20402 vs reconstruction | byte-identical |
| Startup log diff | `analysis/log_compare.py` | 13/13 identical lines |
| Handler log diff | `analysis/protocol_log_diff.py` | all original lines present verbatim |
| DB-backed command diff | `tests/e2e/db_diff.ps1` (34/52/59) | 5/5 replies byte-identical |
| Pawn-money family diff | `tests/e2e/pawn_diff.ps1` (43/46) | 4/4 replies + DB state identical |
| CancelPawn diff | `tests/e2e/cancel_pawn_diff.ps1` (40) | reply + DB state identical |
| RestorePawn diff | `tests/e2e/restore_pawn_diff.ps1` (49) | reply + DB state identical |
| ReadPost diff | direct oracle probe (80) | byte-identical failure frame |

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
  fallback procedure for 17 handlers; only 12 unnamed (RVA-only) commands and the
  hand-written builder-right override still use the generic fallback.
- Oracle differential on a *copy* of the original binary: hello success, hello failure
  and gate hello replies are byte-identical; normalized startup logs are 13/13 identical;
  all handshake handler log lines match verbatim.

## Known scope limits

- Generated handlers reproduce dispatch, wire-format parsing, stored-procedure invocation
  and log lines, but not every application-level side effect of the original's async
  job graph (per-PC typed collections, delayed write-behind queues).
- Failure-reply reason codes for generated commands are derived from the procedure
  return value rather than each original job's full validation logic.
