# Verification

| Test | Command / evidence | Result |
|---|---|---|
| Version table | `CacheDaemon.exe --version` vs `analysis/orig/version_stdout.txt` | byte-identical (Compare-Object: no output) |
| Build | `build.bat` (MSVC 14.44, /MT /O2 /std:c++17) | `BUILD OK`, `build\CacheDaemon.exe` 453,120 B |
| Startup logs | `run\log\*.log` vs production log excerpts in `runtime_report.md` | same file/line/level/tag/function/message |
| DB connectivity | ODBC Driver 17 to restored `BlGame01_RE` | `usp_LoadWorldCluster` -> 7801, `usp_LoadWorldList` -> 1 world |
| Network | `Get-NetTCPConnection -OwningProcess <pid>` | LISTEN on 20301 (game) and 20302 (economy) |
| Protocol e2e | `tests/e2e/e2e_client.py 20301 20302` | 6/6 PASS |

## E2E checks

1. game hello (v109/v10, publisher garena) -> cmd 2 success ack
2. game hello with wrong game version -> cmd 3 failure ack
3. invalid command (999) -> error log, daemon stays alive
4. gate hello (v4/v10, wid 7801) -> cmd 2 with wid
5. economy ping relay (hint 1031) -> cmd 2 echo containing ping sequence
6. daemon still listening after all clients disconnect

Raw output: `analysis/e2e_result.md`.

## Known scope limits

- Only a subset of the ~150 cache-game handlers is implemented; the original command
  table shape and all handshake/notification paths are reproduced, and unimplemented
  commands are logged by the original dispatcher rather than crashing.
- Cache payload semantics (per-PC typed collections, async write-behind queues) are
  represented by the shared framework and the DB primitives, not by a full replica of
  every asynchronous job.
- Log lines with unrecovered source line numbers use the closest recovered line from
  the decompilation; all message text, tags and function names are verbatim.
