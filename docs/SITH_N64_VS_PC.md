# N64 *Infernal Machine* vs. PC *Jones3D* (Sith Engine Differences)

During canonical naming and enum conversion (eliminating all 1,601 raw-integer
`switch` cases across 246 switches), every Sith/rdroid constant was cross-checked
against the public PC *Infernal Machine* decompilation reference and **verified
directly against the N64 MIPS/C behavior**. Several genuine engine divergences
were discovered and are documented here so future contributors do not blindly
copy PC enum values onto N64:

1. **`SithCogStatus` values `3` and `4` are swapped on N64:**
   - **N64:** `3 = SITHCOG_STATUS_EXECUTION_SUSPENDED`, `4 = SITHCOG_STATUS_WAITING_THING_TO_STOP` (verified in `sithCog.c`, `sithCogExec.c`, and `sithCogFunctionThing_WaitForStop`).
   - **PC Jones3D:** `3` and `4` are reversed.
2. **N64-specific `SithCameraType` flags:**
   - N64 defines `SITHCAMERA_UNUSED_2 = 0x2` and `SITHCAMERA_FOLLOW = 0x200` (Factor 5's dynamic follow camera mode).
3. **`sithPuppet_UpdateThingMove` `moveModeCode`:**
   - Despite its parameter name, the `switch` dispatches on `SithLocalVelocityAxis` (`RIGHT = 0`, `FORWARD = 1`, `UP = 2`), not `SithPuppetMoveMode`.
4. **N64 MusyX `MAC_CMD` opcodes (`0x0B..0x0F`):**
   - N64 MusyX macro opcodes in `decomp/include/musyx_types.h` differ by 1 in the `0x0B..0x0F` range compared to GameCube MusyX; all 61 opcodes in `musyx_types.h` were verified directly against `synthmacros.c` case bodies and `SYNTH_VOICE` struct offsets.
5. **Factor 5 UI & Frontend String Tables:**
   - All 232 frontend, Trading Post, Options, Title, and HUD switch constants were grounded directly against the decoded retail N64 string tables (`txt_frontend`, `txt_game`, and `level/l00/invm`).
6. **Factor 5 RS3D / Naboo Microcode:**
   - N64 replaces PC Direct3D rendering with Factor 5's custom RS3D engine and `gspF5Indi_Naboo` RSP microcode (`0x400371B0..0x4003AE50`), using segmented DMA chunk chains and linear big-endian TMEM loads (implemented in `pc_port/patches/rt64_render.patch`).
