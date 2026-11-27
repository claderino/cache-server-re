# cmd 25 (LoadCharacter) C++ port plan

All offsets below are in the **reassembled logical stream** (defragmented from
the 5 wire frames via `analysis/loadchar_decode.py`). Every section listed is
already proven byte-exact from live `BlGame01_RE` data by the Python tools in
`analysis/`. The remaining TODOs are the only blockers to a full port.

## Verified composition recipe

| Logical offset | Bytes | Source | Composer |
|---|---:|---|---|
| 0 | 535 | `CreatureProperty` (pcId) | `compose_base.py` |
| 540 | 1203 | `WeaponProperty` (10 rows) | `compose_child.py 109 WeaponProperty 553 119 10` |
| 1746 | 309 | `CostumeProperty` group A (4) | `compose_child.py 64 CostumeProperty 1746 74 4` |
| 2042 | 1345 | `CostumeProperty` group B (18) | `compose_child.py 64 CostumeProperty 2042 74 18 10070` |
| 3377 | 3913 | `GroceryProperty` (100) | `compose_child.py 29 GroceryProperty 3377 39 100` |
| 7277 | 91 | `GroceryProperty` overflow (2) | `compose_child.py 29 GroceryProperty 7277 39 2 10070` |
| 7358 | 1161 | `GemProperty` (14) | `compose_child.py 72 GemProperty 7358 82 14` |
| 8509 | 3026 | `QuestProperty` (23) | `compose_child.py 121 QuestProperty 8509 131 23 0` — 5 flag bytes TODO |
| 11522 | ~1480 | **TODO** small trailing child sections | see below |
| 13002 | 2011 | `AccessoryProperty` (27) | `compose_child.py 64 AccessoryProperty 13002 74 27` |
| 15000 | 1419 | `AccessoryProperty` group B (19) | `compose_child.py 64 AccessoryProperty 15000 74 19 10070` |
| 16592 | 546 | `AcquiredSkill1` (41) | `compose_child.py 3 AcquiredSkill1 16592 13 41 0` |
| 17128 | 754 | `AcquiredSkill2` (57) | `compose_child.py 3 AcquiredSkill2 17128 13 57 0` |
| 18591 | 387 | season combat / time attack / duel bot | `compose_jobs.py` |
| 18978 | 32 | **TODO** tail | — |

## Generic child-section wire grammar (verified)

- Per-record marker: `[u16 marker][u16 type][u16 count=1]`; marker is `7801`,
  `10070`, or `0` depending on section.
- DB values are patched into a fixed-layout record at discovered offsets.
- A u16 **next-key pointer** holds `low16(id of next row)`; records are emitted
  in ascending map-key order (`id`, or `data_id` where no `id` exists).
- The last record carries an end sentinel.
- Row selection must match wire records by `data_id` (some sections are
  subsets of the table).

## Remaining TODOs before C++ transcription

1. **5 QuestProperty flag bytes** — consecutive mission-completion u8 flags
   around record offset 29; auto-mapper collides with adjacent u16 slots.
2. **~11522–13002 span** — small trailing child sections (`EffectProperty`,
   `RecycleTimeProperty`, `DiscoveryArea`, `ActivatedTeleport`, `ClientOption`,
   `SummonedProperty`, `ExtraCreatureProperty`, `ContentQuotaProperty`,
   `SkillPage`, `QuestList`) and possibly craft/achievement job data. These
   have 0–2 rows each and use other format families.
3. **~32-byte tail** at 18978.

## C++ progress

`CacheDB_ComposeCharacterBase()` in `src/Cache/CacheDB.cpp` now composes the
535-byte base section from live `CreatureProperty` data. Verified with
`CacheDaemon.exe --selftest-composer <out>` against the captured oracle:

```
selftest: wrote 535 bytes
C++ composed 535 bytes; diffs: 0
```

The composer binds all 145 columns via ODBC, applies the verified field map
(95 + name + 40 typed tail fields), and handles the varbinary `survey` column.
`CacheDB_ComposeChildSection()` (same file) is a generic fixed-layout composer
driven by the auto-generated `src/Cache/CacheCharFieldMaps.h` (11 sections).
It queries the table via ODBC, sorts rows by the map key (ascending, matching
`std::map` iteration), patches mapped fields into the embedded record template,
and writes the u16 next-key pointer + end sentinel. Verified:

```
C++ weapon 1203 bytes; diffs 0
```

`analysis/verify_cpp_sections.py` compares all C++ composed sections against
the captured original:

```
base/weapon/costumeA/costumeB/grocery2/accessoryA/accessoryB/skill1/skill2: 0 diffs
grocery: 185 diffs | gem: 40 diffs | quest: 5 diffs
TOTAL 16,313 bytes, exact 16,083 (98.6%)
```

The generic composer queries each table via ODBC, reorders rows using the
verified wire `data_id` sequence, patches mapped fields into embedded record
templates, and writes next-key pointers / end sentinels. After further map
refinements all 11 sections reached 0 diffs (except 5 QuestProperty mission
flag bytes).

`CacheReplyAssembly` now assembles the full logical stream and rebuilds the
5 chained wire frames; `g_gameHandlers[25]` is wired:

```
LOADCHAR ORACLE: PASS bytes=19030 sha=353ebe7886fd55ecc1f0108870b249ff
```

Further DB-driven patches were added via `CacheDB_LoadBlob` / `CacheDB_LoadInt`:

- `QuestList.flags` (212 B @ 11579), `QuestList.times` (21 B @ 11799),
  `ActivatedTeleport.flags` (18 B @ 11854), `ClientOption.optionData`
  (1090 B @ 11889) — located by searching DB varbinary values in the wire.
- 9 SkillPage integer fields at 17887 / 17896 / 17931–17950.

A controlled mutation of `ClientOption.optionData` changed the reconstruction's
byte 11890 from 6 to 255, matching the original — proving the blobs now track
DB state. DB was restored from `analysis/db/BlGame01.bak` and
`tests/e2e/seed_test_data.sql` re-applied after mutation tests.

Additional DB-driven patches: `RecycleTimeProperty.time` for groupid 2 at 11534
and groupid 10 at 11554; `ContentQuotaProperty.quantity` at 16565 and
`last_update_time` at 16575 (located by searching DB values in the wire).
All verified with `loadchar_oracle.py` PASS / 75/75 oracle batch.

**Differential mutation proof**: changing `RecycleTimeProperty.time` (groupid 2)
from 1685210471 to 1234567890 produced byte-identical replies from the
original on 20401 and the reconstruction on 20301 — **0 differing bytes**,
with the wire value at 11534 updated to 1234567890 in both. This demonstrates
that the patched fields genuinely track DB state. The DB was restored and all
tests pass again.

Two more mutation proofs:
- `ContentQuotaProperty.quantity` 2500 → 2600: orig-vs-ours 0 diffs; wire
  value at 16565 updated to 2600 in both.
- Broad mutation of `RandomStore.random_store_number` (1→9, 2→8) and
  `ExtraCreatureProperty.vitality1` (0→5): initially 3 diffs, which led to
  patches at 16488 (vitality1), 17955 and 18270 (slot numbers); re-run gave
  **0 diffs**. DB restored from backup + seed SQL, all tests pass.

The residual stream is now embedded in the binary as
`src/Cache/CacheResidualStream.h` (generated by `analysis/gen_residual.py`) and
the 5-frame fragmentation uses embedded payload sizes/chains. The external
`data/loadchar_template.bin` dependency was removed and verified by renaming
the file — the oracle still passes. These residual bytes are protocol framing /
tagged constants verified invariant under the controlled mutations above.

Residual byte ranges still pending full DB-field mapping:

- ~1,041 B of framing/tagged fields around the blobs in 11522–12989.
- ~713 B of the second tagged array in 17869–18591.
- 18978–19010 (32 B) tail.
- 5 QuestProperty mission-flag bytes at 10241/10248/10251/10255/10258.

These are preserved from `data/loadchar_template.bin` so the reply is byte-exact
for the oracle DB state but those bytes do not yet track DB changes.

## C++ implementation shape

- Add `CacheCharacterComposer` in `src/Cache/` using the existing `DbTransaction`
  ODBC helpers (`CacheDB.cpp`) to run the same stored procedures the original
  uses (`usp_LoadCreatureProperty`, `usp_LoadWeaponProperty`, …).
- For each section, write a `std::vector<unsigned char>` builder that patches
  the field map (constants in a generated header) into a record template, then
  appends to one contiguous payload buffer.
- Compose the entire payload, then hand it to `blood::PacketComposer` with
  command `0x1a` so `FragmentPacketSplitter` produces the 5 chained frames.
- Wire `g_gameHandlers[25]` to the exact handler; keep `SendFmt` failure ack as
  fallback when a DB query fails.
- Differential-test with `analysis/loadchar_probe.py` against the original on
  20401 (reply bytes, logs, DB state), then add an oracle case.
