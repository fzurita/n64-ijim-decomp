#!/usr/bin/env python3
"""make_compat_copies.py — minimal host-runtime compat overlays for the
252 unified retail TUs in rom_match/rom_build/src/matching/.

Because Pass A+B made all 1,268 header structs, 12 local structs, zlib,
pointer derefs, and signed 32->64 casts natively LP64-portable inside
rom_match/ (keeping 100% VERIFY_ROM GREEN), and pc_hle_thread.c places
every host thread stack strictly below 2 GiB ([0x20000000, 0x30000000)),
and pc_hle_os.c implements host-atomic 4-byte message queues + libc
wrappers, ALL ~220 legacy LP64 / pointer / stack-mirror / sign-ext /
zlib / ABS-alias / BE16-pair-swap transforms are retired!

Only 8 genuine host-runtime / libultra / host-concurrency overlays
remain (across 12 files out of 252):
  H1  libultra/io/pimgr.c       : 4B OSDevMgr.dma/edma, drop host-BSS
                                  __osPiDevMgr (mirror @0x400479A0),
                                  ctor init __osCurrentHandle, de-static
                                  piEventQueue for host PI poller
  H2  libultra/io/devmgr.c      : 4B OSDevMgr.dma/edma call casts
  H3  libultra/io/vimgr.c       : 4B OSDevMgr.dma/edma layout match
  H4  libultra/os/timerintr.c   : ctor init __osTimerList = &__osBaseTimer
  H5  5 non-libultra TUs        : os_running_thread -> pc_hle_running_thread()
                                  (per-host-thread TLS guest identity)
  H6  MusyX hwAddInput chain    : restore dropped 2nd arg (MIPS $a1 -> SysV
                                  2-arg) + studio buf zero-length clamp
  H7  heap.c                    : heap reinit signed pin-carve guard and
                                  pin-span reserve continuation
  H8  main/gfx/coldtbl_tex.c    : skip block-less in-flight InstNode in
                                  coldtbl_reclaim_one
  H9  (mergeLast8 audit T250) overlay/sith/world/sithSurfaceOverrides.c :
                                  NULL thing-slot (find_slot returns 0 when
                                  flag 0x100 set but no table entry yet)
                                  must alias phys0 retail contents
                                  (lw/sw off(0) is a legal KUSEG-low read
                                  on MIPS; host VA0 is unmapped) -> map
                                  NULL to KSEG0 phys0 mirror 0x80000000
                                  at the 8 unchecked-deref sites
  H10 (mergeLast8 audit T251) overlay/world/sector_frustum_dl.c :
                                  mesh_entry_vertex_load info[] must live
                                  on the guest heap, not the host stack:
                                  nodes store (u32)&info[i] into guest
                                  cells, which truncates a host-stack VA
                                  (main-thread stack 0x7fff...) lossily
  H11 (merge4r audit T252) overlay/world/sector_tiles_2.c :
                                  dl_face_packet_emit DL cursor must be
                                  bounded to its BSS buffer region
                                  (gameplay ..0x40074568, mesh
                                  ..0x40076558, re-derived from unified
                                  data_symbols.S/linker); overflow packet
                                  dropped (multi_w_4006dc80 += count)
  H12 (merge4r audit T253) main/gfx/dl_renderer.c :
                                  dl_chunk_pop empty freelist (pp==0,
                                  reclaim finds none) must alias phys0
                                  chunk/next instead of host-NULL deref
  H13 (merge4r audit T254) 4 TUs: unchecked latch_w_4007b888 derefs
                                  (actor_input_poll_tick,
                                  sith_ai_owner_accessors,
                                  sithCog_ProcessCogs via sithCog.c,
                                  sithPathMove Skip/MoveToFrame) ->
                                  NULL latch aliases phys0 0x80000000
  H14 (merge4r audit T255) overlay/sys/named_res.c :
                                  lookup_bitflag_gather_13 NULL slot
                                  entry (get_slot_entry_if_desc_flag1
                                  returns 0) -> phys0 alias at entry+2
"""
import argparse
import glob
import os
import re
import shutil
import sys


OSDEVMGR_OLD = (
    "    s32 (*dma)(s32, u32, void *, u32);\n"
    "    s32 (*edma)(OSPiHandle *, s32, u32, void *, u32);"
)
OSDEVMGR_NEW = (
    "    u32 dma; /* [pc_port H1] 4B guest layout (sizeof(OSDevMgr)==28) */\n"
    "    u32 edma;"
)

RUNNING_THREAD_FILES = {
    "main/gfx/coldtbl_tex.c",
    "main/gfx/dl_renderer.c",
    "main/sys/engine_task.c",
    "main/sys/mode_launch.c",
    "overlay/gfx/scene_mutex_dyn_task.c",
}


def transform_file(rel: str, text: str):
    fired = []

    # H1: libultra/io/pimgr.c
    if rel == "libultra/io/pimgr.c":
        if OSDEVMGR_OLD in text:
            text = text.replace(OSDEVMGR_OLD, OSDEVMGR_NEW)
            fired.append("H1-devmgr-4B")
        for old, new, tag in (
            (
                "OSDevMgr __osPiDevMgr = { 0 };\n",
                "/* [pc_port H1] __osPiDevMgr bound in guest mirror @0x400479A0 */\n",
                "H1-drop-bss-devmgr",
            ),
            (
                "static OSMesgQueue piEventQueue ;",
                "OSMesgQueue piEventQueue; /* [pc_port H1] exported for host PI poller */",
                "H1-export-piEventQueue",
            ),
            (
                "u32 __osCurrentHandle[2] = { (u32)&CartRomHandle, (u32)&LeoDiskHandle };",
                "u32 __osCurrentHandle[2]; /* [pc_port H1] ctor-initialized on LP64 */\n"
                "__attribute__((constructor)) static void pc_init_current_handle(void) {\n"
                "    __osCurrentHandle[0] = (u32)(unsigned long)&CartRomHandle;\n"
                "    __osCurrentHandle[1] = (u32)(unsigned long)&LeoDiskHandle;\n"
                "}",
                "H1-ctor-current-handle",
            ),
            (
                "    __osPiDevMgr.dma = osPiRawStartDma;\n"
                "    __osPiDevMgr.edma = osEPiRawStartDma;",
                "    __osPiDevMgr.dma = (u32)(unsigned long)osPiRawStartDma;\n"
                "    __osPiDevMgr.edma = (u32)(unsigned long)osEPiRawStartDma;",
                "H1-dma-cast",
            ),
        ):
            assert old in text, f"H1 anchor missing in {rel}: {old!r}"
            text = text.replace(old, new, 1)
            fired.append(tag)

    # H2: libultra/io/devmgr.c
    if rel == "libultra/io/devmgr.c":
        assert OSDEVMGR_OLD in text, f"H2 OSDevMgr missing in {rel}"
        text = text.replace(OSDEVMGR_OLD, OSDEVMGR_NEW)
        for old, new in (
            (
                "ret = dm->dma(",
                "ret = ((s32 (*)(s32, u32, void *, u32))(unsigned long)dm->dma)(",
            ),
            (
                "ret = dm->edma(",
                "ret = ((s32 (*)(OSPiHandle *, s32, u32, void *, u32))(unsigned long)dm->edma)(",
            ),
        ):
            assert old in text, f"H2 call anchor missing in {rel}: {old!r}"
            text = text.replace(old, new)
        fired.append("H2-devmgr-4B")

    # H3: libultra/io/vimgr.c
    if rel == "libultra/io/vimgr.c":
        assert OSDEVMGR_OLD in text, f"H3 OSDevMgr missing in {rel}"
        text = text.replace(OSDEVMGR_OLD, OSDEVMGR_NEW)
        fired.append("H3-devmgr-4B")

    # H4: libultra/os/timerintr.c
    if rel == "libultra/os/timerintr.c":
        old = "u32 __osTimerList = (u32)&__osBaseTimer;"
        new = (
            "u32 __osTimerList; /* [pc_port H4] ctor-initialized on LP64 */\n"
            "__attribute__((constructor)) static void pc_init_timer_list(void) {\n"
            "    __osTimerList = (u32)(unsigned long)&__osBaseTimer;\n"
            "}"
        )
        assert old in text, f"H4 anchor missing in {rel}"
        text = text.replace(old, new, 1)
        fired.append("H4-ctor-timerlist")

    # H5: per-host-thread TLS identity for os_running_thread reads
    #     + SMP unlock-order fix for Factor 5's recursive message-queue mutexes
    #     (on N64 UP, sync_release/os_send_mesg before zeroing depth/owner was
    #     safe; on multi-core host pthreads a woken waiter can acquire the
    #     mutex and have its owner/depth clobbered to 0 by the unlocker).
    if rel in RUNNING_THREAD_FILES:
        out_lines = []
        n83 = 0
        for ln in text.split("\n"):
            if re.search(r"\bextern\b.*\bos_running_thread\s*;", ln):
                out_lines.append(ln)
                continue
            ln2, cnt = re.subn(r"\bos_running_thread\b", "pc_hle_running_thread()", ln)
            n83 += cnt
            out_lines.append(ln2)
        if n83:
            text = "\n".join(out_lines)
            fired.append(f"H5-tls-tid(x{n83})")
        if rel == "overlay/gfx/scene_mutex_dyn_task.c":
            old_u = (
                "    osSendMesg(((s32)&dyn_task_msgq),0,0);\n"
                "    scene_mutex_depth_w = 0;\n"
                "    scene_mutex_owner_tcb_w = 0;"
            )
            new_u = (
                "    scene_mutex_depth_w = 0; /* [pc_port H5] SMP unlock order */\n"
                "    scene_mutex_owner_tcb_w = 0;\n"
                "    __sync_synchronize();\n"
                "    osSendMesg(((s32)&dyn_task_msgq),0,0);"
            )
            assert old_u in text, f"H5 scene_mutex_unlock anchor missing in {rel}"
            text = text.replace(old_u, new_u, 1)
            fired.append("H5-smp-scene-unlock")
        if rel == "main/gfx/dl_renderer.c":
            dl_unlocks = [
                (
                    "        osSendMesg(&resource_mgr_port, 0, 0);\n"
                    "        dl_mutex_recursion_count = 0;\n"
                    "        dl_mutex_owner_tcb_w = 0;",
                    "        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */\n"
                    "        dl_mutex_owner_tcb_w = 0;\n"
                    "        __sync_synchronize();\n"
                    "        osSendMesg(&resource_mgr_port, 0, 0);",
                    2,
                ),
                (
                    "            osSendMesg(&resource_mgr_port, 0, 0);\n"
                    "            dl_mutex_recursion_count = 0;\n"
                    "            dl_mutex_owner_tcb_w = 0;",
                    "            dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */\n"
                    "            dl_mutex_owner_tcb_w = 0;\n"
                    "            __sync_synchronize();\n"
                    "            osSendMesg(&resource_mgr_port, 0, 0);",
                    1,
                ),
                (
                    "        osSendMesg(((s32 *)(&resource_mgr_port)), 0, 0);\n"
                    "        dl_mutex_recursion_count = 0;\n"
                    "        dl_mutex_owner_tcb_w = 0;",
                    "        dl_mutex_recursion_count = 0; /* [pc_port H5] SMP unlock order */\n"
                    "        dl_mutex_owner_tcb_w = 0;\n"
                    "        __sync_synchronize();\n"
                    "        osSendMesg(((s32 *)(&resource_mgr_port)), 0, 0);",
                    1,
                ),
            ]
            n_smp = 0
            for old_u, new_u, expected in dl_unlocks:
                cnt_u = text.count(old_u)
                assert cnt_u == expected, f"H5 dl_mutex unlock expected {expected}, got {cnt_u}"
                text = text.replace(old_u, new_u)
                n_smp += cnt_u
            fired.append(f"H5-smp-dl-unlock(x{n_smp})")

    # H6: MusyX 2-arg hwAddInput SysV ABI forward + studio alloc clamp
    if rel == "musyx/runtime/snd_synthapi.c":
        for old, new in (
            (
                "extern void hwAddInput(s32);",
                "extern void hwAddInput(s32, void *); /* [pc_port H6] */",
            ),
            (
                "void sndAddStudioInput(u8 inputByte)",
                "void sndAddStudioInput(u8 inputByte, void *in) /* [pc_port H6] */",
            ),
            (
                "    hwAddInput(inputByte);",
                "    hwAddInput(inputByte, in);",
            ),
            (
                "void synthAddStudioInput(u8 studioByteForward)",
                "void synthAddStudioInput(u8 studioByteForward, void *in) /* [pc_port H6] */",
            ),
            (
                "  hwAddInput(studioByteForward);",
                "  hwAddInput(studioByteForward, in);",
            ),
        ):
            assert old in text, f"H6 anchor missing in {rel}: {old!r}"
            text = text.replace(old, new, 1)
        fired.append("H6-hwAddInput-2arg")

    if rel == "musyx/runtime/hw_init.c":
        for old, new in (
            (
                "extern int hwAllocStudioBuf();",
                "extern void hwAllocStudioBuf(u8, void *); /* [pc_port H6] */",
            ),
            (
                "void hwAddInput(u8 forwarded_studio_input_arg)",
                "void hwAddInput(u8 forwarded_studio_input_arg, void *in) /* [pc_port H6] */",
            ),
            (
                "  hwAllocStudioBuf(forwarded_studio_input_arg);",
                "  hwAllocStudioBuf(forwarded_studio_input_arg, in);",
            ),
        ):
            assert old in text, f"H6 anchor missing in {rel}: {old!r}"
            text = text.replace(old, new, 1)
        fired.append("H6-hwAddInput-2arg")

    if rel == "musyx/runtime/hardware_cache.c":
        old_decl = "extern u32 msx_hw_studio_bases[4];"
        new_decl = old_decl + "\nextern u32 msx_hw_studio_lens[4]; /* [pc_port H6] */"
        old_zero = (
            "        mem_zero_dcache(F5_PTR(void, obj->buf_base), n * 2);\n"
            "        os_writeback_dcache(F5_PTR(void, obj->buf_base), n * 2);"
        )
        new_zero = (
            "        { u32 _nz = (msx_hw_studio_lens[idx] != 0 && n > msx_hw_studio_lens[idx])"
            " ? msx_hw_studio_lens[idx] * 2 : n * 2; /* [pc_port H6] */\n"
            "        mem_zero_dcache(F5_PTR(void, obj->buf_base), _nz);\n"
            "        os_writeback_dcache(F5_PTR(void, obj->buf_base), _nz); }"
        )
        assert old_decl in text and old_zero in text, f"H6 anchor missing in {rel}"
        text = text.replace(old_decl, new_decl, 1).replace(old_zero, new_zero, 1)
        fired.append("H6-studio-zero-clamp")

    # H7: heap reinit signed pin-carve guard and pin-span reserve continuation
    if rel == "main/io/heap.c":
        old_91 = "            if ((avail - sz) >= 0x21U)"
        new_91 = "            if (((s32)(avail - sz)) >= 0x21) /* [pc_port H7] signed pin-carve guard */"
        old_123 = "  g_heap_region_secondary_head = 0;\n  heap_region_tertiary_pp = 0;\n}"
        new_123 = (
            "  { /* [pc_port H7] pin-span reserve continuation for remaining free blocks */\n"
            "    u32 _pi;\n"
            "    for (_pi = 0; _pi < descCountWord; _pi++) {\n"
            "      u32 _plo = (u32)(unsigned long)pPinEntries[_pi].block_ptr;\n"
            "      u32 _phi = _plo + ((pPinEntries[_pi].size + 0xF) & (~0xF));\n"
            "      HeapBlockHdr *_b = (HeapBlockHdr *)(unsigned long)*head_pp;\n"
            "      while (!(_b->flags & 8)) {\n"
            "        u32 _bpay = (u32)(unsigned long)_b + 0x10;\n"
            "        u32 _bend = _bpay + _b->size;\n"
            "        if ((_b->flags & 1) && _bend > _plo && _bpay < _phi) {\n"
            "          u32 _pend = _bend < _phi ? _bend : _phi;\n"
            "          if (_bpay < _plo) {\n"
            "            HeapBlockHdr *_pb = (HeapBlockHdr *)(unsigned long)(_plo - 0x10);\n"
            "            _b->size = (_plo - 0x10) - (u32)(unsigned long)_b - 0x10;\n"
            "            _pb->flags = 6; _pb->tag = 0; _pb->size = _pend - _plo;\n"
            "            if (_bend > _phi && (_bend - _phi) >= 0x10) {\n"
            "              HeapBlockHdr *_rb = (HeapBlockHdr *)(unsigned long)_phi;\n"
            "              _rb->flags = 1; _rb->tag = 0; _rb->size = _bend - _phi - 0x10;\n"
            "            } else if (_bend > _phi) { _pb->size = _bend - _plo; }\n"
            "          } else {\n"
            "            _b->flags = 6; _b->tag = 0; _b->size = _pend - _bpay;\n"
            "            if (_bend > _phi && (_bend - _phi) >= 0x10) {\n"
            "              HeapBlockHdr *_rb = (HeapBlockHdr *)(unsigned long)_phi;\n"
            "              _rb->flags = 1; _rb->tag = 0; _rb->size = _bend - _phi - 0x10;\n"
            "            } else if (_bend > _phi) { _b->size = _bend - _bpay; }\n"
            "          }\n"
            "        }\n"
            "        _b = (HeapBlockHdr *)(unsigned long)_bend;\n"
            "      }\n"
            "    }\n"
            "  }\n"
            + old_123
        )
        assert old_91 in text and old_123 in text, f"H7 anchor missing in {rel}"
        # Replace ONLY the occurrence inside heap_region_reinit_and_reserve_descs (2nd occurrence after heap_region_init_reserve_desc_blocks)
        idx_reinit = text.find("void heap_region_reinit_and_reserve_descs")
        idx_91 = text.find(old_91, idx_reinit)
        assert idx_reinit >= 0 and idx_91 >= 0, "H7 reinit pin-carve guard not found"
        text = text[:idx_91] + new_91 + text[idx_91 + len(old_91):]
        idx_123 = text.find(old_123, idx_reinit)
        assert idx_123 >= 0, "H7 reinit epilogue not found"
        text = text[:idx_123] + new_123 + text[idx_123 + len(old_123):]
        fired.append("H7-heap-reinit")

    # H8: coldtbl_reclaim_one skip block-less in-flight node
    if rel == "main/gfx/coldtbl_tex.c":
        old = "if (cur->age != 0 && cur->pinned == 0 && (best == 0 || cur->age >= best->age)) {"
        new = "if (cur->age != 0 && cur->pinned == 0 && cur->block_ptr != 0 && (best == 0 || cur->age >= best->age)) { /* [pc_port H8] */"
        assert old in text, f"H8 anchor missing in {rel}"
        text = text.replace(old, new, 1)
        fired.append("H8-reclaim-nonnull-block")

    # H9 (T250, carried from master phase4q): NULL thing-slot phys-low
    # semantics. find_slot* helpers in sithThingSlot_4.c return 0 when the
    # thing has flag 0x100 set but no slot-table entry yet (normal before
    # any allocator ran; GT master phase4q at first dl_face emit via
    # mesh_entry_vertex_load). Retail lw/sw off($zero) reads/writes phys-low
    # RDRAM; host VA0 is unmapped. Map NULL -> 0x80000000 (KSEG0 phys0
    # mirror alias in pc_guestmem.c) at the 8 unchecked-deref sites.
    # Checked-NULL sites (clear paths `if (slot != 0)`) untouched.
    # TRANSFORM-ONLY: an explicit check in Tier-1 C would change retail
    # bytes (rom_match untouched, VERIFY stays GREEN by construction).
    if rel == "overlay/sith/world/sithSurfaceOverrides.c":
        _phys0 = "(unsigned int)0x80000000u"
        _t250_sites = [
            ("        SurfOverrideSlot *slot = find_slot(thingSlotPtr);",
             "        SurfOverrideSlot *slot = find_slot(thingSlotPtr); if (slot == 0) slot = F5_PTR(SurfOverrideSlot, 0x80000000u); /* [pc_port H9/T250] NULL-slot -> phys0 alias (retail lw 8(0)) */"),
            ("    slot->mode_code_u8 = 0;\n    if (key != slot->cur_mat_idx) {",
             "    if (slot == 0) slot = (SlotEntry_SithWorld *)%s; /* [pc_port H9/T250] NULL-slot -> phys0 alias */\n    slot->mode_code_u8 = 0;\n    if (key != slot->cur_mat_idx) {" % _phys0),
            ("        slot = get_or_alloc_wall_cel_override_slot(pThing);\n        prev = slot->active_flags;",
             "        slot = get_or_alloc_wall_cel_override_slot(pThing); if (slot == 0) slot = (SithSlotField6Entry *)%s; /* [pc_port H9/T250] NULL-slot -> phys0 alias */\n        prev = slot->active_flags;" % _phys0),
            ("        slot = get_or_alloc_geo_mode_override_slot(pThing);\n        prev = slot->slot_c_value_s32;",
             "        slot = get_or_alloc_geo_mode_override_slot(pThing); if (slot == 0) slot = (SithSlotFieldCEntry *)%s; /* [pc_port H9/T250] NULL-slot -> phys0 alias */\n        prev = slot->slot_c_value_s32;" % _phys0),
            ("        slot = get_or_alloc_light_mode_override_slot(pThing);\n        v = slot->id_long;",
             "        slot = get_or_alloc_light_mode_override_slot(pThing); if (slot == 0) slot = (SithSlotFlagBit0Entry *)%s; /* [pc_port H9/T250] NULL-slot -> phys0 alias */\n        v = slot->id_long;" % _phys0),
            ("        return find_geo_mode_override_slot_for_get(thingSlotPtr)->geo_mode;",
             "        { SurfOverrideSlot *_sl250 = find_geo_mode_override_slot_for_get(thingSlotPtr); return (_sl250 ? _sl250 : F5_PTR(SurfOverrideSlot, 0x80000000u))->geo_mode; } /* [pc_port H9/T250] NULL-slot -> phys0 alias (retail lw 0xC(0)) */"),
            ("    if (*thingSlotPtr & 0x100) {\n        if (find_light_mode_override_slot_for_get(thingSlotPtr)->flags & 1) {",
             "    if (*thingSlotPtr & 0x100) {\n        SurfOverrideSlot *_sl250 = find_light_mode_override_slot_for_get(thingSlotPtr); if ((_sl250 ? _sl250 : F5_PTR(SurfOverrideSlot, 0x80000000u))->flags & 1) { /* [pc_port H9/T250] NULL-slot -> phys0 alias (retail lw 8(0)) */"),
            ("        return find_wall_cel_override_slot_for_get(thingSlotPtr)->cel_off;",
             "        { SurfOverrideSlot *_sl250 = find_wall_cel_override_slot_for_get(thingSlotPtr); return (_sl250 ? _sl250 : F5_PTR(SurfOverrideSlot, 0x80000000u))->cel_off; } /* [pc_port H9/T250] NULL-slot -> phys0 alias (retail lbu 6(0)) */"),
        ]
        for _o250, _n250 in _t250_sites:
            assert text.count(_o250) == 1, f"H9/T250 anchor not unique ({text.count(_o250)}x): {_o250[:60]}"
            text = text.replace(_o250, _n250, 1)
            fired.append("H9-T250-nullslot-phys0")

    # H10 (T251, carried from master phase4q): mesh_entry_vertex_load's
    # SubInfo info[4] must be guest-heap allocated. The retail body stores
    # (u32)&info[i] into node guest cells (f20); on a host-stack-resident
    # info[] that truncates the VA (0x7fffdeffxxxx -> 0xdeffxxxx on the
    # main thread; only lossless on <2GiB guest-thread stacks). Guest-heap
    # info is lossless in the u32 guest VA space. Freed before return.
    if rel == "overlay/world/sector_frustum_dl.c":
        _a1 = "    SubInfo info[4];"
        _n1 = "    SubInfo *info = 0; /* [pc_port H10/T251] guest-heap info (was host stack; (u32)&info[i] truncates host-stack VA) */"
        assert text.count(_a1) == 1, "H10/T251 info decl anchor"
        text = text.replace(_a1, _n1, 1)
        _a2 = "    mem_zero_dcache(info, 0x20);\n"
        assert text.count(_a2) == 1, "H10/T251 memzero anchor"
        text = text.replace(_a2, "", 1)
        _a3 = ("    if (g_mesh_vtx_color_uv_buf == 0) {\n        return 0;\n    }\n")
        _n3 = (_a3
               + "    info = (SubInfo *)(u32)heap_alloc(0x20, 0); /* [pc_port H10/T251] */\n"
               + "    if (info == 0) {\n"
               + "        heap_free((void *)g_mesh_vtx_color_uv_buf);\n"
               + "        return 0;\n"
               + "    }\n"
               + "    mem_zero_dcache(info, 0x20);\n")
        assert text.count(_a3) == 1, "H10/T251 alloc-check anchor"
        text = text.replace(_a3, _n3, 1)
        _a4 = "    heap_free((void *)g_mesh_vtx_color_uv_buf);\n    return 1;\n}"
        _n4 = "    heap_free((void *)g_mesh_vtx_color_uv_buf);\n    heap_free(info); /* [pc_port H10/T251] retail stack free */\n    return 1;\n}"
        assert text.count(_a4) == 1, "H10/T251 free anchor"
        text = text.replace(_a4, _n4, 1)
        fired.append("H10-T251-guestheap-info")

    # H11 (T252, carried from pcPortPhase4r): dl_face DL-cursor overflow.
    # GT (phase4r, gdb watchpoint on rs3d_draw_slot_idx + dl_face store GT):
    # entry idx40 (191 faces, ~55KB DL) overflows the gameplay buffer region
    # (gameplay_dyn_word_value 0x40070568 .. mesh_entry_vertex_word_value
    # 0x40074568); p_col[i].b byte store lands at rs3d_draw_slot_idx+2
    # writing 0xEB: host-LE cell 0xFFEBFFFF (-1310721), accum[idx] exits the
    # guestmem mirror -> SIGSEGV. Retail BE reads 0xFFFFEBFF (-5121), still
    # in-BSS (tolerated). Region ends re-derived in unified tree from
    # data_symbols.S:1240/1566/2190 + linker/symbol_addrs.ld:3204-3207
    # (identical values). Drop (no write/count) any packet exceeding its
    # region; multi_w_4006dc80 still advances by count (idx==0x7FF
    # early-path precedent). TRANSFORM-ONLY (Tier-1 bytes unchanged).
    if rel == "overlay/world/sector_frustum_dl.c":
        _o252 = "    total_words = off_uv + count;\n    out[0] = hi | 0x854;"
        _n252 = ("    total_words = off_uv + count;\n"
                 "    { u32 _addr252 = (u32)(unsigned int)(void *)out; u32 _lim252 = (_addr252 < 0x40070568u) ? 0xFFFFFFFFu : ((_addr252 < 0x40074568u) ? 0x40074568u : 0x40076558u); if (_addr252 + (u32)total_words * 4u > _lim252) { g_mesh_face_idx_cursor += count; return; } } /* [pc_port H11/T252] DL region bound (phase4r R-4q-1 GT: 55KB DL overflow byte-wrote rs3d_draw_slot_idx+2, LE-amplified index exited mirror; retail BE -5121 in-BSS tolerated) */\n"
                 "    out[0] = hi | 0x854;")
        assert text.count(_o252) == 1, f"H11/T252 anchor not unique ({text.count(_o252)}x)"
        text = text.replace(_o252, _n252, 1)
        fired.append("H11-T252-dl-region-bound")

    # H12 (T253, carried from pcPortPhase4r): dl_chunk_pop empty-freelist
    # deref. GT (phase4r, post-T252): freelist_pp=0, free_count=0,
    # coldtbl_reclaim_one finds no eligible node (only in-flight block), so
    # `((DisplayListChunk*)(u32)dl_arena_freelist_pp)->next` derefs host
    # NULL. Retail lw 0($zero) reads phys-low RDRAM (tolerated). Unified
    # spelling differs from store pipeline (typed next/prev F5Ptr32).
    # TRANSFORM-ONLY.
    if rel == "main/gfx/dl_renderer.c":
        _o253 = "    dl_arena_freelist_pp = F5_PTR(DisplayListChunk, dl_arena_freelist_pp)->next;"
        _n253 = ("    if (c == 0) c = (DisplayListChunk *)(unsigned int)0x80000000u; /* [pc_port H12/T253] empty pop -> phys0 alias chunk (retail lw 0(0) tolerated) */\n"
                 "    dl_arena_freelist_pp = F5_PTR(DisplayListChunk, dl_arena_freelist_pp ? dl_arena_freelist_pp : 0x80000000u)->next; /* [pc_port H12/T253] guest next@+0, phys0 alias when empty */")
        assert text.count(_o253) == 1, f"H12/T253 anchor not unique ({text.count(_o253)}x)"
        text = text.replace(_o253, _n253, 1)
        fired.append("H12-T253-chunkpop-phys0")

    # H13 (T254, carried from pcPortPhase4r): unchecked
    # latch_w_4007b888 derefs at +4/+5. GT (phase4r, post-T253): cell==0
    # at cursor_b_4004d05c==-1 (demo segment-end); retail lbu 4/5($zero)
    # phys-low tolerated. Census in unified tree (word-boundary
    # latch_w_4007b888): 5 unchecked sites in 4 TUs fixed here; checked
    # sites untouched (sithCog.c:860 `if (latch_w_4007b888 != 0)`,
    # get_latched_rec/is_latch_* callees). sithCog.c unified spelling
    # lacks the store pipeline's (unsigned int) cast -- anchor adapted.
    # TRANSFORM-ONLY.
    _t254_sites = {
        "overlay/actor_input_poll_tick.c": [
            ("(((ActorInputModeLatch *)g_sithCog_pUiControlCog)->cutscene_skip_latch == 0 || ((ActorInputModeLatch *)g_sithCog_pUiControlCog)->mode_code_u8 != 0x1D)",
             "(((ActorInputModeLatch *)(g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u))->cutscene_skip_latch == 0 || ((ActorInputModeLatch *)(g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u))->mode_code_u8 != 0x1D) /* [pc_port H13/T254] NULL latch -> phys0 alias (retail lbu 4/5(0)) */"),
        ],
        "overlay/sith/ai/sith_ai_owner_accessors.c": [
            ("(F5_PTR(SithCogMsgNode, g_sithCog_pUiControlCog)->active_state != 0) && (F5_PTR(SithCogMsgNode, g_sithCog_pUiControlCog)->mode_code == 0x1D)",
             "(F5_PTR(SithCogMsgNode, g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u)->active_state != 0) && (F5_PTR(SithCogMsgNode, g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u)->mode_code == 0x1D) /* [pc_port H13/T254] NULL latch -> phys0 alias */"),
        ],
        "overlay/sith/cog/sithCog.c": [
            ("((F5_PTR(SithCogMsgNode, g_sithCog_pUiControlCog)->active_state == 0 || F5_PTR(SithCogMsgNode, g_sithCog_pUiControlCog)->mode_code != 0x1d) &&",
             "((F5_PTR(SithCogMsgNode, g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u)->active_state == 0 || F5_PTR(SithCogMsgNode, g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u)->mode_code != 0x1d) && /* [pc_port H13/T254] NULL latch -> phys0 alias */"),
        ],
        "overlay/sith/engine/sithPathMove.c": [
            ("if (sithCog_cutsceneSkipCountdown != -1 || (((ActorInputModeLatch *)g_sithCog_pUiControlCog)->cutscene_skip_latch != 0 && ((ActorInputModeLatch *)g_sithCog_pUiControlCog)->mode_code_u8 == 0x1D)) {",
             "if (sithCog_cutsceneSkipCountdown != -1 || (((ActorInputModeLatch *)(g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u))->cutscene_skip_latch != 0 && ((ActorInputModeLatch *)(g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u))->mode_code_u8 == 0x1D)) { /* [pc_port H13/T254] NULL latch -> phys0 alias */"),
            ("else if (((ActorInputModeLatch *)g_sithCog_pUiControlCog)->cutscene_skip_latch != 0 && ((ActorInputModeLatch *)g_sithCog_pUiControlCog)->mode_code_u8 == 0x1D)",
             "else if (((ActorInputModeLatch *)(g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u))->cutscene_skip_latch != 0 && ((ActorInputModeLatch *)(g_sithCog_pUiControlCog ? g_sithCog_pUiControlCog : 0x80000000u))->mode_code_u8 == 0x1D) /* [pc_port H13/T254] NULL latch -> phys0 alias */"),
        ],
    }
    for _o254, _n254 in _t254_sites.get(rel, []):
        assert text.count(_o254) == 1, f"H13/T254 anchor not unique in {rel} ({text.count(_o254)}x): {_o254[:60]}"
        text = text.replace(_o254, _n254, 1)
        fired.append("H13-T254-latch-phys0")

    # H14 (T255, carried from pcPortPhase4r): get_slot_entry_if_desc_flag1
    # returns NULL (desc flag1 clear / slot_state_tbl_ptr==0); sole caller
    # lookup_bitflag_gather_13 derefs entry+2 unchecked. GT (phase4r,
    # post-T254, world_ctx_teardown_all): entry=0 SIGSEGV; retail
    # lbu 2($zero) phys-low tolerated. Unified spelling casts via (u32).
    # TRANSFORM-ONLY.
    if rel == "overlay/sys/named_res.c":
        _o255 = "    g_hud_slot_present_flags[idx] = (entry[2] >> 3) & 1;"
        _n255 = "    g_hud_slot_present_flags[idx] = ((entry ? entry : F5_PTR(u8, 0x80000000u))[2] >> 3) & 1; /* [pc_port H14/T255] NULL slot entry -> phys0 alias (retail lbu 2(0)) */"
        assert text.count(_o255) == 1, f"H14/T255 anchor not unique ({text.count(_o255)}x)"
        text = text.replace(_o255, _n255, 1)
        fired.append("H14-T255-lookupbitflag-phys0")

    # H15 (ws4Gameplay T256 candidate): simple_quad.c waypoint_trail_alloc
    # tex_id_packed endianness. Retail BE store of (tex_idx<<16) puts
    # tex_idx bytes at record offset +0; host LE store of the same u32
    # puts them at +2, so byte/u16-view DL consumers read texmat_table[0]
    # (polyline trails sample tex 0). Store tex_idx in the low halfword
    # VALUE so LE memory bytes match retail BE bytes. TRANSFORM-ONLY.
    # Census: sole tex_id_packed writer corpus-wide; same-shape
    # tex_idx_word<<16 writers (hob_submesh_grid_node.c:137,
    # scene_bundle_geom.c:144/174/948) NOT changed -- consumer extraction
    # unverified, owed residual (ws4Gameplay FINDINGS).
    if rel == "overlay/gfx/simple_quad.c":
        _o256 = "sac->tex_id_packed = ((u32) ((WpRenderEntry *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries), void))[wp_id].tex_idx) << 16;"
        _n256 = "sac->tex_id_packed = (u32) ((WpRenderEntry *)F5_PTR_LOAD(&(F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries), void))[wp_id].tex_idx; /* [pc_port H15] LE bytes == retail BE bytes (tex<<16 BE-placed); <<16 LE sampled texmat_table[0] */"
        assert text.count(_o256) == 1, f"H15 anchor not unique ({text.count(_o256)}x)"
        text = text.replace(_o256, _n256, 1)
        fired.append("H15-texidpacked-lebytes")

    # H16 (ws4Gameplay): sithThingTransformAttach.c:140 drops the pThing
    # argument to sithThing_DetachThing() (declared `extern void f()` in
    # Tier-1; retail MIPS passes pThing in $a0 regardless). Host SysV
    # compiled with the empty prototype reads garbage register. Census:
    # sole dropped-arg DetachThing callsite corpus-wide (all other
    # callers pass their thing pointer). TRANSFORM-ONLY.
    if rel == "overlay/sith/world/sithThingTransformAttach.c":
        _o257 = "      sithThing_DetachThing();"
        _n257 = "      sithThing_DetachThing(pThing); /* [pc_port H16] restore dropped $a0 arg (retail passes pThing; empty-proto call read garbage SysV register) */"
        assert text.count(_o257) == 1, f"H16 anchor not unique ({text.count(_o257)}x)"
        text = text.replace(_o257, _n257, 1)
        fired.append("H16-detachthing-arg")

    # H17 (ws4Gameplay): osContGetReadData button u16 BE/LE swap.
    # readformat.button is a u16 struct-cast over PIF recv bytes
    # [btn_hi,btn_lo,...]; retail BE reads the libultra mask, host LE
    # reads it byte-swapped (START 0x1000 -> 0x0010, GT gdb finish
    # input_pressed_buttons: 0x10/0x80), so frontend masks (0x9000
    # A|START etc in title_caption_frontend) never match and the title
    # menu can never commit. Census: sole u16-struct-cast PIF field
    # (OSContStatus.type is u8 typel/typeh in controller.c; ram rd/wr
    # formats are u8-only). TRANSFORM-ONLY.
    if rel == "libultra/io/contreaddata.c":
        _o258 = "        data->button = readformat.button;"
        _n258 = "        data->button = (u16)((readformat.button << 8) | (readformat.button >> 8)); /* [pc_port H17] PIF recv button BE u16 -> host mask (LE struct-cast swaps; GT: START seen as 0x10, title 0x9000-mask never matched) */"
        assert text.count(_o258) == 1, f"H17 anchor not unique ({text.count(_o258)}x)"
        text = text.replace(_o258, _n258, 1)
        fired.append("H17-contread-button-bswap16")

    return text, fired


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "--src",
        default=os.path.normpath(os.path.join(here, "../../decomp/src/matching")),
    )
    ap.add_argument(
        "--out",
        default=os.path.normpath(os.path.join(here, "../src/matched_compat")),
    )
    ap.add_argument(
        "--overwrite-existing",
        action="store_true",
        help="Allow overwriting existing overlays in --out (WARNING: hybrid overlays carry hand-maintained [pc_port] patches)",
    )
    a = ap.parse_args()

    # Emit-only: NEVER delete files in --out. Hand-maintained overlays (e.g.
    # musyx/runtime/stream.c, vi_fb_mode.c) live alongside generated ones, and
    # hybrid overlays (coldtbl_tex.c, dl_renderer.c, heap.c, actor_input_poll_tick.c,
    # sithPathMove.c, named_res.c) carry additional hand-maintained [pc_port] patches
    # beyond the H1-H17 generator rules.
    live_dir = os.path.normpath(os.path.join(here, "../src/matched_compat"))
    if os.path.normpath(os.path.abspath(a.out)) == os.path.abspath(live_dir) and not a.overwrite_existing:
        print(
            "REFUSING to overwrite live pc_port/src/matched_compat directly "
            "(hybrid overlays carry hand-maintained [pc_port] patches; use --out <scratch> "
            "to validate H1-H17 anchors or 3-way merge, or pass --overwrite-existing).",
            file=sys.stderr,
        )
        sys.exit(2)
    os.makedirs(a.out, exist_ok=True)

    written = 0
    for fp in sorted(glob.glob(os.path.join(a.src, "**/*.c"), recursive=True)):
        rel = os.path.relpath(fp, a.src)
        orig = open(fp, "r", errors="replace").read()
        new_text, fired = transform_file(rel, orig)
        if fired:
            dst = os.path.join(a.out, rel)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            with open(dst, "w") as out_f:
                out_f.write(new_text)
            written += 1
            print(f"  {rel:45s} -> {', '.join(fired)}", file=sys.stderr)

    print(
        f"make_compat_copies: emitted {written} minimal host-runtime overlays "
        f"(from 252 unified TUs -> {a.out})",
        file=sys.stderr,
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
