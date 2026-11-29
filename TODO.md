# TODO — remaining work for full CacheDaemon byte-for-byte equivalence

The reconstruction builds, runs on the production layout, connects to the real
DB/peers and passes the differential suites listed in `SUMMARY.md`. The items
below are the remaining gaps in priority order. Record byte-verified vs
best-effort explicitly; do not present guessed success replies as verified.

## 1. Stored procedures / handlers (~280 remain)

Handlers with exact reply+log+DB-state proofs are listed in
`analysis/verification.md`. The generated handlers in
`src/Cache/CacheGeneratedHandlers.cpp` still call a generic fallback with a
wrong proc for many commands. Port remaining proc-backed handlers one at a
time using the sibling pattern:

1. decomp the handler/job/proc binding order (`analysis/decomp/*.c`);
2. add a dedicated DB wrapper when the proc has mid-signature OUTPUT params
   (the generic `CacheDB_CallProcGeneric` only handles trailing outputs);
3. differential-test reply, normalized logs and DB state with
   `RESTORE DATABASE BlGame01_RE … WITH REPLACE` between original and ours.

## 2. cmd25 DB-driven composition

The 19,030-byte LoadCharacter reply is byte-exact for the oracle DB state and
most sections are DB-driven, but a ~1.5 KB tagged/framing span plus section
headers are still embedded constants (`src/Cache/CacheResidualStream.h`). They
are invariant under the controlled mutations used so far, not proven
DB-derived. Map them with `analysis/lc_mutate.py` (single-column mutation +
logical-stream diff) before replacing the fixture.

## 3. Async job graph / PcCache side effects

`JobContext` and `PcCache` effects (per-PC typed collections, delayed
write-behind queues) are only partly modelled. Observable replies usually match,
but long-lived session state after a sequence of commands has not been
differentially verified beyond the scenarios in `tests/e2e/e2e_client.py`.

## 4. Nondeterministic fields in the original

* cmds 68/80/83/86 emit uninitialised qwords that vary per run — byte-exact
  parity is impossible; we match the deterministic fields only.
* cmd 257's success ack ends in an uninitialised qword (varies per run); ours
  sends 0 and its log+DB state are verified instead.
* cmd 37 RegisterPawn has an ASLR-like byte in some payload shapes; direct
  probes match for deterministic inputs.
* Sweep scripts that multiplex many commands on one connection can misalign
  replies on 0.6 s timeouts; confirm any sweep diff with a direct `cmp_raw.py`
  probe before treating it as a real gap.

## 5. Build / harness hygiene

Kill test daemons by path (`C:\serverside_re\cache\*`) before rebuilding;
python `Popen` without a console makes the daemon take service mode and exit —
use `Start-Process -WindowStyle Hidden`. Refresh `release/bin/CacheDaemon.exe`
after every accepted change and re-run the full suite before committing.

## 6. Safety

`D:\service` is read-only; never bind production ports 20201/20202 or touch PID
1972. Production DBs are read-only; only `BlGame01_RE` is restored/mutated.
