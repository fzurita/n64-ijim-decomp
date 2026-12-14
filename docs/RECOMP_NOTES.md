# Static Recompilation (`recomp/`) Engineering Notes

Key technical lessons from building the static recompilation pipeline
(`N64Recomp` + post-passes + C substrate + `paraLLEl-RDP`):

## 1. Treat Generated C as a Reproducible Build Artifact

`recomp/gen/recomp/ijim_game.c` (~110 MiB, 6,855 `RECOMP_FUNC` bodies) is
generated deterministically from:
1. Your retail `.z64` ROM (`MD5 70de1eab508596b6bbefd168b5d07194`).
2. The `decomp`-built `ijim_game.elf` (symbol table + section layout).
3. Patched `N64Recomp@598ce208` (`recomp/patches/n64recomp/ijim_n64recomp_598ce208.patch`).
4. The deterministic Python post-pass chain (`recomp/scripts/exec_lane/regen_pipeline.sh`).

Never hand-edit generated C — always express fixes in `config_used.toml`, the
`N64Recomp` patch, or a numbered post-pass.

## 2. Why the `N64Recomp` Patch Is Needed

`recomp/patches/n64recomp/ijim_n64recomp_598ce208.patch` fixes three critical
behaviors on IJIM's dual-region (KUSEG `0x40000400` + RS3D overlay `0x41000000`)
binary:
1. **Stacked branch-label binding (`while` vs. `if` in `recompilation.cpp`):**
   Upstream emitted at most one label per instruction word (`if`), which shifted
   every subsequent label down by one slot whenever two or more branch targets
   resolved to the same word. Changing it to `while` ensures every `L_XXXXXXXX`
   label lands on its exact guest address.
2. **NaN-aware MIPS COP1 compare helpers (`cgenerator.cpp`):**
   Routes `c.eq`/`c.lt`/`c.le` to `ijim_cop1_{ceq,clt,cle}_{s,d}(ctx, a, b)` and
   uses 2-arg `get_cop1_cs(ctx)` matching our runtime contract.
3. **Dual-region ELF ingestion (`elf.cpp`, `main.cpp`):**
   Properly maps both Main (`0x40000400`) and RS3D Overlay (`0x41000000`)
   sections from the linked decomp ELF.

## 3. Recurring Static-Recompilation Control-Flow Classes

Future N64 static recompilations will hit the exact same classes solved in
`recomp/scripts/`:
- **Fall-through across symbol splits:** When a function boundary splits a
  branch target or delay slot, explicit fall-through bridges (`fallthrough_bridge_bn253.py`)
  preserve hardware sequential fetch semantics.
- **Mid-function `$ra` resume cells:** Indirect returns or `bltzal`/`bgezal`
  links (`bal_link_47b.py`, `resume_cover_ll520.py`) require mapping interior
  return PCs back to their owning `RECOMP_FUNC` and entry label.
- **Zero-register store normalization & odd-register FR views:** Handled cleanly
  by `zero_store_normalizer.py`, `fpr_pair_odd_index_fq529.py`, and
  `odd32_fr_view_so533.py`.
- **Virtual cycle budgeting (`cpu_block_charge_ax.py`):** Deterministic block
  cycle accounting keeps preemptive green-thread scheduling and VI/AI/SI timers
  100% reproducible across host CPU speeds.
