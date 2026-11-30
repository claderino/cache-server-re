# TODO — remaining work for full CacheDaemon byte-for-byte equivalence

The reconstruction builds, runs on the production layout, connects to the real
DB/peers and passes the differential suites in `SUMMARY.md`. Items below are
ranked. **Byte-verified** means an oracle differential with reply, normalized
logs and (where the proc mutates data) DB state; **best-effort** means the
observable probe shape matches but the deeper behaviour is not implemented.

## 1. Stored procedures / handlers still unported (~260)

Handlers with byte-verified proofs are listed in `analysis/verification.md`.
The generated handlers in `src/Cache/CacheGeneratedHandlers.cpp` still call a
generic fallback with a wrong proc for many commands. For each remaining
proc-backed handler:

1. decomp the handler/job/proc binding order (`analysis/decomp/*.c`);
2. add a dedicated DB wrapper when the proc has mid-signature OUTPUT params
   (the generic `CacheDB_CallProcGeneric` only handles trailing outputs — this
   already caused wrong DB state for cmds 104/204 and was fixed);
3. differential-test reply, logs and DB state with
   `RESTORE DATABASE BlGame01_RE … WITH REPLACE` between original and ours.

## 2. Best-effort Tencent handlers (315/318/321/324/327/330/333) and FinishTakeAchievementReward (339)

These are **best-effort**, not byte-verified in general. With `publisher=garena`
(code 7) the original rejects them at `verifyParameter`; we reproduce the
observed decompose-failure / publisher-guard replies, log lines and reason 2
exactly for the probe payload shape. Not implemented:

- the real Tencent-only job bodies that call QQ group APIs when
  `publisher==1` (nctaiwan);
- full request decompose for every field (the observed paths all fail
  decompose, so only the first two qwords are echoed);
- the reply field layouts beyond the captured 16-byte probe shape.

Cmd 339 (`FinishTakeAchievementReward`) is also best-effort: only the observed
failure path (proc returns 1) and its reply/logs are replayed; the real reward
completion procedure and its success path are not implemented.

Success paths under publisher=1 (and the 339 success path) must be
differentially verified before these are promoted from best-effort to
byte-verified. Note that the Tencent ack byte layouts are only pinned for the
captured probe shapes; other request field combinations may echo different
values.

## 3. cmd25 DB-driven composition

The 19,030-byte LoadCharacter reply is byte-exact for the oracle DB state and
most sections are DB-driven, but a ~1.5 KB tagged/framing span and section
headers are embedded constants (`src/Cache/CacheResidualStream.h`). They are
invariant under the controlled mutations used so far, not proven DB-derived.
Map them with `analysis/lc_mutate.py` (single-column mutation + logical-stream
diff) before replacing the fixture.

## 4. Async job graph / PcCache side effects

`JobContext` and `PcCache` effects (per-PC typed collections, delayed
write-behind queues) are only partly modelled. Observable replies usually match,
but long-lived session state after command sequences has not been verified
beyond `tests/e2e/e2e_client.py`.

## 5. Nondeterministic fields in the original

- cmds 68/80/83/86 emit uninitialised qwords that vary per run — byte-exact
  parity is impossible; we match the deterministic fields only.
- cmd 257's success ack ends in an uninitialised qword (varies per run); ours
  sends 0 and its log+DB state are verified instead.
- cmd 342 sends a failure ack **followed by** a success ack on verify/DB
  failure; TCP may coalesce them into one frame or split them — only the first
  frame is compared by the oracle harness.
- cmd 37 RegisterPawn has an ASLR-like byte in some payload shapes; direct
  probes match for deterministic inputs.
- Sweep scripts that multiplex many commands on one connection can misalign
  replies on 0.6 s timeouts; confirm any sweep diff with a direct
  `cmp_raw.py` probe before treating it as a real gap.

## 6. Build / harness hygiene

Kill test daemons by path (`C:\serverside_re\cache\*`) before rebuilding;
python `Popen` without a console makes the daemon take service mode and exit —
use `Start-Process -WindowStyle Hidden`. Refresh `release/bin/CacheDaemon.exe`
after every accepted change and re-run the full suite before committing.

## 7. Safety

`D:\service` is read-only; never bind production ports 20201/20202 or touch PID
1972. Production DBs are read-only; only `BlGame01_RE` is restored/mutated.
