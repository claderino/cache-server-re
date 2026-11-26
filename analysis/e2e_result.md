# E2E + differential result (2026-11-26, second pass)

## Protocol e2e against the reconstruction (ports 20301/20302, DB `BlGame01_RE`)

```
PASS game hello reply (2, b'y\x1e\x01\x00y\x1e')
PASS game hello success fields b'y\x1e\x01\x00y\x1e'
PASS game hello world list b'y\x1e\x01\x00y\x1e'
PASS game hello version mismatch ack (3, b'\x06\x00')
PASS valid command 59 processed (not invalid) (60, b'\x00...')
PASS game invalid command handled (no crash)
PASS gate hello reply (2, b'\x00\x00')
PASS economy ping relay reply (2, ...)
E2E RESULT: 8/8 PASS
```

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
