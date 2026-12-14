# ijim_v2 — fullRomExecS1 APP + whole-corpus generated library.
#
# The generated corpus (gen/recomp/**) is committed verbatim from the pinned
# emitter run (see gen/recomp/MANIFEST.json); it compiles as ONE static lib
# against the frozen contract via the forwarding shim gen/recomp/recomp.h.

add_library(ijim_gen_recomp STATIC)
target_compile_definitions(ijim_gen_recomp PRIVATE IJIM_FASTPATH_RECOMP_SHARDS=1)
target_include_directories(ijim_gen_recomp PUBLIC
    ${CMAKE_SOURCE_DIR}/gen/recomp
    ${CMAKE_CURRENT_SOURCE_DIR}/..)   # src/: contract headers via forwarding shim
# Flat emitted code: optimize for boot speed; silence per-body unused noise
# while ALL real diagnostics stay in exec_core/dev modules at default warning level.
# initScaleS24 [is24] DBG-only corpus variants (default OFF => byte-identical
# committed corpus compiled above; witnesses live in main.c and print only when
# their instrumented corpus actually calls them). See scripts/exec_lane/
# is24_instrument.py docstring for mode semantics + boundedness.
option(IJIM_IS24_PROBE  "[is24] thread-lifecycle witness corpus variant" OFF)
option(IJIM_IS24_ICOUNT "[is24] guest-instruction retirement census variant" OFF)
# [vp108] viPumpS108: ONE body-entry witness on os_event_message_post (@0x4003CC04)
# inserted into a build-local corpus variant (same precedent as is24; committed
# gen/** untouched; default OFF compiles the committed corpus byte-identically).
option(IJIM_VP108_POSTWIT "[vp108] os_event_message_post body-entry witness" OFF)
# [jp127] joyPadPollS127: entry witnesses on the guest SI/pad input stack
# (11 named bodies + the ROM's osRecvMesg twin sync_acquire), inserted into a
# build-local corpus variant (same is24/vp108 precedent; committed gen/**
# untouched; default OFF compiles the committed corpus byte-identically).
option(IJIM_JP127_PADWIT "[jp127] guest input-stack body-entry witness corpus variant" OFF)
# [e129] eepSerialS129: (entry-PC x tcb) attribution instrument for the
# render-freeze vs EEPROM-loop adjudication. NO corpus variant: the counters
# hook the EXISTING unconditional ea19 note sites in main.c and are pure,
# print-free scalars (default boots byte-identical); only the EXIT SUMMARY
# readout compiles into this variant (same readout-only precedent).
option(IJIM_E129_THREADWIT "[e129] thread-scoped entry-attribution exit readout" OFF)
# [rsi134] renderWitS134: entry witnesses on the 32-stage renderer pipeline
# (poll_mode_progress -> mode5_render_pump -> PVS/object-clone/triangle-core ->
# seal/splice) inserted into a build-local corpus variant (same is24/vp108/jp127
# precedent; committed gen/** untouched; default OFF compiles the committed
# corpus byte-identically). Device-side DL-word census + gate-cell samplers
# live in main.c and print ONLY under -DIJIM_RSI130_RENDERWIT.
option(IJIM_RSI130_RENDERWIT "[rsi134] renderer stage-chain body-entry witness corpus variant" OFF)
set(IS24_CORPUS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c)
if(IJIM_IS24_PROBE OR IJIM_IS24_ICOUNT)
    if(IJIM_VP108_POSTWIT)
        message(FATAL_ERROR
            "[vp108] IJIM_VP108_POSTWIT does not compose with the is24 corpus variants")
    endif()
    if(IJIM_JP127_PADWIT)
        message(FATAL_ERROR
            "[jp127] IJIM_JP127_PADWIT does not compose with the is24 corpus variants")
    endif()
    if(IJIM_RSI130_RENDERWIT)
        message(FATAL_ERROR
            "[rsi134] IJIM_RSI130_RENDERWIT does not compose with the is24 corpus variants")
    endif()
    if(IJIM_IS24_PROBE)
        set(IS24_MODE --probes)
    else()
        set(IS24_MODE --icount)
    endif()
    file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/is24_instr)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/is24_instr/ijim_game.c
        COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/exec_lane/is24_instrument.py
                ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_BINARY_DIR}/is24_instr/ijim_game.c ${IS24_MODE}
        DEPENDS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_SOURCE_DIR}/scripts/exec_lane/is24_instrument.py
        VERBATIM)
    add_custom_target(is24_instr DEPENDS ${CMAKE_BINARY_DIR}/is24_instr/ijim_game.c)
    add_dependencies(ijim_gen_recomp is24_instr)
    set(IS24_CORPUS ${CMAKE_BINARY_DIR}/is24_instr/ijim_game.c)
endif()
if(IJIM_VP108_POSTWIT)
    if(IJIM_JP127_PADWIT)
        message(FATAL_ERROR
            "[jp127] IJIM_JP127_PADWIT does not compose with IJIM_VP108_POSTWIT")
    endif()
    if(IJIM_RSI130_RENDERWIT)
        message(FATAL_ERROR
            "[rsi134] IJIM_RSI130_RENDERWIT does not compose with IJIM_VP108_POSTWIT")
    endif()
    file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/vp108_instr)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/vp108_instr/ijim_game.c
        COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/exec_lane/vp108_postwitness.py
                ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_BINARY_DIR}/vp108_instr/ijim_game.c
        DEPENDS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_SOURCE_DIR}/scripts/exec_lane/vp108_postwitness.py
        VERBATIM)
    add_custom_target(vp108_instr DEPENDS ${CMAKE_BINARY_DIR}/vp108_instr/ijim_game.c)
    add_dependencies(ijim_gen_recomp vp108_instr)
    set(IS24_CORPUS ${CMAKE_BINARY_DIR}/vp108_instr/ijim_game.c)
endif()
if(IJIM_JP127_PADWIT)
    if(IJIM_RSI130_RENDERWIT)
        message(FATAL_ERROR
            "[rsi134] IJIM_RSI130_RENDERWIT does not compose with IJIM_JP127_PADWIT")
    endif()
    file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/jp127_instr)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/jp127_instr/ijim_game.c
        COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/exec_lane/jp127_padwitness.py
                ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_BINARY_DIR}/jp127_instr/ijim_game.c
        DEPENDS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_SOURCE_DIR}/scripts/exec_lane/jp127_padwitness.py
        VERBATIM)
    add_custom_target(jp127_instr DEPENDS ${CMAKE_BINARY_DIR}/jp127_instr/ijim_game.c)
    add_dependencies(ijim_gen_recomp jp127_instr)
    set(IS24_CORPUS ${CMAKE_BINARY_DIR}/jp127_instr/ijim_game.c)
endif()
if(IJIM_RSI130_RENDERWIT)
    if(IJIM_IS24_PROBE OR IJIM_IS24_ICOUNT OR IJIM_VP108_POSTWIT OR IJIM_JP127_PADWIT)
        message(FATAL_ERROR
            "[rsi134] IJIM_RSI130_RENDERWIT composes with NO other corpus variant "
            "(is24/vp108/jp127 all rewrite the same single corpus TU)")
    endif()
    file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/rsi134_instr)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/rsi134_instr/ijim_game.c
        COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/exec_lane/rsi130_renderwitness.py
                ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_BINARY_DIR}/rsi134_instr/ijim_game.c
        DEPENDS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_SOURCE_DIR}/gen/recomp/symbols.csv
                ${CMAKE_SOURCE_DIR}/scripts/exec_lane/rsi130_renderwitness.py
        VERBATIM)
    add_custom_target(rsi134_instr DEPENDS ${CMAKE_BINARY_DIR}/rsi134_instr/ijim_game.c)
    add_dependencies(ijim_gen_recomp rsi134_instr)
    set(IS24_CORPUS ${CMAKE_BINARY_DIR}/rsi134_instr/ijim_game.c)
endif()
# [tw141] timerWakeS141: entry witnesses on the guest OSTimer/CP0-Compare/
# message-queue chain (22 named bodies), inserted into a build-local corpus
# variant (same is24/vp108/jp127/rsi134 precedent; committed gen/** untouched;
# default OFF compiles the committed corpus byte-identically). The CP0-side
# stamped history lives in exec_core/ijim_exec_cp0.c as pure print-free
# scalars, so it is present in EVERY build and moves NO output.
option(IJIM_TW141_TIMERWIT "[tw141] guest timer-domain witness corpus variant" OFF)
if(IJIM_TW141_TIMERWIT)
    if(IJIM_IS24_PROBE OR IJIM_IS24_ICOUNT OR IJIM_VP108_POSTWIT
       OR IJIM_JP127_PADWIT OR IJIM_RSI130_RENDERWIT)
        message(FATAL_ERROR
            "[tw141] IJIM_TW141_TIMERWIT composes with NO other corpus variant "
            "(all of them rewrite the same single corpus TU)")
    endif()
    file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/tw141_instr)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/tw141_instr/ijim_game.c
        COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/exec_lane/tw141_timerwitness.py
                ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_BINARY_DIR}/tw141_instr/ijim_game.c
        DEPENDS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_SOURCE_DIR}/gen/recomp/symbols.csv
                ${CMAKE_SOURCE_DIR}/scripts/exec_lane/tw141_timerwitness.py
        VERBATIM)
    add_custom_target(tw141_instr DEPENDS ${CMAKE_BINARY_DIR}/tw141_instr/ijim_game.c)
    add_dependencies(ijim_gen_recomp tw141_instr)
    set(IS24_CORPUS ${CMAKE_BINARY_DIR}/tw141_instr/ijim_game.c)
endif()
# [pq152] padQWakeS152: entry witnesses on the ROM's pad/event-daemon quiesce
# pair (stop 0x40003234 / restart 0x40003290), its drive-wrapper callers, the
# cart-EEPROM transaction chain and the pad-chain downstream bodies, inserted
# into a build-local corpus variant (same is24/vp108/jp127/rsi134/tw141
# precedent; committed gen/** untouched; default OFF compiles the committed
# corpus byte-identically). The daemon tcb state-edge ring + exit readout live
# in main.c and compile ONLY into this variant.
option(IJIM_PQ152_DAEMONWIT "[pq152] pad/event daemon stop-restart witness corpus variant" OFF)
if(IJIM_PQ152_DAEMONWIT)
    # Every corpus variant rewrites the SAME single generated TU, so composition
    # is impossible; checked from THIS side so any combination involving [pq152]
    # refuses (the pre-existing blocks already refuse each other pairwise).
    if(IJIM_IS24_PROBE OR IJIM_IS24_ICOUNT OR IJIM_VP108_POSTWIT
       OR IJIM_JP127_PADWIT OR IJIM_RSI130_RENDERWIT OR IJIM_TW141_TIMERWIT)
        message(FATAL_ERROR
            "[pq152] IJIM_PQ152_DAEMONWIT composes with NO other corpus variant "
            "(all of them rewrite the same single corpus TU)")
    endif()
    file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/pq152_instr)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/pq152_instr/ijim_game.c
        COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/exec_lane/pq152_daemonwitness.py
                ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_BINARY_DIR}/pq152_instr/ijim_game.c
        DEPENDS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_SOURCE_DIR}/gen/recomp/symbols.csv
                ${CMAKE_SOURCE_DIR}/scripts/exec_lane/pq152_daemonwitness.py
        VERBATIM)
    add_custom_target(pq152_instr DEPENDS ${CMAKE_BINARY_DIR}/pq152_instr/ijim_game.c)
    add_dependencies(ijim_gen_recomp pq152_instr)
    set(IS24_CORPUS ${CMAKE_BINARY_DIR}/pq152_instr/ijim_game.c)
endif()
# [attractSyncAM541] post-logo SYNC-OBJECT PAIRED LEDGER: entry witnesses on the
# post-logo forward-path sync chain (sync_acquire/sync_release + drive_sync_wait_
# result + asset_req_pump_loop + drive_ring_xfer_request + attract_movie_task_a +
# scene_teardown_sync + attract_movie_task_teardown), inserted into a build-local
# corpus variant (same is24/vp108/jp127/rsi134/tw141/pq152 precedent; committed
# gen/** untouched; default OFF compiles the committed corpus byte-identically).
# The paired per-queue ledger + presentation-thread spin census + exit readout live
# in main.c and compile ONLY into this variant.
option(IJIM_AM541_SYNCLEDGER "[am541] post-logo sync-object paired ledger corpus variant" OFF)
if(IJIM_AM541_SYNCLEDGER)
    if(IJIM_IS24_PROBE OR IJIM_IS24_ICOUNT OR IJIM_VP108_POSTWIT
       OR IJIM_JP127_PADWIT OR IJIM_RSI130_RENDERWIT OR IJIM_TW141_TIMERWIT
       OR IJIM_PQ152_DAEMONWIT)
        message(FATAL_ERROR
            "[am541] IJIM_AM541_SYNCLEDGER composes with NO other corpus variant "
            "(all of them rewrite the same single corpus TU)")
    endif()
    file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/am541_instr)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/am541_instr/ijim_game.c
        COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/passes/am541_syncledger.py
                ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_BINARY_DIR}/am541_instr/ijim_game.c
        DEPENDS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_SOURCE_DIR}/scripts/passes/am541_syncledger.py
        VERBATIM)
    add_custom_target(am541_instr DEPENDS ${CMAKE_BINARY_DIR}/am541_instr/ijim_game.c)
    add_dependencies(ijim_gen_recomp am541_instr)
    set(IS24_CORPUS ${CMAKE_BINARY_DIR}/am541_instr/ijim_game.c)
endif()
# [shardSplitMG345] OWNER DIRECTIVE 2026-11-26: build-time SHARDING of the
# generated corpus. Compiling gen/recomp/ijim_game.c (109 MB / ~2.71M lines /
# 6770 top-level bodies) as ONE TU at -O2 -g makes cc1 peak multi-GB on this
# 7.9 GB host. For the DEFAULT committed-corpus flavor only, we split it into
# EXACTLY 64 fixed generated sources under THIS build tree via
# scripts/exec_lane/split_recomp_shards.py (deterministic, content-preserving:
# shard bytes == corpus preamble + contiguous body segments; writes only when
# bytes change so ninja/make skip unchanged shards incrementally). LAWS HONORED:
#   * gen/recomp/** stays BYTE-UNTOUCHED in git; regen_pipeline.sh untouched;
#     every transform/census/repro-gate reader still sees ijim_game.c whole.
#   * DWARF drops ONLY on generated corpus shards (-g0 rides AFTER the global
#     o2DefaultHN337 '-O2 -g' append because source-file COMPILE_OPTIONS land
#     last on the compile line); hand-written src/** TUs KEEP -g. All other
#     committed corpus-flavor flags are carried over verbatim.
#   * Witness corpus variants (is24/vp108/jp127/rsi134/tw141/pq152) rewrite the
#     SAME single instrumented TU and keep their pre-sharding path VERBATIM —
#     sharding composes with none of them, and they are opt-in debug legs.
set(RECOMP_SHARD_COUNT 64)
set(RECOMP_SHARD_DIR ${CMAKE_CURRENT_BINARY_DIR}/recomp_shards)
# [ltoHybridSQ359] HYBRID-LTO posture selector (CONFIG-LEVEL ONLY: a cmake cache
# option consumed at generate time; ZERO getenv, ZERO runtime effect). OFF adds
# "-fno-lto" to the 64 generated corpus shards' COMPILE_OPTIONS, so a -flto build
# ltranses ONLY the hand-written host TUs while the already-cheap sharded corpus
# keeps plain -O2 codegen (candidate to collapse the 21s exe-only relink toward
# plain). Default ON leaves the option list — and the whole default build —
# byte-identical to pre-SQ359 (receipts: docs/ltoHybridSQ359_impl_2026-11-26.md
# inertness pair + ninja diff).
option(IJIM_CORPUS_LTO "Include generated corpus shards in -flto partitioning when global C flags carry -flto (OFF = hybrid host-TU-only ltrans)" ON)
if(IS24_CORPUS STREQUAL "${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c")
    file(MAKE_DIRECTORY ${RECOMP_SHARD_DIR})
    math(EXPR _mg_last "${RECOMP_SHARD_COUNT} - 1")   # RANGE is INCLUSIVE: 0..63
    set(RECOMP_SHARDS "")
    foreach(_mg_i RANGE 0 ${_mg_last})
        if(_mg_i LESS 10)
            list(APPEND RECOMP_SHARDS ${RECOMP_SHARD_DIR}/ijim_game_0${_mg_i}.c)
        else()
            list(APPEND RECOMP_SHARDS ${RECOMP_SHARD_DIR}/ijim_game_${_mg_i}.c)
        endif()
    endforeach()
    # One splitter invocation produces all 64 outputs; per-shard incrementalism
    # comes from its CONTENT-PRESERVING writes (unchanged shard => mtime kept =>
    # ninja compile rule skipped), NOT from 64 redundant splitter runs.
    add_custom_command(OUTPUT ${RECOMP_SHARDS}
        COMMAND python3 ${CMAKE_SOURCE_DIR}/scripts/exec_lane/split_recomp_shards.py
                --in ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                --outdir ${RECOMP_SHARD_DIR} --shards ${RECOMP_SHARD_COUNT}
        DEPENDS ${CMAKE_SOURCE_DIR}/gen/recomp/ijim_game.c
                ${CMAKE_SOURCE_DIR}/scripts/exec_lane/split_recomp_shards.py
        VERBATIM)
    target_sources(ijim_gen_recomp PRIVATE ${RECOMP_SHARDS})
    # Corpus flavor preserved + "-g0" added: later flag wins in GCC, so this
    # overrides ONLY these shards' DWARF, never the global default for others.
    # [ltoHybridSQ359] under IJIM_CORPUS_LTO=OFF append "-fno-lto" (hybrid: host
    # TUs only enter ltrans). Option ON => list below is EXACTLY the pre-SQ359
    # string, so the default flavor's generated rules are unchanged.
    set(_sq_shard_opts "-O2;-g0;-Wno-unused-variable;-Wno-unused-but-set-variable;-Wno-unused-label;-Wno-unused-parameter")
    if(NOT IJIM_CORPUS_LTO)
        list(APPEND _sq_shard_opts "-fno-lto")
    endif()
    set_source_files_properties(${RECOMP_SHARDS} PROPERTIES
        COMPILE_OPTIONS "${_sq_shard_opts}")
else()
    target_sources(ijim_gen_recomp PRIVATE ${IS24_CORPUS})
    set_source_files_properties(${IS24_CORPUS} PROPERTIES
        COMPILE_OPTIONS "-O2;-Wno-unused-variable;-Wno-unused-but-set-variable;-Wno-unused-label;-Wno-unused-parameter")
endif()

add_executable(ijim_v2_exec main.c)
# [trigPipelineT186] declared synthetic-input timeline engine (harness input
# surface; inert unless --pad-timeline=/IJIM_PAD_TIMELINE supplies a file).
target_sources(ijim_v2_exec PRIVATE pad_trigger.c ijim_ckpt.c)
# [playInteractivePLAY566] owner-facing interactive SDL3 + Dear ImGui front-end.
# DEFAULT-OFF DOUBLE GATE: compiles into ijim_v2_exec ONLY when configured
# -DIJIM_PLAY566_SDL=ON (option + ijim_play_imgui target defined at root CMake).
if(IJIM_PLAY566_SDL)
    target_sources(ijim_v2_exec PRIVATE
        ${CMAKE_SOURCE_DIR}/front_end/play566_interact.c
        ${CMAKE_SOURCE_DIR}/front_end/play566_audio.c
        ${CMAKE_SOURCE_DIR}/front_end/play566_rsp_async.c)
    target_include_directories(ijim_v2_exec PRIVATE
        ${CMAKE_SOURCE_DIR}/front_end
        ${CMAKE_SOURCE_DIR}/src/l2_substrate/rdp_backend)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_PLAY566_BUILT=1)
    target_link_libraries(ijim_v2_exec PRIVATE ijim_play_imgui ${IJIM_SDL3_LINK_TARGET})
    if(NOT WIN32)
        target_link_libraries(ijim_v2_exec PRIVATE pthread)
    endif()
elseif(WIN32)
    # [perfRealtime] Native Win32 direct-Vulkan interactive front-end (zero SDL dep;
    # 100% inert unless IJIM_PLAY566_INTERACTIVE=1 is set).
    target_sources(ijim_v2_exec PRIVATE ${CMAKE_SOURCE_DIR}/front_end/play566_interact.c)
    target_include_directories(ijim_v2_exec PRIVATE ${CMAKE_SOURCE_DIR}/front_end)
    target_include_directories(ijim_v2_exec PRIVATE ${CMAKE_SOURCE_DIR}/src/l2_substrate/rdp_backend)
endif()
set_target_properties(ijim_v2_exec PROPERTIES ENABLE_EXPORTS OFF)
# [jp127] the exit-summary readout of the census instrument compiles ONLY into
# this variant (the witness callbacks + counters themselves are unconditional,
# pure-scalar and print-free, so every DEFAULT boot stays byte-identical).
if(IJIM_JP127_PADWIT)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_JP127_PADWIT)
endif()
# [e129] same readout-only rule: counters unconditional, summary variant-only.
if(IJIM_E129_THREADWIT)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_E129_THREADWIT)
endif()
# [rsi134] same discipline: witness counters + DL-word census + gate samplers +
# exit readout compile ONLY into this variant; the instrumented corpus above
# and this define are produced by the SAME option. A default-binary TU carries
# only ONE named no-op landing pad (link seam for tests that #include app/
# main.c while linking the shared corpus lib — see main.c [rsi134] note);
# zero counters, zero prints, zero call sites in the committed corpus.
if(IJIM_RSI130_RENDERWIT)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_RSI130_RENDERWIT)
endif()
# [sp140] Belt-and-braces with the PUBLIC definition the backend lib already
# exports (see src/l2_substrate/rdp_backend/CMakeLists.txt): the composition-root
# witnesses in main.c must compile under EXACTLY the same macro state as the
# backend that serves them, independent of link-graph propagation order.
if(IJIM_SP140_SCANOUTPROV)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_SP140_SCANOUTPROV=1)
endif()
# [vi146] Same belt-and-braces law as [sp140] directly above: the tied-emission
# call sites in main.c compile under EXACTLY the backend's macro state (option +
# compose-with-SP140 guard live at ROOT CMakeLists). MINIMAL app-level edit per
# orchestrator confinement: this 5-line block only.
if(IJIM_VI146_TIEDSCANOUT)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_VI146_TIEDSCANOUT=1)
endif()
# [tw141] same discipline as the variants above: the witness callbacks +
# UNCAPPED counters are unconditional and print-free, the snapshots + EXIT
# SUMMARY compile ONLY into this variant (which also selects the instrumented
# corpus TU produced by the same option).
if(IJIM_TW141_TIMERWIT)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_TW141_TIMERWIT)
endif()
# [pq152] same discipline: witness counters + edge rings are unconditional and
# print-free, the snapshots + EXIT SUMMARY compile ONLY into this variant (which
# also selects the instrumented corpus TU produced by the same option).
if(IJIM_PQ152_DAEMONWIT)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_PQ152_DAEMONWIT)
endif()
# [attractSyncAM541] same discipline: the paired sync-ledger counters are
# unconditional + print-free, the snapshots + EXIT SUMMARY + arm compile ONLY into
# this variant (which also selects the instrumented corpus TU produced by the
# same option).
if(IJIM_AM541_SYNCLEDGER)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_AM541_SYNCLEDGER)
endif()
# [persistNanAssertKQ502] KQ502 mtx_inverse_3x3 singular-input/NaN witness: a
# LINK-SEAM-only instrument (declared deviation from the is24/vp108 corpus-
# variant precedent, which the shardSplitMG345 note declares "sharding composes
# with none of them" — an unsharded single-TU corpus peaks multi-GB on this
# 7.9 GB host). Instead of rewriting the corpus we pass
# -Wl,--wrap=mtx_inverse_3x3: every cross-TU reference (7 jal sites in
# gen/recomp/ijim_game.c + the registry_table.c address entry) resolves to the
# read-only __wrap_mtx_inverse_3x3 witness in main.c; the COMMITTED CORPUS AND
# ALL 64 SHARDS STAY BYTE-IDENTICAL to a default configure (receipt: splitter
# src_sha256 unchanged cc20b5df...). Default OFF => zero link flags, zero
# runtime effect (wrapper body never reached; witness is stderr-only).
option(IJIM_KQ502_NANWIT "[kq502] --wrap=mtx_inverse_3x3 NaN-witness link seam" OFF)
if(IJIM_KQ502_NANWIT)
    target_link_options(ijim_v2_exec PRIVATE -Wl,--wrap=mtx_inverse_3x3)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_KQ502_NANWIT)
endif()
# [pw509] canaryLogContinuePW509 LOG-AND-CONTINUE seam at the SECOND known NaN
# site.  Same LINK-SEAM-only discipline as [kq502] above: -Wl,--wrap=math_scalar_util_3
# redirects every cross-TU reference (36 jal sites in gen/recomp/ijim_game.c + the
# registry_table.c address entry) to __wrap_math_scalar_util_3 in main.c; the
# COMMITTED CORPUS AND ALL 64 SHARDS STAY BYTE-IDENTICAL to a default configure.
# REQUIRES IJIM_KQ502_NANWIT (the reused LX canary-free body + the mtx wrap seam
# the pw509 mtx path rides).  Runtime is gated by getenv("IJIM_PW509_CANARYLOG"):
# Default OFF => zero link effect on the ship stream (wrapper falls through to
# __real_math_scalar_util_3); stderr-only when armed.  See
# docs/canaryLogContinuePW509_impl_2026-11-27.md.
option(IJIM_PW509_CANARYLOG "[pw509] --wrap=math_scalar_util_3 log-and-continue seam" OFF)
if(IJIM_PW509_CANARYLOG)
    target_link_options(ijim_v2_exec PRIVATE -Wl,--wrap=math_scalar_util_3)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_PW509_CANARYLOG)
endif()
# [trigExecAutopsyMA526] trig-exec autopsy: SAME LINK-SEAM-ONLY discipline as
# [kq502]/[pw509] above.  -Wl,--wrap over the five-member trig-chain (math_sin,
# math_cos, rot_matrix_angle_fill_b, sincos_rotate_buffer_scaled,
# sincos_rotate_buffer_apply) binds every cross-TU reference AND the
# registry_table.c address entries to the read-only __wrap_* witnesses in
# main.c; a build-time shard census (split_recomp_shards.py, 64 shards) PROVED
# every edge in the chain crosses a TU boundary (fill_b=shard02, apply=03,
# scaled=15, sin/cos=08, builder copies=08/21), so no critical call edge is
# intra-TU-unwrapped.  The util3 anchor rides the existing [pw509] seam
# (compile this lane with BOTH -DIJIM_PW509_CANARYLOG=ON -DIJIM_KQ502_NANWIT=ON
# and the pw509/lx506/kq502 runtime gates LEFT UNSET).  Runtime is gated by
# getenv("IJIM_DBG_MA526"): Default OFF => zero link effect on the ship stream
# (wrappers fall straight through to __real_*); stderr-only when armed.  See
# docs/trigExecAutopsyMA526_impl_2026-11-27.md.
option(IJIM_MA526_TRIGWIT "[ma526] --wrap trig-chain exec-witness link seams" OFF)
if(IJIM_MA526_TRIGWIT)
    target_link_options(ijim_v2_exec PRIVATE
        -Wl,--wrap=math_sin
        -Wl,--wrap=math_cos
        -Wl,--wrap=rot_matrix_angle_fill_b
        -Wl,--wrap=sincos_rotate_buffer_scaled
        -Wl,--wrap=sincos_rotate_buffer_apply)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_MA526_TRIGWIT)
endif()
# [eef153 COLLAPSE] The class-(a) option IJIM_PQ152_SI_EEPROM_DEFAULT (added
# by padQWakeS152) is RETIRED here: flip -> promote -> collapse is complete,
# and the cartridge serial-EEPROM joybus device is UNCONDITIONAL
# composition-root truth in src/app/main.c ([eep129]/[eef153] block). No cmake
# flag gates its existence any more; stale caches passing
# -DIJIM_PQ152_SI_EEPROM_DEFAULT=<x> only draw cmake's harmless
# "manually-specified variables were not used" warning. History:
# docs/padQWakeS152_impl_2026-11-23.md section 7 +
# docs/eepDefaultAttachS153_impl_2026-11-23.md.
# [rh148] Same belt-and-braces law as [sp140]/[vi146] directly above: the
# retention-ledger call sites in main.c compile under EXACTLY the macro state
# of the L2 tallies (option lives at ROOT CMakeLists; PUBLIC application on
# ijim_substrate carries the vi.h contract). MINIMAL app-level edit.
if(IJIM_RHS148_RETENTION)
    target_compile_definitions(ijim_v2_exec PRIVATE IJIM_RHS148_RETENTION=1)
endif()
target_sources(ijim_v2_exec PRIVATE ${CMAKE_SOURCE_DIR}/gen/recomp/registry_table.c)
# logoLoopGapLL520 [ll520-resumecover]: generated RESUME-CELL COVERAGE table
# (NOT registered into the func map; consumed via ijim_exec_funcs_set_resume_cover).
target_sources(ijim_v2_exec PRIVATE ${CMAKE_SOURCE_DIR}/gen/recomp/resume_cell_cover_ll520.c)
target_link_libraries(ijim_v2_exec PRIVATE
    ijim_gen_recomp
    ijim_exec_core
    ijim_substrate
    ijim_entry
    ijim_os_sched
    ijim_os_green
    ijim_devwin
    ijim_firmware
    ijim_rspexec
    m)

# [rl21] REAL paraLLEl-RDP backend link (opt-in at CONFIGURE via
# IJIM_ENABLE_RDP_BACKEND + pinned-source detection; runtime stays inert until
# argv arms it). When the backend carries C++ objects, add our trivial CXX TU so
# the C++ link driver is selected organically (explicit LINKER_LANGUAGE trips a
# deterministic empty-link-rule bug in this box's cmake 3.31.6/ninja).
if(TARGET ijim_rdp_backend)
    target_link_libraries(ijim_v2_exec PRIVATE ijim_rdp_backend)
    if(IJIM_RDP_BE_HAS_CXX)
        target_sources(ijim_v2_exec PRIVATE rl21_cxx_marker.cpp)
    endif()
    if(WIN32)
        target_link_libraries(ijim_v2_exec PRIVATE user32 gdi32)
    endif()
endif()

# [perfRealtime] Compile hot C runtime libraries at -O3 by default (leaves
# CMAKE_C_FLAGS house default -O2 -g intact for o2DefaultHN337 compliance),
# plus opt-in LTO (-DIJIM_PERF_LTO=ON) and PGO (-DIJIM_PGO_MODE=GEN|USE
# -DIJIM_PGO_DIR=<path>) for maximum release/interactive throughput.
set(IJIM_PERF_HOT_LIBS
    ijim_exec_core ijim_substrate ijim_os_sched ijim_os_green
    ijim_devwin ijim_rspexec ijim_rdp_backend parallel-rdp ijim_v2_exec)
foreach(_t IN LISTS IJIM_PERF_HOT_LIBS)
    if(TARGET ${_t})
        target_compile_options(${_t} PRIVATE -O3)
    endif()
endforeach()

option(IJIM_PERF_LTO "Enable -O3 + LTO across ijim_v2_exec and hot runtime targets" OFF)
set(IJIM_PGO_MODE "OFF" CACHE STRING "PGO mode for hot runtime targets: OFF|GEN|USE")
set(IJIM_PGO_DIR  ""    CACHE PATH   "Directory for PGO .gcda profile files")

if(IJIM_PERF_LTO)
    foreach(_t IN ITEMS ${IJIM_PERF_HOT_LIBS} ijim_v2_exec)
        if(TARGET ${_t})
            target_compile_options(${_t} PRIVATE -O3 -flto=3)
        endif()
    endforeach()
    if(TARGET ijim_gen_recomp)
        target_compile_options(ijim_gen_recomp PRIVATE -O3)
    endif()
    target_link_options(ijim_v2_exec PRIVATE -O3 -flto=3)
endif()

if(IJIM_PGO_MODE STREQUAL "GEN" AND IJIM_PGO_DIR)
    foreach(_t IN ITEMS ${IJIM_PERF_HOT_LIBS} ijim_gen_recomp ijim_v2_exec)
        if(TARGET ${_t})
            target_compile_options(${_t} PRIVATE "-fprofile-generate=${IJIM_PGO_DIR}")
        endif()
    endforeach()
    target_link_options(ijim_v2_exec PRIVATE "-fprofile-generate=${IJIM_PGO_DIR}")
elseif(IJIM_PGO_MODE STREQUAL "USE" AND IJIM_PGO_DIR)
    foreach(_t IN ITEMS ${IJIM_PERF_HOT_LIBS} ijim_gen_recomp ijim_v2_exec)
        if(TARGET ${_t})
            target_compile_options(${_t} PRIVATE "-fprofile-use=${IJIM_PGO_DIR}" -fprofile-correction -Wno-missing-profile)
        endif()
    endforeach()
    target_link_options(ijim_v2_exec PRIVATE "-fprofile-use=${IJIM_PGO_DIR}")
endif()
