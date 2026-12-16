# AI-Agent Workflow & Engineering Discipline Guide

This document captures the operational rules and verification habits that
allowed AI coding agents to complete a 100% byte-exact N64 decompilation and
dual PC port without silent regressions, corrupted state, or wasted weeks.
Point a new AI agent at [`PLAYBOOK_NEW_ROM.md`](PLAYBOOK_NEW_ROM.md) and this
file at cold start when starting a new N64 ROM project.

---

## 1. Core Engineering Laws

1. **Ground Truth Beats Guessing:**
   - Before debugging any gameplay, audio, or graphics bug, capture a reference
     witness from a hardware-accurate emulator (Ares) at the exact presented VI
     frame ordinal.
   - Verify custom RSP microcodes against disassembled retail IMEM/DMEM, and
     verify engine enums against actual N64 MIPS/C usage (never assume a PC
     port or GameCube SDK uses identical enum values).
2. **Baseline-First Before Interrogating a Delta:**
   - When a newly authored change fails unexpectedly, **re-run the exact same
     measurement on the pre-change anchor commit first**. Confirming whether a
     bug is pre-existing or introduced by your diff prevents hours of chasing
     phantom regressions.
3. **Verify Landed Code by Clean Rebuild + Cryptographic Hash:**
   - Never treat stale build artifacts or self-reported summaries as proof.
   - Matching C changes require a clean `make verify` (`MD5`, `0` diff bytes) +
     `asm_hygiene_check.py --strict` (`FAIL=0`).
   - Source-level PC port changes require: 0 matched-TU warnings, `objdump -d`
     `movslq`/`cltq` sign-extension audit, 5× consecutive deterministic stub
     boots (4 MiB + 8 MiB), and pixel/SHA-256 verification of key rendered
     frames (`seq=70` title + `seq=120` in-game).
4. **A Clean Exit Code Alone Is Not Proof of Progress:**
   - A run that hits a tick cap (`rc=50`) with zero crashes can still be stuck
     on a black screen with stopped VI presentation. Always check **total VI
     swap count**, **last VI swap tick**, **VI framebuffer origin/width**, and
     **distinct pixel color count**.
5. **Investigate Suspicious Zeros:**
   - Whenever an audit, grep, or diff returns `0`, immediately verify what
     population the pattern actually ranged over (wrong directory, untracked
     files, regex escaping, or wrong symbol scope) before declaring victory.
6. **Re-derive Load-Bearing Conventions from Primary Sources:**
   - Never rely on secondary prose summaries for endianness, signedness, thread
     priority direction (in `libultra`, larger number = higher priority), or
     compiler ABI details — spot-check primary headers/code whenever a verdict
     depends on them.

---

## 2. Workspace, Memory & Git Hygiene

- **Worktree isolation:** Do all exploratory or multi-pass work in a dedicated
  `git worktree` on a feature branch; never mutate the main checkout or
  read-only reference checkouts (`ares`, upstream SDKs).
- **Rollback anchors:** Tag `pre<Milestone>Anchor` before every major merge so
  any failed verification gate rolls back cleanly in one command.
- **Parallelism & disk discipline:**
  - Cap compile jobs (`-j3` on 8 GiB RAM hosts) to prevent OOM kills (`rc=137`).
  - Keep large build trees, captures, and `TMPDIR` on disk (not RAM-backed
    `/tmp` tmpfs).
- **Destructive command safety:**
  - Never run `rm -rf` on unguarded variables (`$OLDPWD`, `$PWD`, or possibly
    empty vars); delete only literal paths or paths explicitly verified inside
    a dedicated scratch root. Never silence destructive commands with
    `2>/dev/null || true`.
- **Single-copy ledger safety:**
  - Back up irreplaceable state files before mutating them and assert the new
    file is non-empty and valid JSON/C before replacing the original.

---

## 3. Parallel Subagent Strategy (Quota- & Context-Efficient)

Complex decomp tasks split cleanly across parallel read-only research subagents
before a single focused edit/verify pass:
- **Naming / enum / struct audits:** Partition the codebase by subsystem
  (e.g., `libultra+audio`, `engine+AI`, `world+gameplay`, `UI+frontend`) and
  have each read-only research agent inspect actual call sites + retail ROM
  strings + external reference sources, returning verified structured tables.
- **Batch C edits & verification:** Apply edits in clean logical passes (one
  subsystem or smell class per commit), running per-`.o` byte-identity checks
  (`compare_o.py`) after every modified file so any mismatch is isolated in
  seconds.
- **Keep `matched_compat` overlays synchronized:** After any matching cleanup
  commit, 3-way merge overlapping `pc_port/src/matched_compat/` files and
  verify tag parity (`[pc_port ...]`) before running the full LP64 stub + RT64
  gates.

---

## 4. Cold-Start Prompt Template for a New N64 ROM

You can hand this template directly to an AI agent to bootstrap a new N64
matching + porting project using `n64-ijim-decomp` as its blueprint:

```text
We are starting a 100% matching C decompilation and native PC port for
<GAME NAME> (N64, <REGION>, MD5 <EXPECTED_MD5>).

Read `n64-ijim-decomp/docs/PLAYBOOK_NEW_ROM.md` and
`n64-ijim-decomp/docs/AGENT_WORKFLOW.md` first, and use
`n64-ijim-decomp/tools/` as our starting toolkit.

Work in a dedicated git worktree and follow these phases strictly in order:
1. Phase 0: Map the ROM header, IPL3, code/data/BSS segments, RSP microcodes,
   and archives. Build a pure-metadata extraction manifest + `extract_assets.py`
   so ZERO retail ROM bytes, IPL3, microcodes, raw data dumps, or retail ASM
   are ever committed to git. Verify a clean round-trip `make extract && make verify`
   producing 0 differing bytes vs retail.
2. Phase 1: Run `tools/matching_kit/fingerprint_rom.py --window 0x8000` across
   all code segments and identify every retail compiler/assembler family BEFORE
   mass matching. Build a reproducible `Dockerfile` + `setup_toolchain.sh` for
   those exact compilers and prove `dw=0` on a 20-function calibration set.
3. Phase 2–3: Match functions iteratively using `tools/matching_kit/micro_permuter.py`
   (beam-search hill-climbing), `tools/matching_kit/hill_climb_batch.py`,
   `tools/matching_kit/setup_permuter.py` (`decomp-permuter`), and
   `tools/matching_kit/regalloc_explain.py` under `asm_hygiene_check.py --strict`
   (Pure-C Law). Consolidate into 1:1 retail `.o` TUs, unify structs/unions
   keeping guest struct pointers as `u32` + `F5_PTR` macros for LP64 portability,
   ground all names and switch enums in primary evidence, and track cleanup with
   `tools/matching_kit/decomp_audit.py`.
4. Phase 4: Build the native source-level `pc_port` (sparse guest VA mirror +
   minimal tagged `matched_compat` overlays + virtual-tick HLE threads + RT64)
   and verify deterministically against headless Ares reference captures.
```
