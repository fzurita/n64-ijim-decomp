/* pc_audit_hooks.c — Inert, env-var-gated headless soak & runtime invariant
 * audit hooks linked via GNU ld --wrap into pc_port_boot.
 *
 * When neither IJIM_AUDIT_LEVEL nor IJIM_AUDIT_INVARIANTS is set, every
 * wrapper immediately forwards to __real_* with zero behavior change.
 *
 * Environment variables:
 *   IJIM_AUDIT_LEVEL=<0..16>  Jump straight past boot/logo/title/intro screens
 *                             into level l00..l16 for automated multi-level soaks.
 *   IJIM_AUDIT_MODE=<mode>    Jump straight into credits|levelselect|shop|extras.
 *   IJIM_AUDIT_WEAPONS=1      Unlock & cycle through all weapons/tools/Machine parts
 *                             during active gameplay (pair with B-button script).
 *   IJIM_AUDIT_INVARIANTS=1   Trap and count OOB thing/sector index lookups,
 *                             NULL model/thing creations, invalid SFX IDs (fid==0),
 *                             AI PCM non-zero buffers, and unhandled assets;
 *                             prints [pc_audit] SUMMARY at process exit.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t mode_cell_ptr;
extern uint32_t world_ptr;
extern void credits_screen_run(int32_t arg0);
extern void iq_shop_screen_run(void);
extern void level_select_screen_run(void);
extern void inst_rec_table_allocator(int32_t arg0);
extern int16_t sithInventory_SetInventory(void *pPlayer, int32_t slotIdx, float val);
extern void sithInventory_SetInventoryAvailable(int32_t slotIdx, uint8_t flag);
extern void sithInventory_SetInventoryDisabled(int32_t slotIdx, uint8_t flag);
extern void sithInventory_SetCurrentItem(uint16_t slotIdx);
extern int32_t sithWeapon_SelectWeapon(int32_t playerWord, int32_t typeId);
extern void *sithInventory_GetType(int32_t slotIdx);

static int g_audit_init_done = 0;
static int g_audit_level = -1;
static int g_audit_mode = 0; /* 1=credits, 2=levelselect, 3=shop, 4=extras */
static int g_audit_weapons = 0;
static int g_audit_invariants = 0;
static int g_audit_level_entered = 0;

static unsigned long long g_audit_oob_lookups = 0;
static unsigned long long g_audit_null_models = 0;
static unsigned long long g_audit_null_things = 0;
static unsigned long long g_audit_unhandled_assets = 0;
static unsigned long long g_audit_oob_materials = 0;
static unsigned long long g_audit_sfx_calls = 0;
static unsigned long long g_audit_invalid_sfx = 0;
static unsigned long long g_audit_ai_bufs = 0;
static unsigned long long g_audit_ai_nz_bufs = 0;
static int32_t g_audit_ai_peak = 0;
static int g_audit_weapons_tested = 0;
static int g_audit_weapon_tick = 0;
static int g_audit_weapon_idx = 0;
static int g_audit_weapons_unlocked = 0;

static const int kAuditWeaponIds[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18
};

static void pc_audit_print_summary(void)
{
    if (g_audit_level < 0 && !g_audit_mode && !g_audit_invariants && !g_audit_weapons) {
        return;
    }
    fprintf(stderr,
            "[pc_audit] SUMMARY level=%d mode=%d oob_lookups=%llu null_models=%llu "
            "null_things=%llu unhandled_assets=%llu oob_materials=%llu "
            "sfx_calls=%llu invalid_sfx=%llu ai_bufs=%llu ai_nz_bufs=%llu "
            "ai_peak=%d weapons_tested=%d\n",
            g_audit_level,
            g_audit_mode,
            g_audit_oob_lookups,
            g_audit_null_models,
            g_audit_null_things,
            g_audit_unhandled_assets,
            g_audit_oob_materials,
            g_audit_sfx_calls,
            g_audit_invalid_sfx,
            g_audit_ai_bufs,
            g_audit_ai_nz_bufs,
            g_audit_ai_peak,
            g_audit_weapons_tested);
    fflush(stderr);
}

static void pc_audit_ensure_init(void)
{
    if (g_audit_init_done) {
        return;
    }
    g_audit_init_done = 1;
    const char *lv = getenv("IJIM_AUDIT_LEVEL");
    if (lv && lv[0]) {
        int id = atoi(lv);
        if (id >= 0 && id <= 16) {
            g_audit_level = id;
        }
    }
    const char *md = getenv("IJIM_AUDIT_MODE");
    if (md && md[0]) {
        if (strcmp(md, "credits") == 0) g_audit_mode = 1;
        else if (strcmp(md, "levelselect") == 0) g_audit_mode = 2;
        else if (strcmp(md, "shop") == 0) g_audit_mode = 3;
        else if (strcmp(md, "extras") == 0) g_audit_mode = 4;
    }
    const char *wp = getenv("IJIM_AUDIT_WEAPONS");
    if (wp && wp[0] == '1') {
        g_audit_weapons = 1;
    }
    const char *inv = getenv("IJIM_AUDIT_INVARIANTS");
    if (inv && inv[0] == '1') {
        g_audit_invariants = 1;
    }
    if (g_audit_level >= 0 || g_audit_mode || g_audit_invariants || g_audit_weapons) {
        atexit(pc_audit_print_summary);
    }
}

void pc_audit_note_ai_buf(uint32_t dram_addr, int32_t len)
{
    pc_audit_ensure_init();
    if (!g_audit_invariants && g_audit_level < 0 && !g_audit_mode && !g_audit_weapons) {
        return;
    }
    g_audit_ai_bufs++;
    if (len < 4) {
        return;
    }
    uint32_t phys = dram_addr & 0x1FFFFFFFu;
    if (phys >= 0x00800000u || phys + (uint32_t)len > 0x00800000u) {
        return;
    }
    const uint8_t *p = (const uint8_t *)(uintptr_t)(0x80000000u + phys);
    int32_t peak = 0;
    int32_t n_samp = len / 2;
    for (int32_t i = 0; i < n_samp; i++) {
        int16_t s = (int16_t)(((uint16_t)p[i * 2] << 8) | (uint16_t)p[i * 2 + 1]);
        int32_t a = s < 0 ? -(int32_t)s : (int32_t)s;
        if (a > peak) {
            peak = a;
        }
    }
    if (peak > 0) {
        g_audit_ai_nz_bufs++;
        if (peak > g_audit_ai_peak) {
            g_audit_ai_peak = peak;
        }
    }
}

void pc_audit_note_unhandled_asset(const char *kind, const char *name)
{
    pc_audit_ensure_init();
    if (!g_audit_invariants && g_audit_level < 0) {
        return;
    }
    g_audit_unhandled_assets++;
    if (g_audit_unhandled_assets <= 16) {
        fprintf(stderr, "[pc_audit] UNHANDLED_ASSET kind=%s name=%s\n",
                kind ? kind : "?", name ? name : "?");
    }
}

void pc_audit_note_oob_material(const char *where, uint32_t idx, uint32_t limit)
{
    pc_audit_ensure_init();
    if (!g_audit_invariants && g_audit_level < 0) {
        return;
    }
    g_audit_oob_materials++;
    if (g_audit_oob_materials <= 16) {
        fprintf(stderr, "[pc_audit] OOB_MATERIAL where=%s idx=%u (0x%x) limit=%u\n",
                where ? where : "?", idx, idx, limit);
    }
}

/* ---------------- Level fast-jump wrappers (IJIM_AUDIT_LEVEL) ------------ */

extern void __real_present_mempak_boot_screen(void);
void __wrap_present_mempak_boot_screen(void)
{
    pc_audit_ensure_init();
    if (g_audit_level >= 0 || g_audit_mode) {
        return;
    }
    __real_present_mempak_boot_screen();
}

extern void __real_present_lucasarts_logo(void);
void __wrap_present_lucasarts_logo(void)
{
    pc_audit_ensure_init();
    if (g_audit_level >= 0 || g_audit_mode) {
        return;
    }
    __real_present_lucasarts_logo();
}

extern void __real_present_title_artwork_menu(uint8_t showNonzeroFlag);
void __wrap_present_title_artwork_menu(uint8_t showNonzeroFlag)
{
    pc_audit_ensure_init();
    if (g_audit_mode) {
        if (!g_audit_level_entered) {
            g_audit_level_entered = 1;
            fprintf(stderr, "[pc_audit] jumping straight into mode=%d\n", g_audit_mode);
        }
        if (g_audit_mode == 1) {
            credits_screen_run(1);
        } else if (g_audit_mode == 2) {
            level_select_screen_run();
        } else if (g_audit_mode == 3) {
            iq_shop_screen_run();
        } else if (g_audit_mode == 4) {
            inst_rec_table_allocator(1);
        }
        return;
    }
    if (g_audit_level >= 0) {
        mode_cell_ptr = (uint32_t)g_audit_level;
        if (!g_audit_level_entered) {
            g_audit_level_entered = 1;
            fprintf(stderr, "[pc_audit] jumping straight into level l%02d (mode_cell_ptr=%u)\n",
                    g_audit_level, mode_cell_ptr);
        }
        return;
    }
    __real_present_title_artwork_menu(showNonzeroFlag);
}

extern void __real_run_attract_hud_loop(void);
void __wrap_run_attract_hud_loop(void)
{
    pc_audit_ensure_init();
    if (g_audit_level >= 0) {
        return;
    }
    __real_run_attract_hud_loop();
}

extern void __real_title_sequence_run(int32_t sceneIdxWord);
void __wrap_title_sequence_run(int32_t sceneIdxWord)
{
    pc_audit_ensure_init();
    if (g_audit_level >= 0) {
        return;
    }
    __real_title_sequence_run(sceneIdxWord);
}

/* ---------------- Runtime invariant traps (IJIM_AUDIT_INVARIANTS) -------- */

extern int32_t __real_sithThing_GetThingIndex(int32_t addr);
int32_t __wrap_sithThing_GetThingIndex(int32_t addr)
{
    pc_audit_ensure_init();
    int32_t idx = __real_sithThing_GetThingIndex(addr);
    if (g_audit_invariants && addr != 0) {
        /* Returns an 8-byte-stride index into world_ptr->head_base (u16 range;
         * large levels like l12 legitimately exceed 14,000 entries). */
        if (idx < 0 || idx >= 65536) {
            g_audit_oob_lookups++;
            if (g_audit_oob_lookups <= 16) {
                fprintf(stderr, "[pc_audit] OOB sithThing_GetThingIndex(0x%08x) -> %d\n",
                        (uint32_t)addr, idx);
            }
        }
    }
    return idx;
}

extern int32_t __real_sithSector_GetSectorIndex(int32_t addr);
int32_t __wrap_sithSector_GetSectorIndex(int32_t addr)
{
    pc_audit_ensure_init();
    int32_t idx = __real_sithSector_GetSectorIndex(addr);
    if (g_audit_invariants && addr != 0) {
        if (idx < 0 || idx >= 4096) {
            g_audit_oob_lookups++;
            if (g_audit_oob_lookups <= 16) {
                fprintf(stderr, "[pc_audit] OOB sithSector_GetSectorIndex(0x%08x) -> %d\n",
                        (uint32_t)addr, idx);
            }
        }
    }
    return idx;
}

extern void *__real_dl_instance_create(void *pInstanceMask, void *ctx, uint16_t id);
void *__wrap_dl_instance_create(void *pInstanceMask, void *ctx, uint16_t id)
{
    pc_audit_ensure_init();
    void *res = __real_dl_instance_create(pInstanceMask, ctx, id);
    if (g_audit_invariants && res == NULL) {
        g_audit_null_models++;
        if (g_audit_null_models <= 16) {
            fprintf(stderr, "[pc_audit] NULL dl_instance_create(mask=%p, ctx=%p, id=%u)\n",
                    pInstanceMask, ctx, (unsigned)id);
        }
    }
    return res;
}

extern void *__real_sithThing_CreateFromTemplate(void *pTemplateThing, int32_t posWord,
                                                 int32_t orientWord, void *pSector,
                                                 int32_t parentThingWord);
void *__wrap_sithThing_CreateFromTemplate(void *pTemplateThing, int32_t posWord,
                                          int32_t orientWord, void *pSector,
                                          int32_t parentThingWord)
{
    pc_audit_ensure_init();
    void *res = __real_sithThing_CreateFromTemplate(pTemplateThing, posWord, orientWord,
                                                   pSector, parentThingWord);
    if (g_audit_invariants && pTemplateThing != NULL && res == NULL) {
        g_audit_null_things++;
        if (g_audit_null_things <= 16) {
            fprintf(stderr, "[pc_audit] NULL sithThing_CreateFromTemplate(tmpl=%p, sec=%p)\n",
                    pTemplateThing, pSector);
        }
    }
    return res;
}

extern uint32_t __real_sndFXStartEx(uint16_t fid, uint8_t vol, uint8_t pan, uint8_t prio);
uint32_t __wrap_sndFXStartEx(uint16_t fid, uint8_t vol, uint8_t pan, uint8_t prio)
{
    pc_audit_ensure_init();
    uint32_t ret = __real_sndFXStartEx(fid, vol, pan, prio);
    if (g_audit_invariants || g_audit_weapons) {
        g_audit_sfx_calls++;
        /* Note: in IJIM's sithSoundMixer, sound_id = (soundIdWord & 0x3FF) - 1, so
         * valid MusyX FX IDs are in [0, 0x3FE] (e.g. l15 ambient_snd_id=1 -> fid=0).
         * Flag sentinel 0xFFFF or any out-of-range/byte-swapped FX ID >= 0x400. */
        if (fid == 0xFFFFu || fid >= 0x400u) {
            g_audit_invalid_sfx++;
            if (g_audit_invalid_sfx <= 16) {
                fprintf(stderr, "[pc_audit] INVALID_SFX sndFXStartEx(fid=0x%04x vol=%u pan=%u prio=%u) -> 0x%08x\n",
                        (unsigned)fid, (unsigned)vol, (unsigned)pan, (unsigned)prio, ret);
            }
        }
    }
    return ret;
}

extern void __real_sithPlayer_Update(uint32_t *ppPlayer);
void __wrap_sithPlayer_Update(uint32_t *ppPlayer)
{
    pc_audit_ensure_init();
    if (g_audit_weapons && ppPlayer != NULL && *ppPlayer != 0) {
        void *player = (void *)(uintptr_t)(*ppPlayer);
        g_audit_weapon_tick++;
        if (!g_audit_weapons_unlocked && g_audit_weapon_tick >= 40) {
            g_audit_weapons_unlocked = 1;
            for (int i = 1; i <= 52; i++) {
                if (sithInventory_GetType(i) != NULL) {
                    sithInventory_SetInventoryAvailable(i, 1);
                    sithInventory_SetInventoryDisabled(i, 0);
                    sithInventory_SetInventory(player, i, 50.0f);
                }
            }
            fprintf(stderr, "[pc_audit] WEAPON_TEST unlocked inventory slots 1..52\n");
        }
        if (g_audit_weapons_unlocked &&
            g_audit_weapon_idx < (int)(sizeof(kAuditWeaponIds) / sizeof(kAuditWeaponIds[0])) &&
            ((g_audit_weapon_tick - 40) % 45) == 0) {
            int wid = kAuditWeaponIds[g_audit_weapon_idx++];
            if (sithInventory_GetType(wid) != NULL) {
                int32_t sel = sithWeapon_SelectWeapon((int32_t)(uintptr_t)player, wid);
                sithInventory_SetCurrentItem((uint16_t)wid);
                g_audit_weapons_tested++;
                fprintf(stderr, "[pc_audit] WEAPON_TEST select id=%d ok=%d tick=%d\n",
                        wid, sel, g_audit_weapon_tick);
            }
        }
    }
    __real_sithPlayer_Update(ppPlayer);
}
