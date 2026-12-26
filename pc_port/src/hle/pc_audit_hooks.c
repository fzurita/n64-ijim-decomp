/* pc_audit_hooks.c — Inert, env-var-gated headless soak & runtime invariant
 * audit hooks linked via GNU ld --wrap into pc_port_boot.
 *
 * When neither IJIM_AUDIT_LEVEL nor IJIM_AUDIT_INVARIANTS is set, every
 * wrapper immediately forwards to __real_* with zero behavior change.
 *
 * Environment variables:
 *   IJIM_AUDIT_LEVEL=<0..16>  Jump straight past boot/logo/title/intro screens
 *                             into level l00..l16 for automated multi-level soaks.
 *   IJIM_AUDIT_INVARIANTS=1   Trap and count OOB thing/sector index lookups,
 *                             NULL model/thing creations, and unhandled assets;
 *                             prints [pc_audit] SUMMARY at process exit.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

extern uint32_t mode_cell_ptr;
extern uint32_t world_ptr;

static int g_audit_init_done = 0;
static int g_audit_level = -1;
static int g_audit_invariants = 0;
static int g_audit_level_entered = 0;

static unsigned long long g_audit_oob_lookups = 0;
static unsigned long long g_audit_null_models = 0;
static unsigned long long g_audit_null_things = 0;
static unsigned long long g_audit_unhandled_assets = 0;
static unsigned long long g_audit_oob_materials = 0;

static void pc_audit_print_summary(void)
{
    if (g_audit_level < 0 && !g_audit_invariants) {
        return;
    }
    fprintf(stderr,
            "[pc_audit] SUMMARY level=%d oob_lookups=%llu null_models=%llu "
            "null_things=%llu unhandled_assets=%llu oob_materials=%llu\n",
            g_audit_level,
            g_audit_oob_lookups,
            g_audit_null_models,
            g_audit_null_things,
            g_audit_unhandled_assets,
            g_audit_oob_materials);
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
    const char *inv = getenv("IJIM_AUDIT_INVARIANTS");
    if (inv && inv[0] == '1') {
        g_audit_invariants = 1;
    }
    if (g_audit_level >= 0 || g_audit_invariants) {
        atexit(pc_audit_print_summary);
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
    if (g_audit_level >= 0) {
        return;
    }
    __real_present_mempak_boot_screen();
}

extern void __real_present_lucasarts_logo(void);
void __wrap_present_lucasarts_logo(void)
{
    pc_audit_ensure_init();
    if (g_audit_level >= 0) {
        return;
    }
    __real_present_lucasarts_logo();
}

extern void __real_present_title_artwork_menu(uint8_t showNonzeroFlag);
void __wrap_present_title_artwork_menu(uint8_t showNonzeroFlag)
{
    pc_audit_ensure_init();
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
