#ifndef IJIM_CLUSTER_STRUCTS_H
#define IJIM_CLUSTER_STRUCTS_H

/*
 * Wave 45 / Wave 46 shared engine struct definitions (GCC 2.95.2 C89).
 * All offsets and volatile qualifiers are verified against matched CUs
 * and retail MIPS32 O32 ABI layouts.
 */

#ifndef IJIM_TYPES_H
#define IJIM_TYPES_H
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif

/* Cluster 1: Display-list / screen header (coldtbl_ptr @ 0x40050e30) */

/* Cluster 2: ColdTblState (coldtbl_ptr @ 0x40050e30, >= 0x80 B) */

/* Cluster 2: Texture / material instance record (0x28 B) */
/* Overlay aliases inside name[16] (+0x18): +0x1E = val_1E (name[6]), +0x1F = flags_1F (name[7]),
 * +0x21 = f21 (name[9]), +0x24 = cached_ptr (name[12..15]); +0x0C = RecBits * in bitfield readers. */

/* Cluster 2: Texture instance cache node (0x18 B) */

/* Cluster 3: UI / overlay layer record (0x3C B) */

/* Duplicate cluster canons deleted Wave17-W5; LightDef deleted Wave18-W5 (sole user migrated to ui PanelLightDef canon). */

/* Cluster 3: Text / font page object (0x34 B) */

/* Cluster 3: Menu / panel slot (0x34 B) and PanelCtx (0x42C B) */



/* Cluster 4: Texture atlas allocator context */

/* Cluster 4: World partition / tile slot context */

/* Cluster 4: Geometry cell cache context */

/* Cluster 4: HUD / pause menu state context */

/* Cluster 5: Actor physics sub-struct embedded at Actor + 0x184 (0x68 B) */
/* Verified across 0x41057550, 0x4107fcbc, 0x4107d1b0, 0x41044030, 0x4107b858, 0x41080c14, 0x4104ace8 */

/* Cluster 5: Core entity / actor instance (cur_actor_ptr -> Actor *, >= 0x1FC B) */
/* Verified across sithThing_UpdateMove (0x4106c6e0), 0x41057550, 0x4107fcbc, 0x41061354, 0x410317ac, 0x41044030 */

/* Cluster 5: Player control state (player_ctrl_ptr @ 0x40078d8c, >= 0xE8 B) */

/* Cluster 6: World / render context root (world_ptr @ 0x40048950 -> scene_boot_march_const_word, 0xE8 B) */
/* Verified across scene_boot_march (0x41000b30), dl_instance_set_tint, mesh_vertex_slot_alloc, 0x4108bb90 */

/* Cluster 7: UI / texture overlay quad entry (0x18 B) and TexCtx (g_sithRender_pTexCtx, 0x3C4 B) */


/* Cluster 8: Caption context (g_caption_ctx_table @ 0x4004cd50, 0x30 B) */



#endif
