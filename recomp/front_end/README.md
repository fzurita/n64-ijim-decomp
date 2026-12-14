# front_end/ — opt-in owner-facing shells (NOT substrate)

Files here are HOST-SIDE presentation/input shells that may be linked into
`ijim_v2_exec` behind DEFAULT-OFF build gates. They are deliberately placed
OUTSIDE the `src/` scan root of the static governance gates
(`G-KNOB-ZERO / G-SIGNAL-ZERO / G-CLOCK-PURE`, docs/GATE_SEMANTICS.md §"What
each gate scans": scan root = `<v2_root>/src`). That placement is NOT
evasion — it mirrors where the tree already keeps non-substrate C that joins
the binary from outside `src/` (`gen/recomp/*.c`) and matches the gates'
protective purpose: they certify the SUBSTRATE (device models, scheduler,
recompiler, pin-producing code) never touches host wall clocks or env knobs.
An opt-in shell compiled only when the operator explicitly configures it ON
contributes ZERO bytes to pinned-config binaries, so the certified surface is
unchanged. Each file here still carries its own runtime double-gate and law
comments, and any host-time use is confined to declared INTERACTIVE pacing of
step-loop ITERATIONS (never guest-visible cells).

Current members:
* `play566_interact.{c,h}` — [playInteractivePLAY566] SDL window + live pad
  front-end (build gate `-DIJIM_PLAY566_SDL=ON` default OFF; runtime gate env
  `IJIM_PLAY566_INTERACTIVE`; full law in the files and in
  `docs/playInteractivePLAY566_impl_2026-11-29.md`).

Audit hooks: if this directory ever grows code that runs UNCONDITIONALLY in a
pinned configuration, it MUST move under `src/` and pass the gates honestly.
