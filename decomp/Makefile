# Standalone N64 Matching ROM Build — Indiana Jones and the Infernal Machine (USA)
# Builds 100% byte-exact retail ROM (MD5 70de1eab508596b6bbefd168b5d07194) from
# 252 unified matched C translation units (2,439 functions) + build-time ROM extraction.
#
# Quick start:
#   make extract ROM=/path/to/"Indiana Jones and the Infernal Machine (USA).z64"
#   make -j3 verify

SHELL := /bin/bash
BUILD := build
EXTRACTED := extracted
ASSETS_DIR ?= $(EXTRACTED)/assets
ROM ?= ../Indiana Jones and the Infernal Machine (USA).z64
PYTHON ?= $(if $(wildcard /opt/venv/bin/python3),/opt/venv/bin/python3,python3)

# Toolchain discovery: honors IJIM_TOOLCHAIN_DIR / TOOLCHAIN_DIR, then Docker default, then local .toolchain
TOOLCHAIN_DIR ?= $(firstword $(wildcard $(IJIM_TOOLCHAIN_DIR) /opt/n64-ijim-toolchain $(abspath ../.toolchain)))
export IJIM_TOOLCHAIN_DIR := $(TOOLCHAIN_DIR)

# Prefer system binutils-mips-linux-gnu; fall back to $(TOOLCHAIN_DIR)/binutils if present
ifneq ($(wildcard $(TOOLCHAIN_DIR)/binutils/usr/bin/mips-linux-gnu-as),)
  BINUTILS := $(TOOLCHAIN_DIR)/binutils/usr/bin
  LIBDIR := $(TOOLCHAIN_DIR)/binutils/usr/lib/x86_64-linux-gnu
  AS := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-as
  LD := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-ld
  OBJCOPY := env LD_LIBRARY_PATH=$(LIBDIR) $(BINUTILS)/mips-linux-gnu-objcopy
else
  AS := mips-linux-gnu-as
  LD := mips-linux-gnu-ld
  OBJCOPY := mips-linux-gnu-objcopy
endif

CC_WRAP := $(PYTHON) tools/sn64_cc_wrap.py
ROM_OUT := $(BUILD)/ijim.z64
PACK_JOBS ?= 3

.PHONY: all extract disasm verify hygiene clean distclean

all: $(ROM_OUT)

extract:
	$(PYTHON) tools/extract_assets.py --rom "$(ROM)" --out-dir $(EXTRACTED)

disasm:
	$(PYTHON) tools/extract_assets.py --rom "$(ROM)" --out-dir $(EXTRACTED) --disasm-only

hygiene:
	$(PYTHON) tools/asm_hygiene_check.py --strict

GAME_OBJS := $(BUILD)/main/main_pre_mod_000.o $(BUILD)/src/sys/engine_boot_main.o $(BUILD)/main/main_pre_mod_001.o $(BUILD)/src/io/heap.o $(BUILD)/main/main_pre_mod_002.o $(BUILD)/src/sys/boot_flags.o $(BUILD)/main/main_pre_mod_003.o $(BUILD)/src/io/pad_event_daemon.o $(BUILD)/src/io/drive_boot_tasks.o $(BUILD)/src/io/drive_mount_ring.o $(BUILD)/main/main_pre_mod_004.o $(BUILD)/src/io/drive_relay_ring.o $(BUILD)/main/main_pre_mod_005.o $(BUILD)/src/io/pak_workbuf.o $(BUILD)/main/main_pre_mod_006.o $(BUILD)/src/sys/engine_task.o $(BUILD)/main/main_pre_mod_007.o $(BUILD)/src/gfx/dl_renderer.o $(BUILD)/src/math/math_lib.o $(BUILD)/main/main_pre_mod_008.o $(BUILD)/src/gfx/rsp_othermode.o $(BUILD)/main/main_pre_mod_009.o $(BUILD)/src/math/math_perspective_string.o $(BUILD)/main/main_pre_mod_010.o $(BUILD)/src/gfx/coldtbl_tex.o $(BUILD)/main/main_pre_mod_011.o $(BUILD)/src/gfx/vi_fb_mode.o $(BUILD)/main/main_pre_mod_012.o $(BUILD)/src/musyx/runtime/seq.o $(BUILD)/main/main_pre_mod_013.o $(BUILD)/src/musyx/runtime/hw_init.o $(BUILD)/main/main_pre_mod_014.o $(BUILD)/src/musyx/runtime/hw_pitch.o $(BUILD)/main/main_pre_mod_015.o $(BUILD)/src/musyx/runtime/synth.o $(BUILD)/main/main_pre_mod_016.o $(BUILD)/src/musyx/runtime/s_data.o $(BUILD)/main/main_pre_mod_017.o $(BUILD)/src/musyx/runtime/snd_service.o $(BUILD)/main/main_pre_mod_018.o $(BUILD)/src/musyx/runtime/snd_midictrl.o $(BUILD)/main/main_pre_mod_019.o $(BUILD)/src/musyx/runtime/synthdata.o $(BUILD)/main/main_pre_mod_020.o $(BUILD)/src/musyx/runtime/synthvoice.o $(BUILD)/main/main_pre_mod_021.o $(BUILD)/src/musyx/runtime/synthmacros.o $(BUILD)/src/musyx/runtime/synthvoice_last.o $(BUILD)/main/main_pre_mod_022.o $(BUILD)/src/musyx/runtime/snd_synthapi.o $(BUILD)/main/main_pre_mod_023.o $(BUILD)/src/musyx/runtime/hardware_cache.o $(BUILD)/main/main_pre_mod_024.o $(BUILD)/src/musyx/runtime/hardware_dsp.o $(BUILD)/main/main_pre_mod_025.o $(BUILD)/src/musyx/runtime/hardware_aux.o $(BUILD)/main/main_pre_mod_026.o $(BUILD)/src/musyx/runtime/hardware_studio.o $(BUILD)/src/musyx/runtime/stream_core.o $(BUILD)/main/main_pre_mod_027.o $(BUILD)/src/musyx/runtime/stream.o $(BUILD)/main/main_pre_mod_028.o $(BUILD)/src/io/stream_dma.o $(BUILD)/main/main_pre_mod_029.o $(BUILD)/src/sys/mode_launch.o $(BUILD)/main/main_pre_mod_030.o $(BUILD)/main/rsp_ucode.o $(BUILD)/src/libultra/io/aisetfreq.o $(BUILD)/src/libultra/io/aisetnextbuf.o $(BUILD)/main/main_post_mod_000.o $(BUILD)/src/libultra/io/ai.o $(BUILD)/main/main_post_mod_001.o $(BUILD)/src/libultra/io/conteeplongread.o $(BUILD)/main/main_post_mod_002.o $(BUILD)/src/libultra/io/conteeplongwrite.o $(BUILD)/main/main_post_mod_003.o $(BUILD)/src/libultra/io/conteepprobe.o $(BUILD)/src/libultra/io/conteepread.o $(BUILD)/src/libultra/io/conteepwrite.o $(BUILD)/main/main_post_mod_004.o $(BUILD)/src/libultra/io/contquery.o $(BUILD)/main/main_post_mod_005.o $(BUILD)/src/libultra/io/contreaddata.o $(BUILD)/src/libultra/io/controller.o $(BUILD)/main/main_post_mod_006.o $(BUILD)/src/libultra/gu/cosf.o $(BUILD)/main/main_post_mod_007.o $(BUILD)/src/libultra/os/createmesgqueue.o $(BUILD)/main/main_post_mod_008.o $(BUILD)/src/libultra/os/createthread.o $(BUILD)/main/main_post_mod_009.o $(BUILD)/src/libultra/os/destroythread.o $(BUILD)/main/main_post_mod_010.o $(BUILD)/src/libultra/os/gettime.o $(BUILD)/main/main_post_mod_011.o $(BUILD)/src/libultra/os/initialize.o $(BUILD)/main/main_post_mod_012.o $(BUILD)/src/libultra/os/jammesg.o $(BUILD)/src/libultra/io/leointerrupt.o $(BUILD)/main/main_post_mod_013.o $(BUILD)/src/libultra/io/epirawdma.o $(BUILD)/main/main_post_mod_014.o $(BUILD)/src/libultra/io/leodiskinit.o $(BUILD)/src/libultra/libc/ll.o $(BUILD)/main/main_post_mod_015.o $(BUILD)/src/libultra/io/motor.o $(BUILD)/main/main_post_mod_016.o $(BUILD)/src/libultra/io/contramread.o $(BUILD)/main/main_post_mod_017.o $(BUILD)/src/libultra/io/contramwrite.o $(BUILD)/main/main_post_mod_018.o $(BUILD)/src/libultra/io/crc.o $(BUILD)/main/main_post_mod_019.o $(BUILD)/src/libultra/io/pfsgetstatus.o $(BUILD)/src/libultra/io/pfsisplug.o $(BUILD)/src/libultra/io/pidma.o $(BUILD)/main/main_post_mod_020.o $(BUILD)/src/libultra/io/pigetcmdq.o $(BUILD)/main/main_post_mod_021.o $(BUILD)/src/libultra/io/pigetstat.o $(BUILD)/main/main_post_mod_022.o $(BUILD)/src/libultra/io/pimgr.o $(BUILD)/main/main_post_mod_023.o $(BUILD)/src/libultra/io/cartrominit.o $(BUILD)/main/main_post_mod_024.o $(BUILD)/src/libultra/io/devmgr.o $(BUILD)/src/libultra/io/epirawread.o $(BUILD)/main/main_post_mod_025.o $(BUILD)/src/libultra/io/epirawwrite.o $(BUILD)/src/libultra/os/getthreadpri.o $(BUILD)/main/main_post_mod_026.o $(BUILD)/src/libultra/io/piacs.o $(BUILD)/src/libultra/io/pirawdma.o $(BUILD)/src/libultra/io/pirawread.o $(BUILD)/main/main_post_mod_027.o $(BUILD)/src/libultra/os/recvmesg.o $(BUILD)/main/main_post_mod_028.o $(BUILD)/src/libultra/os/resetglobalintmask.o $(BUILD)/main/main_post_mod_029.o $(BUILD)/src/libultra/os/sendmesg.o $(BUILD)/main/main_post_mod_030.o $(BUILD)/src/libultra/os/seteventmesg.o $(BUILD)/main/main_post_mod_031.o $(BUILD)/src/libultra/os/setglobalintmask.o $(BUILD)/main/main_post_mod_032.o $(BUILD)/src/libultra/os/setthreadpri.o $(BUILD)/src/libultra/os/settime.o $(BUILD)/main/main_post_mod_033.o $(BUILD)/src/libultra/os/settimer.o $(BUILD)/main/main_post_mod_034.o $(BUILD)/src/libultra/io/siacs.o $(BUILD)/src/libultra/gu/sinf.o $(BUILD)/src/libultra/io/sirawdma.o $(BUILD)/main/main_post_mod_035.o $(BUILD)/src/libultra/io/si.o $(BUILD)/main/main_post_mod_036.o $(BUILD)/src/libultra/io/sirawread.o $(BUILD)/src/libultra/io/sirawwrite.o $(BUILD)/main/main_post_mod_037.o $(BUILD)/src/libultra/io/sp.o $(BUILD)/main/main_post_mod_038.o $(BUILD)/src/libultra/io/sprawdma.o $(BUILD)/main/main_post_mod_039.o $(BUILD)/src/libultra/libc/sprintf.o $(BUILD)/main/main_post_mod_040.o $(BUILD)/src/libultra/io/sptask.o $(BUILD)/main/main_post_mod_041.o $(BUILD)/src/libultra/io/spsetpc.o $(BUILD)/main/main_post_mod_042.o $(BUILD)/src/libultra/io/spsetstat.o $(BUILD)/main/main_post_mod_043.o $(BUILD)/src/libultra/io/sptaskyield.o $(BUILD)/src/libultra/io/sptaskyielded.o $(BUILD)/src/libultra/io/spgetstat.o $(BUILD)/main/main_post_mod_044.o $(BUILD)/src/libultra/os/startthread.o $(BUILD)/src/libultra/os/stopthread.o $(BUILD)/src/libultra/libc/string.o $(BUILD)/main/main_post_mod_045.o $(BUILD)/src/libultra/os/thread.o $(BUILD)/src/libultra/os/timerintr.o $(BUILD)/main/main_post_mod_046.o $(BUILD)/src/libultra/io/viblack.o $(BUILD)/src/libultra/io/vi.o $(BUILD)/main/main_post_mod_047.o $(BUILD)/src/libultra/io/vigetfield.o $(BUILD)/main/main_post_mod_048.o $(BUILD)/src/libultra/io/vimgr.o $(BUILD)/main/main_post_mod_049.o $(BUILD)/src/libultra/io/vigetcurrcontext.o $(BUILD)/main/main_post_mod_050.o $(BUILD)/src/libultra/os/virtualtophysical.o $(BUILD)/main/main_post_mod_051.o $(BUILD)/src/libultra/io/visetevent.o $(BUILD)/main/main_post_mod_052.o $(BUILD)/src/libultra/io/visetmode.o $(BUILD)/main/main_post_mod_053.o $(BUILD)/src/libultra/io/visetspecial.o $(BUILD)/main/main_post_mod_054.o $(BUILD)/src/libultra/io/viswapbuf.o $(BUILD)/src/libultra/io/viswapcontext.o $(BUILD)/main/main_post_mod_055.o $(BUILD)/src/libultra/libc/xprintf.o $(BUILD)/main/main_post_mod_056.o $(BUILD)/src/libultra/libc/xldtob.o $(BUILD)/main/main_post_mod_057.o $(BUILD)/src/libultra/libc/ldiv.o $(BUILD)/main/main_post_mod_058.o $(BUILD)/src/libultra/libc/xlitob.o $(BUILD)/main/main_post_mod_059.o $(BUILD)/src/libultra/os/yieldthread.o $(BUILD)/main/main_post_mod_060.o $(BUILD)/main/main_data_000.o $(BUILD)/main/main_data_001.o $(BUILD)/main/main_data_002.o $(BUILD)/main/main_data_003.o $(BUILD)/main/main_data_004.o $(BUILD)/main/main_data_005.o $(BUILD)/main/main_data_006.o $(BUILD)/main/main_data_007.o $(BUILD)/main/main_data_008.o $(BUILD)/main/main_data_009.o $(BUILD)/main/main_data_010.o $(BUILD)/main/main_data_011.o $(BUILD)/main/main_data_012.o $(BUILD)/main/main_data_013.o $(BUILD)/main/main_data_014.o $(BUILD)/main/main_data_015.o $(BUILD)/main/main_data_016.o $(BUILD)/overlay/ovl_data_000.o $(BUILD)/overlay/ovl_data_001.o $(BUILD)/overlay/ovl_data_002.o $(BUILD)/overlay/ovl_data_003.o $(BUILD)/overlay/ovl_data_004.o $(BUILD)/overlay/ovl_data_005.o $(BUILD)/overlay/ovl_data_006.o $(BUILD)/overlay/ovl_data_007.o $(BUILD)/overlay/ovl_data_008.o $(BUILD)/overlay/ovl_data_009.o $(BUILD)/overlay/ovl_data_010.o $(BUILD)/overlay/ovl_data_011.o $(BUILD)/overlay/ovl_data_012.o $(BUILD)/overlay/ovl_data_013.o $(BUILD)/overlay/ovl_data_014.o $(BUILD)/overlay/ovl_data_015.o $(BUILD)/overlay/ovl_data_016.o $(BUILD)/overlay/ovl_data_017.o $(BUILD)/overlay/ovl_data_018.o $(BUILD)/overlay/ovl_data_019.o $(BUILD)/overlay/ovl_data_020.o $(BUILD)/overlay/ovl_data_021.o $(BUILD)/overlay/ovl_data_022.o $(BUILD)/overlay/ovl_data_023.o $(BUILD)/overlay/ovl_data_024.o $(BUILD)/overlay/ovl_data_025.o $(BUILD)/overlay/ovl_data_026.o $(BUILD)/overlay/ovl_data_027.o $(BUILD)/overlay/ovl_data_028.o $(BUILD)/overlay/ovl_data_029.o $(BUILD)/overlay/ovl_data_030.o $(BUILD)/overlay/ovl_data_031.o $(BUILD)/overlay/ovl_data_032.o $(BUILD)/overlay/ovl_data_033.o $(BUILD)/overlay/ovl_data_034.o $(BUILD)/overlay/ovl_data_035.o $(BUILD)/overlay/ovl_data_036.o $(BUILD)/overlay/ovl_data_037.o $(BUILD)/overlay/ovl_data_038.o $(BUILD)/overlay/ovl_data_039.o $(BUILD)/overlay/ovl_data_040.o $(BUILD)/overlay/ovl_data_041.o $(BUILD)/overlay/ovl_data_042.o $(BUILD)/overlay/ovl_data_043.o $(BUILD)/overlay/ovl_data_044.o $(BUILD)/overlay/ovl_data_045.o $(BUILD)/overlay/ovl_data_046.o $(BUILD)/overlay/ovl_data_047.o $(BUILD)/overlay/ovl_data_048.o $(BUILD)/overlay/ovl_data_049.o $(BUILD)/overlay/ovl_data_050.o $(BUILD)/overlay/ovl_data_051.o $(BUILD)/overlay/ovl_data_052.o $(BUILD)/overlay/ovl_data_053.o $(BUILD)/overlay/ovl_data_054.o $(BUILD)/overlay/ovl_data_055.o $(BUILD)/overlay/ovl_data_056.o $(BUILD)/overlay/ovl_data_057.o $(BUILD)/overlay/ovl_data_058.o $(BUILD)/overlay/ovl_data_059.o $(BUILD)/overlay/ovl_data_060.o $(BUILD)/overlay/ovl_data_061.o $(BUILD)/overlay/ovl_data_062.o $(BUILD)/overlay/ovl_data_063.o $(BUILD)/overlay/ovl_data_064.o $(BUILD)/overlay/ovl_data_065.o $(BUILD)/overlay/ovl_data_066.o $(BUILD)/overlay/ovl_data_067.o $(BUILD)/overlay/ovl_data_068.o $(BUILD)/overlay/ovl_data_069.o $(BUILD)/overlay/ovl_data_070.o $(BUILD)/overlay/ovl_data_071.o $(BUILD)/overlay/ovl_data_072.o $(BUILD)/overlay/ovl_data_073.o $(BUILD)/overlay/ovl_data_074.o $(BUILD)/overlay/ovl_data_075.o $(BUILD)/overlay/ovl_data_076.o $(BUILD)/overlay/ovl_data_077.o $(BUILD)/overlay/ovl_data_078.o $(BUILD)/overlay/ovl_data_079.o $(BUILD)/overlay/ovl_data_080.o $(BUILD)/overlay/ovl_data_081.o $(BUILD)/overlay/ovl_data_082.o $(BUILD)/overlay/ovl_data_083.o $(BUILD)/overlay/ovl_data_084.o $(BUILD)/src/sys/mode5_boot_resource_load.o $(BUILD)/overlay/ovl_mod_000.o $(BUILD)/src/sys/boot_pre_async_load_noop.o $(BUILD)/overlay/ovl_mod_001.o $(BUILD)/src/sys/res_load_by_name.o $(BUILD)/overlay/ovl_mod_002.o $(BUILD)/src/sys/texmat_ramp_helpers.o $(BUILD)/overlay/ovl_mod_003.o $(BUILD)/src/sys/named_res.o $(BUILD)/src/ui/frontend_pad_input_init.o $(BUILD)/overlay/ovl_mod_004.o $(BUILD)/src/sys/keyed_entry.o $(BUILD)/overlay/ovl_mod_005.o $(BUILD)/src/sys/sel_jt8.o $(BUILD)/overlay/ovl_mod_006.o $(BUILD)/src/ui/attract_asset_request.o $(BUILD)/src/gfx/rs3d_hmt_hob_lookup.o $(BUILD)/overlay/ovl_mod_007.o $(BUILD)/src/sys/drive_ring_str_table.o $(BUILD)/overlay/ovl_mod_008.o $(BUILD)/src/fx/rgb_eased.o $(BUILD)/overlay/ovl_mod_009.o $(BUILD)/src/gfx/texmat_block.o $(BUILD)/overlay/ovl_mod_010.o $(BUILD)/src/gfx/scene_record.o $(BUILD)/overlay/ovl_mod_011.o $(BUILD)/src/gfx/tile_refcount.o $(BUILD)/overlay/ovl_mod_012.o $(BUILD)/src/fx/rgb_selector_blend_calc.o $(BUILD)/overlay/ovl_mod_013.o $(BUILD)/src/fx/easing_math.o $(BUILD)/overlay/ovl_mod_014.o $(BUILD)/src/ui/attract_ctx_queue.o $(BUILD)/overlay/ovl_mod_015.o $(BUILD)/src/sys/drive_ring.o $(BUILD)/overlay/ovl_mod_016.o $(BUILD)/src/fx/rect_append_tint.o $(BUILD)/overlay/ovl_mod_017.o $(BUILD)/src/sys/ctrl_block.o $(BUILD)/overlay/ovl_mod_018.o $(BUILD)/src/ui/frontend_options_menu.o $(BUILD)/overlay/ovl_mod_019.o $(BUILD)/src/fx/particle_world.o $(BUILD)/overlay/ovl_mod_020.o $(BUILD)/src/gfx/mesh_ctx.o $(BUILD)/overlay/ovl_mod_021.o $(BUILD)/src/sys/group_entry.o $(BUILD)/overlay/ovl_mod_022.o $(BUILD)/src/gfx/mesh_ctx_lifecycle.o $(BUILD)/overlay/ovl_mod_023.o $(BUILD)/src/fx/thing_shadow.o $(BUILD)/overlay/ovl_mod_024.o $(BUILD)/src/gfx/mesh_sector_glow_emit.o $(BUILD)/overlay/ovl_mod_025.o $(BUILD)/src/ui/hud_value_health_render.o $(BUILD)/overlay/ovl_mod_026.o $(BUILD)/src/sys/sized_ctx.o $(BUILD)/overlay/ovl_mod_027.o $(BUILD)/src/world/sector_tiles.o $(BUILD)/overlay/ovl_mod_028.o $(BUILD)/src/gfx/scene_mutex_dyn_task.o $(BUILD)/src/world/sector_frustum_dl.o $(BUILD)/overlay/ovl_mod_029.o $(BUILD)/src/fx/weapon_muzzle_quad.o $(BUILD)/overlay/ovl_mod_030.o $(BUILD)/src/fx/wpctx_mask.o $(BUILD)/overlay/ovl_mod_031.o $(BUILD)/src/fx/particle_slot_pool.o $(BUILD)/overlay/ovl_mod_032.o $(BUILD)/src/fx/particle_slot.o $(BUILD)/overlay/ovl_mod_033.o $(BUILD)/src/gfx/rs3d_forward.o $(BUILD)/overlay/ovl_mod_034.o $(BUILD)/src/world/world_node_matrix.o $(BUILD)/overlay/ovl_mod_035.o $(BUILD)/src/fx/particle_system.o $(BUILD)/overlay/ovl_mod_036.o $(BUILD)/src/gfx/simple_quad.o $(BUILD)/overlay/ovl_mod_037.o $(BUILD)/src/sys/anim_channel.o $(BUILD)/overlay/ovl_mod_038.o $(BUILD)/src/sys/aux88_link_record_init.o $(BUILD)/src/sys/aux88_record.o $(BUILD)/overlay/ovl_mod_039.o $(BUILD)/src/sys/record_drive.o $(BUILD)/overlay/ovl_mod_040.o $(BUILD)/src/sith/ai/sithAI.o $(BUILD)/overlay/ovl_mod_041.o $(BUILD)/src/sith/ai/sithAIAwareness.o $(BUILD)/overlay/ovl_mod_042.o $(BUILD)/src/sith/ai/sithAIInstinct.o $(BUILD)/overlay/ovl_mod_043.o $(BUILD)/src/sith/ai/sithAIMove.o $(BUILD)/overlay/ovl_mod_044.o $(BUILD)/src/sith/ai/sithAIMoveState.o $(BUILD)/src/sith/ai/sithAIQuetz.o $(BUILD)/overlay/ovl_mod_045.o $(BUILD)/src/sith/ai/sithAIUtil.o $(BUILD)/overlay/ovl_mod_046.o $(BUILD)/src/sith/ai/sithAIWaypoints.o $(BUILD)/overlay/ovl_mod_047.o $(BUILD)/src/sith/engine/sithAnimate.o $(BUILD)/src/sith/world/sithActor.o $(BUILD)/overlay/ovl_mod_048.o $(BUILD)/src/sith/engine/sithCamera.o $(BUILD)/overlay/ovl_mod_049.o $(BUILD)/src/sith/cog/sithCog.o $(BUILD)/overlay/ovl_mod_050.o $(BUILD)/src/sith/cog/sithCogExec.o $(BUILD)/overlay/ovl_mod_051.o $(BUILD)/src/sith/engine/sithCollision.o $(BUILD)/overlay/ovl_mod_052.o $(BUILD)/src/sith/gameplay/actor_input_poll_tick.o $(BUILD)/overlay/ovl_mod_053.o $(BUILD)/src/sith/engine/sithIntersect.o $(BUILD)/overlay/ovl_mod_054.o $(BUILD)/src/sith/engine/sithSectorPvs.o $(BUILD)/overlay/ovl_mod_055.o $(BUILD)/src/sith/engine/sithPathMove.o $(BUILD)/overlay/ovl_mod_056.o $(BUILD)/src/sith/engine/sithPhysics.o $(BUILD)/src/sith/gameplay/sithPlayer.o $(BUILD)/overlay/ovl_mod_057.o $(BUILD)/src/sith/gameplay/sithPlayerActions.o $(BUILD)/overlay/ovl_mod_058.o $(BUILD)/src/sith/gameplay/sithPlayerControls.o $(BUILD)/overlay/ovl_mod_059.o $(BUILD)/src/sith/engine/sithPuppet.o $(BUILD)/overlay/ovl_mod_060.o $(BUILD)/src/sith/world/sithThingSlot.o $(BUILD)/overlay/ovl_mod_061.o $(BUILD)/src/sith/world/sithSectorRegion.o $(BUILD)/overlay/ovl_mod_062.o $(BUILD)/src/sith/world/sithThingSpriteTint.o $(BUILD)/overlay/ovl_mod_063.o $(BUILD)/src/sith/world/sithSurfaceOverrides.o $(BUILD)/overlay/ovl_mod_064.o $(BUILD)/src/sith/world/sithThing.o $(BUILD)/src/sith/world/sithTime.o $(BUILD)/overlay/ovl_mod_065.o $(BUILD)/src/sith/world/sithThingSound.o $(BUILD)/overlay/ovl_mod_066.o $(BUILD)/src/sith/world/sithWeapon.o $(BUILD)/overlay/ovl_mod_067.o $(BUILD)/src/sith/gameplay/sithWhip.o $(BUILD)/overlay/ovl_mod_068.o $(BUILD)/src/sith/world/active_chain_node_record_table_build.o $(BUILD)/src/fx/swim_bubble_stream.o $(BUILD)/overlay/ovl_mod_069.o $(BUILD)/src/fx/spawn_attached_fx_thing_at_offset.o $(BUILD)/overlay/ovl_mod_070.o $(BUILD)/src/sith/gameplay/sithFX.o $(BUILD)/overlay/ovl_mod_071.o $(BUILD)/src/sith/gameplay/sithFXWater.o $(BUILD)/overlay/ovl_mod_072.o $(BUILD)/src/sith/gameplay/sithFXBubbles.o $(BUILD)/overlay/ovl_mod_073.o $(BUILD)/src/sith/gameplay/sithFXParticles.o $(BUILD)/overlay/ovl_mod_074.o $(BUILD)/src/sith/world/sithThingCreate.o $(BUILD)/overlay/ovl_mod_075.o $(BUILD)/src/sith/world/sithThingSwapList.o $(BUILD)/overlay/ovl_mod_076.o $(BUILD)/src/sith/engine/sithVehiclePhysics.o $(BUILD)/src/sith/gameplay/sithVehicleControls.o $(BUILD)/overlay/ovl_mod_077.o $(BUILD)/src/sith/engine/sithSoundRec.o $(BUILD)/overlay/ovl_mod_078.o $(BUILD)/src/sith/gameplay/sith_sound_channel_voice.o $(BUILD)/overlay/ovl_mod_079.o $(BUILD)/src/sys/alloc_zeroed_tagged_960_block.o $(BUILD)/overlay/ovl_mod_080.o $(BUILD)/src/sith/gameplay/sith_explosion_sprite_fx.o $(BUILD)/overlay/ovl_mod_081.o $(BUILD)/src/sys/delayed_timer_record_queue.o $(BUILD)/overlay/ovl_mod_082.o $(BUILD)/src/sith/world/sith_slot_desc_thing_attach.o $(BUILD)/overlay/ovl_mod_083.o $(BUILD)/src/sith/world/sithThingTransformAttach.o $(BUILD)/overlay/ovl_mod_084.o $(BUILD)/src/sith/world/sithWorldCache.o $(BUILD)/overlay/ovl_mod_085.o $(BUILD)/src/world/thing_template_alloc.o $(BUILD)/src/sith/engine/sith_cog_cfg_color_dispatch.o $(BUILD)/overlay/ovl_mod_086.o $(BUILD)/src/sith/gameplay/sith_weapon_actor_timers.o $(BUILD)/overlay/ovl_mod_087.o $(BUILD)/src/sith/ai/sith_ai_owner_accessors.o $(BUILD)/src/sith/gameplay/sith_player_slot_cur_actor.o $(BUILD)/overlay/ovl_mod_088.o $(BUILD)/src/sith/gameplay/sithCogFunctionPlayer.o $(BUILD)/overlay/ovl_mod_089.o $(BUILD)/src/sith/world/sith_sector_thing_probes.o $(BUILD)/overlay/ovl_mod_090.o $(BUILD)/src/sith/gameplay/sith_sound_playback_channels.o $(BUILD)/overlay/ovl_mod_091.o $(BUILD)/src/sith/gameplay/sithCogFunctionSurface.o $(BUILD)/overlay/ovl_mod_092.o $(BUILD)/src/sith/world/sith_thing_field_setters.o $(BUILD)/overlay/ovl_mod_093.o $(BUILD)/src/sith/engine/sith_path_puppet_link_sound.o $(BUILD)/src/libjpeg/f5jpeg.o $(BUILD)/overlay/ovl_mod_094.o $(BUILD)/src/ui/text_page_texture_loader.o $(BUILD)/overlay/ovl_mod_095.o $(BUILD)/src/ui/frontend_canvas_world_ctx.o $(BUILD)/src/ui/title_sequence_run.o $(BUILD)/overlay/ovl_mod_096.o $(BUILD)/src/ui/present_mempak_boot_screen.o $(BUILD)/overlay/ovl_mod_097.o $(BUILD)/src/ui/credits_layout.o $(BUILD)/src/ui/title_caption_frontend.o $(BUILD)/src/ui/run_attract_hud_loop.o $(BUILD)/overlay/ovl_mod_098.o $(BUILD)/src/ui/attract_logo_presentation.o $(BUILD)/overlay/ovl_mod_099.o $(BUILD)/src/ui/level_select_screen.o $(BUILD)/overlay/ovl_mod_100.o $(BUILD)/src/ui/panel_texmat_menu_rows.o $(BUILD)/overlay/ovl_mod_101.o $(BUILD)/src/world/level_bg_streaming.o $(BUILD)/src/world/scene_bundle_geom.o $(BUILD)/overlay/ovl_mod_102.o $(BUILD)/src/gfx/hob_submesh_grid_node.o $(BUILD)/overlay/ovl_mod_103.o $(BUILD)/src/ui/caption_records_slots.o $(BUILD)/overlay/ovl_mod_104.o $(BUILD)/src/zlib/adler32.o $(BUILD)/overlay/ovl_mod_105.o $(BUILD)/src/zlib/inflate.o $(BUILD)/src/zlib/infblock.o $(BUILD)/overlay/ovl_mod_106.o $(BUILD)/src/zlib/infcodes.o $(BUILD)/overlay/ovl_mod_107.o $(BUILD)/src/zlib/inffast.o $(BUILD)/overlay/ovl_mod_108.o $(BUILD)/src/zlib/inftrees.o $(BUILD)/overlay/ovl_mod_109.o $(BUILD)/src/zlib/infutil.o $(BUILD)/src/audio/audio_stream_slot_cell_ptr_get.o $(BUILD)/src/zlib/zutil.o $(BUILD)/overlay/ovl_mod_110.o $(BUILD)/src/audio/audio_stream_slot_decode.o $(BUILD)/overlay/ovl_mod_111.o $(BUILD)/src/audio/gsm_param_subframe_decode.o $(BUILD)/overlay/ovl_mod_112.o

# --- Extracted ROM data & hand-written ASM modules (generated by `make extract`) ---

$(BUILD)/main/main_pre_mod_000.o: $(EXTRACTED)/asm/main/main_pre_mod_000.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_001.o: $(EXTRACTED)/asm/main/main_pre_mod_001.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_002.o: $(EXTRACTED)/asm/main/main_pre_mod_002.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_003.o: $(EXTRACTED)/asm/main/main_pre_mod_003.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_004.o: $(EXTRACTED)/asm/main/main_pre_mod_004.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_005.o: $(EXTRACTED)/asm/main/main_pre_mod_005.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_006.o: $(EXTRACTED)/asm/main/main_pre_mod_006.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_007.o: $(EXTRACTED)/asm/main/main_pre_mod_007.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_008.o: $(EXTRACTED)/asm/main/main_pre_mod_008.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_009.o: $(EXTRACTED)/asm/main/main_pre_mod_009.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_010.o: $(EXTRACTED)/asm/main/main_pre_mod_010.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_011.o: $(EXTRACTED)/asm/main/main_pre_mod_011.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_012.o: $(EXTRACTED)/asm/main/main_pre_mod_012.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_013.o: $(EXTRACTED)/asm/main/main_pre_mod_013.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_014.o: $(EXTRACTED)/asm/main/main_pre_mod_014.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_015.o: $(EXTRACTED)/asm/main/main_pre_mod_015.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_016.o: $(EXTRACTED)/asm/main/main_pre_mod_016.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_017.o: $(EXTRACTED)/asm/main/main_pre_mod_017.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_018.o: $(EXTRACTED)/asm/main/main_pre_mod_018.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_019.o: $(EXTRACTED)/asm/main/main_pre_mod_019.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_020.o: $(EXTRACTED)/asm/main/main_pre_mod_020.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_021.o: $(EXTRACTED)/asm/main/main_pre_mod_021.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_022.o: $(EXTRACTED)/asm/main/main_pre_mod_022.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_023.o: $(EXTRACTED)/asm/main/main_pre_mod_023.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_024.o: $(EXTRACTED)/asm/main/main_pre_mod_024.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_025.o: $(EXTRACTED)/asm/main/main_pre_mod_025.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_026.o: $(EXTRACTED)/asm/main/main_pre_mod_026.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_027.o: $(EXTRACTED)/asm/main/main_pre_mod_027.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_028.o: $(EXTRACTED)/asm/main/main_pre_mod_028.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_029.o: $(EXTRACTED)/asm/main/main_pre_mod_029.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_pre_mod_030.o: $(EXTRACTED)/asm/main/main_pre_mod_030.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_000.o: $(EXTRACTED)/asm/main/main_post_mod_000.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_001.o: $(EXTRACTED)/asm/main/main_post_mod_001.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_002.o: $(EXTRACTED)/asm/main/main_post_mod_002.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_003.o: $(EXTRACTED)/asm/main/main_post_mod_003.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_004.o: $(EXTRACTED)/asm/main/main_post_mod_004.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_005.o: $(EXTRACTED)/asm/main/main_post_mod_005.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_006.o: $(EXTRACTED)/asm/main/main_post_mod_006.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_007.o: $(EXTRACTED)/asm/main/main_post_mod_007.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_008.o: $(EXTRACTED)/asm/main/main_post_mod_008.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_009.o: $(EXTRACTED)/asm/main/main_post_mod_009.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_010.o: $(EXTRACTED)/asm/main/main_post_mod_010.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_011.o: $(EXTRACTED)/asm/main/main_post_mod_011.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_012.o: $(EXTRACTED)/asm/main/main_post_mod_012.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_013.o: $(EXTRACTED)/asm/main/main_post_mod_013.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_014.o: $(EXTRACTED)/asm/main/main_post_mod_014.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_015.o: $(EXTRACTED)/asm/main/main_post_mod_015.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_016.o: $(EXTRACTED)/asm/main/main_post_mod_016.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_017.o: $(EXTRACTED)/asm/main/main_post_mod_017.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_018.o: $(EXTRACTED)/asm/main/main_post_mod_018.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_019.o: $(EXTRACTED)/asm/main/main_post_mod_019.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_020.o: $(EXTRACTED)/asm/main/main_post_mod_020.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_021.o: $(EXTRACTED)/asm/main/main_post_mod_021.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_022.o: $(EXTRACTED)/asm/main/main_post_mod_022.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_023.o: $(EXTRACTED)/asm/main/main_post_mod_023.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_024.o: $(EXTRACTED)/asm/main/main_post_mod_024.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_025.o: $(EXTRACTED)/asm/main/main_post_mod_025.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_026.o: $(EXTRACTED)/asm/main/main_post_mod_026.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_027.o: $(EXTRACTED)/asm/main/main_post_mod_027.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_028.o: $(EXTRACTED)/asm/main/main_post_mod_028.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_029.o: $(EXTRACTED)/asm/main/main_post_mod_029.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_030.o: $(EXTRACTED)/asm/main/main_post_mod_030.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_031.o: $(EXTRACTED)/asm/main/main_post_mod_031.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_032.o: $(EXTRACTED)/asm/main/main_post_mod_032.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_033.o: $(EXTRACTED)/asm/main/main_post_mod_033.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_034.o: $(EXTRACTED)/asm/main/main_post_mod_034.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_035.o: $(EXTRACTED)/asm/main/main_post_mod_035.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_036.o: $(EXTRACTED)/asm/main/main_post_mod_036.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_037.o: $(EXTRACTED)/asm/main/main_post_mod_037.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_038.o: $(EXTRACTED)/asm/main/main_post_mod_038.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_039.o: $(EXTRACTED)/asm/main/main_post_mod_039.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_040.o: $(EXTRACTED)/asm/main/main_post_mod_040.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_041.o: $(EXTRACTED)/asm/main/main_post_mod_041.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_042.o: $(EXTRACTED)/asm/main/main_post_mod_042.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_043.o: $(EXTRACTED)/asm/main/main_post_mod_043.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_044.o: $(EXTRACTED)/asm/main/main_post_mod_044.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_045.o: $(EXTRACTED)/asm/main/main_post_mod_045.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_046.o: $(EXTRACTED)/asm/main/main_post_mod_046.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_047.o: $(EXTRACTED)/asm/main/main_post_mod_047.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_048.o: $(EXTRACTED)/asm/main/main_post_mod_048.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_049.o: $(EXTRACTED)/asm/main/main_post_mod_049.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_050.o: $(EXTRACTED)/asm/main/main_post_mod_050.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_051.o: $(EXTRACTED)/asm/main/main_post_mod_051.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_052.o: $(EXTRACTED)/asm/main/main_post_mod_052.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_053.o: $(EXTRACTED)/asm/main/main_post_mod_053.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_054.o: $(EXTRACTED)/asm/main/main_post_mod_054.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_055.o: $(EXTRACTED)/asm/main/main_post_mod_055.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_056.o: $(EXTRACTED)/asm/main/main_post_mod_056.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_057.o: $(EXTRACTED)/asm/main/main_post_mod_057.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_058.o: $(EXTRACTED)/asm/main/main_post_mod_058.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_059.o: $(EXTRACTED)/asm/main/main_post_mod_059.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_post_mod_060.o: $(EXTRACTED)/asm/main/main_post_mod_060.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/main/main_data_000.o: $(EXTRACTED)/data/main/main_data_000.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_001.o: $(EXTRACTED)/data/main/main_data_001.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_002.o: $(EXTRACTED)/data/main/main_data_002.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_003.o: $(EXTRACTED)/data/main/main_data_003.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_004.o: $(EXTRACTED)/data/main/main_data_004.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_005.o: $(EXTRACTED)/data/main/main_data_005.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_006.o: $(EXTRACTED)/data/main/main_data_006.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_007.o: $(EXTRACTED)/data/main/main_data_007.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_008.o: $(EXTRACTED)/data/main/main_data_008.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_009.o: $(EXTRACTED)/data/main/main_data_009.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_010.o: $(EXTRACTED)/data/main/main_data_010.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_011.o: $(EXTRACTED)/data/main/main_data_011.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_012.o: $(EXTRACTED)/data/main/main_data_012.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_013.o: $(EXTRACTED)/data/main/main_data_013.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_014.o: $(EXTRACTED)/data/main/main_data_014.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_015.o: $(EXTRACTED)/data/main/main_data_015.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/main/main_data_016.o: $(EXTRACTED)/data/main/main_data_016.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .main.data

$(BUILD)/overlay/ovl_mod_000.o: $(EXTRACTED)/asm/overlay/ovl_mod_000.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_001.o: $(EXTRACTED)/asm/overlay/ovl_mod_001.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_002.o: $(EXTRACTED)/asm/overlay/ovl_mod_002.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_003.o: $(EXTRACTED)/asm/overlay/ovl_mod_003.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_004.o: $(EXTRACTED)/asm/overlay/ovl_mod_004.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_005.o: $(EXTRACTED)/asm/overlay/ovl_mod_005.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_006.o: $(EXTRACTED)/asm/overlay/ovl_mod_006.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_007.o: $(EXTRACTED)/asm/overlay/ovl_mod_007.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_008.o: $(EXTRACTED)/asm/overlay/ovl_mod_008.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_009.o: $(EXTRACTED)/asm/overlay/ovl_mod_009.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_010.o: $(EXTRACTED)/asm/overlay/ovl_mod_010.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_011.o: $(EXTRACTED)/asm/overlay/ovl_mod_011.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_012.o: $(EXTRACTED)/asm/overlay/ovl_mod_012.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_013.o: $(EXTRACTED)/asm/overlay/ovl_mod_013.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_014.o: $(EXTRACTED)/asm/overlay/ovl_mod_014.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_015.o: $(EXTRACTED)/asm/overlay/ovl_mod_015.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_016.o: $(EXTRACTED)/asm/overlay/ovl_mod_016.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_017.o: $(EXTRACTED)/asm/overlay/ovl_mod_017.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_018.o: $(EXTRACTED)/asm/overlay/ovl_mod_018.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_019.o: $(EXTRACTED)/asm/overlay/ovl_mod_019.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_020.o: $(EXTRACTED)/asm/overlay/ovl_mod_020.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_021.o: $(EXTRACTED)/asm/overlay/ovl_mod_021.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_022.o: $(EXTRACTED)/asm/overlay/ovl_mod_022.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_023.o: $(EXTRACTED)/asm/overlay/ovl_mod_023.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_024.o: $(EXTRACTED)/asm/overlay/ovl_mod_024.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_025.o: $(EXTRACTED)/asm/overlay/ovl_mod_025.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_026.o: $(EXTRACTED)/asm/overlay/ovl_mod_026.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_027.o: $(EXTRACTED)/asm/overlay/ovl_mod_027.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_028.o: $(EXTRACTED)/asm/overlay/ovl_mod_028.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_029.o: $(EXTRACTED)/asm/overlay/ovl_mod_029.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_030.o: $(EXTRACTED)/asm/overlay/ovl_mod_030.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_031.o: $(EXTRACTED)/asm/overlay/ovl_mod_031.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_032.o: $(EXTRACTED)/asm/overlay/ovl_mod_032.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_033.o: $(EXTRACTED)/asm/overlay/ovl_mod_033.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_034.o: $(EXTRACTED)/asm/overlay/ovl_mod_034.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_035.o: $(EXTRACTED)/asm/overlay/ovl_mod_035.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_036.o: $(EXTRACTED)/asm/overlay/ovl_mod_036.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_037.o: $(EXTRACTED)/asm/overlay/ovl_mod_037.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_038.o: $(EXTRACTED)/asm/overlay/ovl_mod_038.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_039.o: $(EXTRACTED)/asm/overlay/ovl_mod_039.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_040.o: $(EXTRACTED)/asm/overlay/ovl_mod_040.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_041.o: $(EXTRACTED)/asm/overlay/ovl_mod_041.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_042.o: $(EXTRACTED)/asm/overlay/ovl_mod_042.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_043.o: $(EXTRACTED)/asm/overlay/ovl_mod_043.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_044.o: $(EXTRACTED)/asm/overlay/ovl_mod_044.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_045.o: $(EXTRACTED)/asm/overlay/ovl_mod_045.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_046.o: $(EXTRACTED)/asm/overlay/ovl_mod_046.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_047.o: $(EXTRACTED)/asm/overlay/ovl_mod_047.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_048.o: $(EXTRACTED)/asm/overlay/ovl_mod_048.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_049.o: $(EXTRACTED)/asm/overlay/ovl_mod_049.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_050.o: $(EXTRACTED)/asm/overlay/ovl_mod_050.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_051.o: $(EXTRACTED)/asm/overlay/ovl_mod_051.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_052.o: $(EXTRACTED)/asm/overlay/ovl_mod_052.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_053.o: $(EXTRACTED)/asm/overlay/ovl_mod_053.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_054.o: $(EXTRACTED)/asm/overlay/ovl_mod_054.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_055.o: $(EXTRACTED)/asm/overlay/ovl_mod_055.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_056.o: $(EXTRACTED)/asm/overlay/ovl_mod_056.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_057.o: $(EXTRACTED)/asm/overlay/ovl_mod_057.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_058.o: $(EXTRACTED)/asm/overlay/ovl_mod_058.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_059.o: $(EXTRACTED)/asm/overlay/ovl_mod_059.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_060.o: $(EXTRACTED)/asm/overlay/ovl_mod_060.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_061.o: $(EXTRACTED)/asm/overlay/ovl_mod_061.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_062.o: $(EXTRACTED)/asm/overlay/ovl_mod_062.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_063.o: $(EXTRACTED)/asm/overlay/ovl_mod_063.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_064.o: $(EXTRACTED)/asm/overlay/ovl_mod_064.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_065.o: $(EXTRACTED)/asm/overlay/ovl_mod_065.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_066.o: $(EXTRACTED)/asm/overlay/ovl_mod_066.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_067.o: $(EXTRACTED)/asm/overlay/ovl_mod_067.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_068.o: $(EXTRACTED)/asm/overlay/ovl_mod_068.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_069.o: $(EXTRACTED)/asm/overlay/ovl_mod_069.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_070.o: $(EXTRACTED)/asm/overlay/ovl_mod_070.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_071.o: $(EXTRACTED)/asm/overlay/ovl_mod_071.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_072.o: $(EXTRACTED)/asm/overlay/ovl_mod_072.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_073.o: $(EXTRACTED)/asm/overlay/ovl_mod_073.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_074.o: $(EXTRACTED)/asm/overlay/ovl_mod_074.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_075.o: $(EXTRACTED)/asm/overlay/ovl_mod_075.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_076.o: $(EXTRACTED)/asm/overlay/ovl_mod_076.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_077.o: $(EXTRACTED)/asm/overlay/ovl_mod_077.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_078.o: $(EXTRACTED)/asm/overlay/ovl_mod_078.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_079.o: $(EXTRACTED)/asm/overlay/ovl_mod_079.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_080.o: $(EXTRACTED)/asm/overlay/ovl_mod_080.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_081.o: $(EXTRACTED)/asm/overlay/ovl_mod_081.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_082.o: $(EXTRACTED)/asm/overlay/ovl_mod_082.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_083.o: $(EXTRACTED)/asm/overlay/ovl_mod_083.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_084.o: $(EXTRACTED)/asm/overlay/ovl_mod_084.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_085.o: $(EXTRACTED)/asm/overlay/ovl_mod_085.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_086.o: $(EXTRACTED)/asm/overlay/ovl_mod_086.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_087.o: $(EXTRACTED)/asm/overlay/ovl_mod_087.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_088.o: $(EXTRACTED)/asm/overlay/ovl_mod_088.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_089.o: $(EXTRACTED)/asm/overlay/ovl_mod_089.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_090.o: $(EXTRACTED)/asm/overlay/ovl_mod_090.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_091.o: $(EXTRACTED)/asm/overlay/ovl_mod_091.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_092.o: $(EXTRACTED)/asm/overlay/ovl_mod_092.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_093.o: $(EXTRACTED)/asm/overlay/ovl_mod_093.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_094.o: $(EXTRACTED)/asm/overlay/ovl_mod_094.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_095.o: $(EXTRACTED)/asm/overlay/ovl_mod_095.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_096.o: $(EXTRACTED)/asm/overlay/ovl_mod_096.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_097.o: $(EXTRACTED)/asm/overlay/ovl_mod_097.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_098.o: $(EXTRACTED)/asm/overlay/ovl_mod_098.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_099.o: $(EXTRACTED)/asm/overlay/ovl_mod_099.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_100.o: $(EXTRACTED)/asm/overlay/ovl_mod_100.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_101.o: $(EXTRACTED)/asm/overlay/ovl_mod_101.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_102.o: $(EXTRACTED)/asm/overlay/ovl_mod_102.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_103.o: $(EXTRACTED)/asm/overlay/ovl_mod_103.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_104.o: $(EXTRACTED)/asm/overlay/ovl_mod_104.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_105.o: $(EXTRACTED)/asm/overlay/ovl_mod_105.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_106.o: $(EXTRACTED)/asm/overlay/ovl_mod_106.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_107.o: $(EXTRACTED)/asm/overlay/ovl_mod_107.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_108.o: $(EXTRACTED)/asm/overlay/ovl_mod_108.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_109.o: $(EXTRACTED)/asm/overlay/ovl_mod_109.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_110.o: $(EXTRACTED)/asm/overlay/ovl_mod_110.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_111.o: $(EXTRACTED)/asm/overlay/ovl_mod_111.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_mod_112.o: $(EXTRACTED)/asm/overlay/ovl_mod_112.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

$(BUILD)/overlay/ovl_data_000.o: $(EXTRACTED)/data/overlay/ovl_data_000.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_001.o: $(EXTRACTED)/data/overlay/ovl_data_001.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_002.o: $(EXTRACTED)/data/overlay/ovl_data_002.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_003.o: $(EXTRACTED)/data/overlay/ovl_data_003.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_004.o: $(EXTRACTED)/data/overlay/ovl_data_004.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_005.o: $(EXTRACTED)/data/overlay/ovl_data_005.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_006.o: $(EXTRACTED)/data/overlay/ovl_data_006.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_007.o: $(EXTRACTED)/data/overlay/ovl_data_007.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_008.o: $(EXTRACTED)/data/overlay/ovl_data_008.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_009.o: $(EXTRACTED)/data/overlay/ovl_data_009.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_010.o: $(EXTRACTED)/data/overlay/ovl_data_010.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_011.o: $(EXTRACTED)/data/overlay/ovl_data_011.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_012.o: $(EXTRACTED)/data/overlay/ovl_data_012.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_013.o: $(EXTRACTED)/data/overlay/ovl_data_013.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_014.o: $(EXTRACTED)/data/overlay/ovl_data_014.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_015.o: $(EXTRACTED)/data/overlay/ovl_data_015.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_016.o: $(EXTRACTED)/data/overlay/ovl_data_016.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_017.o: $(EXTRACTED)/data/overlay/ovl_data_017.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_018.o: $(EXTRACTED)/data/overlay/ovl_data_018.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_019.o: $(EXTRACTED)/data/overlay/ovl_data_019.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_020.o: $(EXTRACTED)/data/overlay/ovl_data_020.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_021.o: $(EXTRACTED)/data/overlay/ovl_data_021.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_022.o: $(EXTRACTED)/data/overlay/ovl_data_022.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_023.o: $(EXTRACTED)/data/overlay/ovl_data_023.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_024.o: $(EXTRACTED)/data/overlay/ovl_data_024.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_025.o: $(EXTRACTED)/data/overlay/ovl_data_025.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_026.o: $(EXTRACTED)/data/overlay/ovl_data_026.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_027.o: $(EXTRACTED)/data/overlay/ovl_data_027.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_028.o: $(EXTRACTED)/data/overlay/ovl_data_028.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_029.o: $(EXTRACTED)/data/overlay/ovl_data_029.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_030.o: $(EXTRACTED)/data/overlay/ovl_data_030.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_031.o: $(EXTRACTED)/data/overlay/ovl_data_031.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_032.o: $(EXTRACTED)/data/overlay/ovl_data_032.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_033.o: $(EXTRACTED)/data/overlay/ovl_data_033.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_034.o: $(EXTRACTED)/data/overlay/ovl_data_034.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_035.o: $(EXTRACTED)/data/overlay/ovl_data_035.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_036.o: $(EXTRACTED)/data/overlay/ovl_data_036.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_037.o: $(EXTRACTED)/data/overlay/ovl_data_037.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_038.o: $(EXTRACTED)/data/overlay/ovl_data_038.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_039.o: $(EXTRACTED)/data/overlay/ovl_data_039.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_040.o: $(EXTRACTED)/data/overlay/ovl_data_040.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_041.o: $(EXTRACTED)/data/overlay/ovl_data_041.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_042.o: $(EXTRACTED)/data/overlay/ovl_data_042.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_043.o: $(EXTRACTED)/data/overlay/ovl_data_043.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_044.o: $(EXTRACTED)/data/overlay/ovl_data_044.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_045.o: $(EXTRACTED)/data/overlay/ovl_data_045.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_046.o: $(EXTRACTED)/data/overlay/ovl_data_046.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_047.o: $(EXTRACTED)/data/overlay/ovl_data_047.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_048.o: $(EXTRACTED)/data/overlay/ovl_data_048.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_049.o: $(EXTRACTED)/data/overlay/ovl_data_049.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_050.o: $(EXTRACTED)/data/overlay/ovl_data_050.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_051.o: $(EXTRACTED)/data/overlay/ovl_data_051.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_052.o: $(EXTRACTED)/data/overlay/ovl_data_052.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_053.o: $(EXTRACTED)/data/overlay/ovl_data_053.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_054.o: $(EXTRACTED)/data/overlay/ovl_data_054.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_055.o: $(EXTRACTED)/data/overlay/ovl_data_055.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_056.o: $(EXTRACTED)/data/overlay/ovl_data_056.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_057.o: $(EXTRACTED)/data/overlay/ovl_data_057.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_058.o: $(EXTRACTED)/data/overlay/ovl_data_058.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_059.o: $(EXTRACTED)/data/overlay/ovl_data_059.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_060.o: $(EXTRACTED)/data/overlay/ovl_data_060.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_061.o: $(EXTRACTED)/data/overlay/ovl_data_061.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_062.o: $(EXTRACTED)/data/overlay/ovl_data_062.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_063.o: $(EXTRACTED)/data/overlay/ovl_data_063.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_064.o: $(EXTRACTED)/data/overlay/ovl_data_064.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_065.o: $(EXTRACTED)/data/overlay/ovl_data_065.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_066.o: $(EXTRACTED)/data/overlay/ovl_data_066.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_067.o: $(EXTRACTED)/data/overlay/ovl_data_067.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_068.o: $(EXTRACTED)/data/overlay/ovl_data_068.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_069.o: $(EXTRACTED)/data/overlay/ovl_data_069.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_070.o: $(EXTRACTED)/data/overlay/ovl_data_070.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_071.o: $(EXTRACTED)/data/overlay/ovl_data_071.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_072.o: $(EXTRACTED)/data/overlay/ovl_data_072.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_073.o: $(EXTRACTED)/data/overlay/ovl_data_073.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_074.o: $(EXTRACTED)/data/overlay/ovl_data_074.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_075.o: $(EXTRACTED)/data/overlay/ovl_data_075.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_076.o: $(EXTRACTED)/data/overlay/ovl_data_076.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_077.o: $(EXTRACTED)/data/overlay/ovl_data_077.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_078.o: $(EXTRACTED)/data/overlay/ovl_data_078.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_079.o: $(EXTRACTED)/data/overlay/ovl_data_079.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_080.o: $(EXTRACTED)/data/overlay/ovl_data_080.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_081.o: $(EXTRACTED)/data/overlay/ovl_data_081.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_082.o: $(EXTRACTED)/data/overlay/ovl_data_082.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_083.o: $(EXTRACTED)/data/overlay/ovl_data_083.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/overlay/ovl_data_084.o: $(EXTRACTED)/data/overlay/ovl_data_084.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<
	$(CC_WRAP) --trim-elf $@ --section .ovl.data

$(BUILD)/main/rsp_ucode.o: $(EXTRACTED)/data/main/rsp_ucode.s
	@mkdir -p $(dir $@)
	$(AS) -EB -march=vr4300 -mtune=vr4300 -mabi=32 -o $@ $<

# --- 252 unified matched C translation units (2,439 functions, 3 retail compilers) ---

$(BUILD)/src/sys/engine_boot_main.o: src/sys/engine_boot_main.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/io/heap.o: src/io/heap.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/sys/boot_flags.o: src/sys/boot_flags.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/io/pad_event_daemon.o: src/io/pad_event_daemon.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/io/drive_boot_tasks.o: src/io/drive_boot_tasks.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/io/drive_mount_ring.o: src/io/drive_mount_ring.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/io/drive_relay_ring.o: src/io/drive_relay_ring.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/io/pak_workbuf.o: src/io/pak_workbuf.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/sys/engine_task.o: src/sys/engine_task.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/gfx/dl_renderer.o: src/gfx/dl_renderer.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/math/math_lib.o: src/math/math_lib.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/gfx/rsp_othermode.o: src/gfx/rsp_othermode.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/math/math_perspective_string.o: src/math/math_perspective_string.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/gfx/coldtbl_tex.o: src/gfx/coldtbl_tex.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/gfx/vi_fb_mode.o: src/gfx/vi_fb_mode.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/seq.o: src/musyx/runtime/seq.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/hw_init.o: src/musyx/runtime/hw_init.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/hw_pitch.o: src/musyx/runtime/hw_pitch.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/synth.o: src/musyx/runtime/synth.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/s_data.o: src/musyx/runtime/s_data.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/snd_service.o: src/musyx/runtime/snd_service.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/snd_midictrl.o: src/musyx/runtime/snd_midictrl.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/synthdata.o: src/musyx/runtime/synthdata.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/synthvoice.o: src/musyx/runtime/synthvoice.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/synthmacros.o: src/musyx/runtime/synthmacros.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/synthvoice_last.o: src/musyx/runtime/synthvoice_last.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/snd_synthapi.o: src/musyx/runtime/snd_synthapi.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/hardware_cache.o: src/musyx/runtime/hardware_cache.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/hardware_dsp.o: src/musyx/runtime/hardware_dsp.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/hardware_aux.o: src/musyx/runtime/hardware_aux.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/hardware_studio.o: src/musyx/runtime/hardware_studio.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/stream_core.o: src/musyx/runtime/stream_core.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/musyx/runtime/stream.o: src/musyx/runtime/stream.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/io/stream_dma.o: src/io/stream_dma.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/sys/mode_launch.o: src/sys/mode_launch.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/aisetfreq.o: src/libultra/io/aisetfreq.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/aisetnextbuf.o: src/libultra/io/aisetnextbuf.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/ai.o: src/libultra/io/ai.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/conteeplongread.o: src/libultra/io/conteeplongread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/conteeplongwrite.o: src/libultra/io/conteeplongwrite.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/conteepprobe.o: src/libultra/io/conteepprobe.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/conteepread.o: src/libultra/io/conteepread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/conteepwrite.o: src/libultra/io/conteepwrite.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/contquery.o: src/libultra/io/contquery.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/contreaddata.o: src/libultra/io/contreaddata.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/controller.o: src/libultra/io/controller.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/gu/cosf.o: src/libultra/gu/cosf.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/createmesgqueue.o: src/libultra/os/createmesgqueue.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/createthread.o: src/libultra/os/createthread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/destroythread.o: src/libultra/os/destroythread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/gettime.o: src/libultra/os/gettime.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/initialize.o: src/libultra/os/initialize.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/jammesg.o: src/libultra/os/jammesg.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/leointerrupt.o: src/libultra/io/leointerrupt.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/epirawdma.o: src/libultra/io/epirawdma.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/leodiskinit.o: src/libultra/io/leodiskinit.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/libc/ll.o: src/libultra/libc/ll.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_m3 -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/motor.o: src/libultra/io/motor.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/contramread.o: src/libultra/io/contramread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/contramwrite.o: src/libultra/io/contramwrite.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/crc.o: src/libultra/io/crc.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/pfsgetstatus.o: src/libultra/io/pfsgetstatus.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/pfsisplug.o: src/libultra/io/pfsisplug.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/pidma.o: src/libultra/io/pidma.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/pigetcmdq.o: src/libultra/io/pigetcmdq.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/pigetstat.o: src/libultra/io/pigetstat.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/pimgr.o: src/libultra/io/pimgr.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/cartrominit.o: src/libultra/io/cartrominit.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/devmgr.o: src/libultra/io/devmgr.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/epirawread.o: src/libultra/io/epirawread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/epirawwrite.o: src/libultra/io/epirawwrite.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/getthreadpri.o: src/libultra/os/getthreadpri.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/piacs.o: src/libultra/io/piacs.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/pirawdma.o: src/libultra/io/pirawdma.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/pirawread.o: src/libultra/io/pirawread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/recvmesg.o: src/libultra/os/recvmesg.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/resetglobalintmask.o: src/libultra/os/resetglobalintmask.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/sendmesg.o: src/libultra/os/sendmesg.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/seteventmesg.o: src/libultra/os/seteventmesg.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/setglobalintmask.o: src/libultra/os/setglobalintmask.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/setthreadpri.o: src/libultra/os/setthreadpri.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/settime.o: src/libultra/os/settime.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/settimer.o: src/libultra/os/settimer.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/siacs.o: src/libultra/io/siacs.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/gu/sinf.o: src/libultra/gu/sinf.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/sirawdma.o: src/libultra/io/sirawdma.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/si.o: src/libultra/io/si.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/sirawread.o: src/libultra/io/sirawread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/sirawwrite.o: src/libultra/io/sirawwrite.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/sp.o: src/libultra/io/sp.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/sprawdma.o: src/libultra/io/sprawdma.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/libc/sprintf.o: src/libultra/libc/sprintf.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/sptask.o: src/libultra/io/sptask.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/spsetpc.o: src/libultra/io/spsetpc.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/spsetstat.o: src/libultra/io/spsetstat.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/sptaskyield.o: src/libultra/io/sptaskyield.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/sptaskyielded.o: src/libultra/io/sptaskyielded.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/spgetstat.o: src/libultra/io/spgetstat.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/startthread.o: src/libultra/os/startthread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/stopthread.o: src/libultra/os/stopthread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/libc/string.o: src/libultra/libc/string.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/thread.o: src/libultra/os/thread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/timerintr.o: src/libultra/os/timerintr.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/viblack.o: src/libultra/io/viblack.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/vi.o: src/libultra/io/vi.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/vigetfield.o: src/libultra/io/vigetfield.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/vimgr.o: src/libultra/io/vimgr.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/vigetcurrcontext.o: src/libultra/io/vigetcurrcontext.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/virtualtophysical.o: src/libultra/os/virtualtophysical.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/visetevent.o: src/libultra/io/visetevent.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/visetmode.o: src/libultra/io/visetmode.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/visetspecial.o: src/libultra/io/visetspecial.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/viswapbuf.o: src/libultra/io/viswapbuf.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/io/viswapcontext.o: src/libultra/io/viswapcontext.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/libc/xprintf.o: src/libultra/libc/xprintf.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o3_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/libc/xldtob.o: src/libultra/libc/xldtob.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o3_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/libc/ldiv.o: src/libultra/libc/ldiv.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/libc/xlitob.o: src/libultra/libc/xlitob.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o2_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/libultra/os/yieldthread.o: src/libultra/os/yieldthread.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=ido53_o1_mul -I include -I . --section=.main.text $< -o $@

$(BUILD)/src/sys/mode5_boot_resource_load.o: src/sys/mode5_boot_resource_load.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/boot_pre_async_load_noop.o: src/sys/boot_pre_async_load_noop.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/res_load_by_name.o: src/sys/res_load_by_name.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/texmat_ramp_helpers.o: src/sys/texmat_ramp_helpers.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/named_res.o: src/sys/named_res.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/frontend_pad_input_init.o: src/ui/frontend_pad_input_init.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/keyed_entry.o: src/sys/keyed_entry.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/sel_jt8.o: src/sys/sel_jt8.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/attract_asset_request.o: src/ui/attract_asset_request.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/rs3d_hmt_hob_lookup.o: src/gfx/rs3d_hmt_hob_lookup.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/drive_ring_str_table.o: src/sys/drive_ring_str_table.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/rgb_eased.o: src/fx/rgb_eased.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/texmat_block.o: src/gfx/texmat_block.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/scene_record.o: src/gfx/scene_record.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/tile_refcount.o: src/gfx/tile_refcount.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/rgb_selector_blend_calc.o: src/fx/rgb_selector_blend_calc.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/easing_math.o: src/fx/easing_math.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/attract_ctx_queue.o: src/ui/attract_ctx_queue.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/drive_ring.o: src/sys/drive_ring.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/rect_append_tint.o: src/fx/rect_append_tint.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/ctrl_block.o: src/sys/ctrl_block.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/frontend_options_menu.o: src/ui/frontend_options_menu.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/particle_world.o: src/fx/particle_world.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/mesh_ctx.o: src/gfx/mesh_ctx.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/group_entry.o: src/sys/group_entry.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/mesh_ctx_lifecycle.o: src/gfx/mesh_ctx_lifecycle.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/thing_shadow.o: src/fx/thing_shadow.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/mesh_sector_glow_emit.o: src/gfx/mesh_sector_glow_emit.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/hud_value_health_render.o: src/ui/hud_value_health_render.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/sized_ctx.o: src/sys/sized_ctx.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/world/sector_tiles.o: src/world/sector_tiles.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/scene_mutex_dyn_task.o: src/gfx/scene_mutex_dyn_task.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/world/sector_frustum_dl.o: src/world/sector_frustum_dl.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/weapon_muzzle_quad.o: src/fx/weapon_muzzle_quad.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/wpctx_mask.o: src/fx/wpctx_mask.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/particle_slot_pool.o: src/fx/particle_slot_pool.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/particle_slot.o: src/fx/particle_slot.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/rs3d_forward.o: src/gfx/rs3d_forward.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/world/world_node_matrix.o: src/world/world_node_matrix.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/particle_system.o: src/fx/particle_system.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/simple_quad.o: src/gfx/simple_quad.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/anim_channel.o: src/sys/anim_channel.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/aux88_link_record_init.o: src/sys/aux88_link_record_init.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/aux88_record.o: src/sys/aux88_record.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/record_drive.o: src/sys/record_drive.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sithAI.o: src/sith/ai/sithAI.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sithAIAwareness.o: src/sith/ai/sithAIAwareness.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sithAIInstinct.o: src/sith/ai/sithAIInstinct.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sithAIMove.o: src/sith/ai/sithAIMove.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sithAIMoveState.o: src/sith/ai/sithAIMoveState.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sithAIQuetz.o: src/sith/ai/sithAIQuetz.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sithAIUtil.o: src/sith/ai/sithAIUtil.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sithAIWaypoints.o: src/sith/ai/sithAIWaypoints.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithAnimate.o: src/sith/engine/sithAnimate.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithActor.o: src/sith/world/sithActor.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithCamera.o: src/sith/engine/sithCamera.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/cog/sithCog.o: src/sith/cog/sithCog.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/cog/sithCogExec.o: src/sith/cog/sithCogExec.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithCollision.o: src/sith/engine/sithCollision.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/actor_input_poll_tick.o: src/sith/gameplay/actor_input_poll_tick.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithIntersect.o: src/sith/engine/sithIntersect.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithSectorPvs.o: src/sith/engine/sithSectorPvs.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithPathMove.o: src/sith/engine/sithPathMove.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithPhysics.o: src/sith/engine/sithPhysics.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithPlayer.o: src/sith/gameplay/sithPlayer.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithPlayerActions.o: src/sith/gameplay/sithPlayerActions.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithPlayerControls.o: src/sith/gameplay/sithPlayerControls.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithPuppet.o: src/sith/engine/sithPuppet.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithThingSlot.o: src/sith/world/sithThingSlot.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithSectorRegion.o: src/sith/world/sithSectorRegion.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithThingSpriteTint.o: src/sith/world/sithThingSpriteTint.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithSurfaceOverrides.o: src/sith/world/sithSurfaceOverrides.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithThing.o: src/sith/world/sithThing.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithTime.o: src/sith/world/sithTime.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithThingSound.o: src/sith/world/sithThingSound.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithWeapon.o: src/sith/world/sithWeapon.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithWhip.o: src/sith/gameplay/sithWhip.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/active_chain_node_record_table_build.o: src/sith/world/active_chain_node_record_table_build.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/swim_bubble_stream.o: src/fx/swim_bubble_stream.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/fx/spawn_attached_fx_thing_at_offset.o: src/fx/spawn_attached_fx_thing_at_offset.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithFX.o: src/sith/gameplay/sithFX.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithFXWater.o: src/sith/gameplay/sithFXWater.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithFXBubbles.o: src/sith/gameplay/sithFXBubbles.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithFXParticles.o: src/sith/gameplay/sithFXParticles.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithThingCreate.o: src/sith/world/sithThingCreate.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithThingSwapList.o: src/sith/world/sithThingSwapList.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithVehiclePhysics.o: src/sith/engine/sithVehiclePhysics.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithVehicleControls.o: src/sith/gameplay/sithVehicleControls.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sithSoundRec.o: src/sith/engine/sithSoundRec.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sith_sound_channel_voice.o: src/sith/gameplay/sith_sound_channel_voice.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/alloc_zeroed_tagged_960_block.o: src/sys/alloc_zeroed_tagged_960_block.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sith_explosion_sprite_fx.o: src/sith/gameplay/sith_explosion_sprite_fx.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sys/delayed_timer_record_queue.o: src/sys/delayed_timer_record_queue.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sith_slot_desc_thing_attach.o: src/sith/world/sith_slot_desc_thing_attach.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithThingTransformAttach.o: src/sith/world/sithThingTransformAttach.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sithWorldCache.o: src/sith/world/sithWorldCache.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/world/thing_template_alloc.o: src/world/thing_template_alloc.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sith_cog_cfg_color_dispatch.o: src/sith/engine/sith_cog_cfg_color_dispatch.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sith_weapon_actor_timers.o: src/sith/gameplay/sith_weapon_actor_timers.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/ai/sith_ai_owner_accessors.o: src/sith/ai/sith_ai_owner_accessors.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sith_player_slot_cur_actor.o: src/sith/gameplay/sith_player_slot_cur_actor.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithCogFunctionPlayer.o: src/sith/gameplay/sithCogFunctionPlayer.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sith_sector_thing_probes.o: src/sith/world/sith_sector_thing_probes.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sith_sound_playback_channels.o: src/sith/gameplay/sith_sound_playback_channels.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/gameplay/sithCogFunctionSurface.o: src/sith/gameplay/sithCogFunctionSurface.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/world/sith_thing_field_setters.o: src/sith/world/sith_thing_field_setters.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/sith/engine/sith_path_puppet_link_sound.o: src/sith/engine/sith_path_puppet_link_sound.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/libjpeg/f5jpeg.o: src/libjpeg/f5jpeg.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/text_page_texture_loader.o: src/ui/text_page_texture_loader.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/frontend_canvas_world_ctx.o: src/ui/frontend_canvas_world_ctx.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/title_sequence_run.o: src/ui/title_sequence_run.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/present_mempak_boot_screen.o: src/ui/present_mempak_boot_screen.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/credits_layout.o: src/ui/credits_layout.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/title_caption_frontend.o: src/ui/title_caption_frontend.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/run_attract_hud_loop.o: src/ui/run_attract_hud_loop.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/attract_logo_presentation.o: src/ui/attract_logo_presentation.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/level_select_screen.o: src/ui/level_select_screen.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/panel_texmat_menu_rows.o: src/ui/panel_texmat_menu_rows.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/world/level_bg_streaming.o: src/world/level_bg_streaming.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/world/scene_bundle_geom.o: src/world/scene_bundle_geom.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/gfx/hob_submesh_grid_node.o: src/gfx/hob_submesh_grid_node.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/ui/caption_records_slots.o: src/ui/caption_records_slots.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=gcc2951_w32_o2_r4k_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/zlib/adler32.o: src/zlib/adler32.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/zlib/inflate.o: src/zlib/inflate.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/zlib/infblock.o: src/zlib/infblock.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/zlib/infcodes.o: src/zlib/infcodes.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/zlib/inffast.o: src/zlib/inffast.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/zlib/inftrees.o: src/zlib/inftrees.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/zlib/infutil.o: src/zlib/infutil.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/audio/audio_stream_slot_cell_ptr_get.o: src/audio/audio_stream_slot_cell_ptr_get.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/zlib/zutil.o: src/zlib/zutil.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/audio/audio_stream_slot_decode.o: src/audio/audio_stream_slot_decode.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

$(BUILD)/src/audio/gsm_param_subframe_decode.o: src/audio/gsm_param_subframe_decode.c
	@mkdir -p $(dir $@)
	$(CC_WRAP) --profile=kmc_o3_asn64 -I include -I . --section=.ovl.text $< -o $@

# --- Link ELF, extract game segments, and pack 32 MiB retail .z64 ---

$(BUILD)/ijim_game.elf: $(GAME_OBJS) linker/ijim_rom.ld linker/symbol_addrs.ld
	$(LD) -EB --no-warn-rwx-segments -T linker/ijim_rom.ld -Map $(BUILD)/ijim_game.map -o $@ $(GAME_OBJS)

$(BUILD)/game_segments.bin: $(BUILD)/ijim_game.elf
	$(OBJCOPY) -O binary --only-section=.main.text --only-section=.main.data $< $(BUILD)/main_seg.bin
	$(OBJCOPY) -O binary --only-section=.ovl.text --only-section=.ovl.data $< $(BUILD)/ovl_seg.bin
	cat $(BUILD)/main_seg.bin $(BUILD)/ovl_seg.bin > $@

$(ROM_OUT): $(EXTRACTED)/boot/ipl3.bin $(BUILD)/game_segments.bin
	$(PYTHON) tools/pack_rom.py --ipl3-bin $(EXTRACTED)/boot/ipl3.bin --game-bin $(BUILD)/game_segments.bin --assets-dir $(ASSETS_DIR) --out $@ -j $(PACK_JOBS)

verify: $(ROM_OUT)
	bash verify_rom.sh $(ROM_OUT) "$(ROM)"

clean:
	rm -rf $(BUILD)

distclean:
	rm -rf $(BUILD) $(EXTRACTED)
