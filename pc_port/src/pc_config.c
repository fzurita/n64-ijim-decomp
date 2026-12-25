/* pc_config.c — [ws5Pack] see pc_config.h for schema/precedence. */
#define _GNU_SOURCE
#include "pc_config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#include <pthread.h>
#include <limits.h>
#endif

/* [pcWinDeploy law, cf. pc_interactive.cpp] MinGW CRT has no setenv:
 * _putenv("NAME=value") is the spelling. */
#ifdef _WIN32
static int pc_setenv(const char *name_, const char *value_)
{
    char buf_[1024];
    if (!name_ || !value_) {
        return -1;
    }
    size_t ln_ = strlen(name_), lv_ = strlen(value_);
    if (ln_ + lv_ + 2u > sizeof buf_) {
        return -1;
    }
    memcpy(buf_, name_, ln_);
    buf_[ln_] = '=';
    memcpy(buf_ + ln_ + 1u, value_, lv_ + 1u);
    return _putenv(buf_);
}
#define setenv(name_, value_, ov_) pc_setenv((name_), (value_))
#endif

static pc_config_t g_cfg;
static volatile int g_verbose;
static volatile int g_physics_fps_live = 0; /* 0 = lazy-init from env/cfg */
static volatile int g_max_fps_live = 0;     /* 0 = lazy-init from env/cfg */
#ifdef _WIN32
static volatile long g_once_done;
#else
static pthread_once_t g_once = PTHREAD_ONCE_INIT;
#endif

/* SDL3 scancode defaults = pre-ws5Pack hardcoded latch (pc_interactive.cpp).
 * SDL_GAMEPAD_BUTTON_*: SOUTH0 EAST1 WEST2 NORTH3 START6 LSH9 RSH10
 * DUP11 DDOWN12 DLEFT13 DRIGHT14 (sdl3-win SDL_gamepad.h enum order). */
static void cfg_defaults(pc_config_t *c)
{
    memset(c, 0, sizeof(*c));
    c->ram_mb = 8;
    c->volume = 100;
    c->show_stats = 1;
    c->widescreen = 1;
    c->physics_fps = 60;
    c->max_fps = 120;
    c->bind[PC_BIND_A] = 44;             /* SPACE (alt J=13) */
    c->bind[PC_BIND_B] = 14;             /* K (alt LCTRL=224) */
    c->bind[PC_BIND_Z] = 225;            /* LSHIFT (alt Z=29) */
    c->bind[PC_BIND_START] = 40;         /* RETURN */
    c->bind[PC_BIND_L] = 20;             /* Q */
    c->bind[PC_BIND_R] = 8;              /* E */
    c->bind[PC_BIND_DUP] = 82;           /* UP */
    c->bind[PC_BIND_DDOWN] = 81;         /* DOWN */
    c->bind[PC_BIND_DLEFT] = 80;         /* LEFT */
    c->bind[PC_BIND_DRIGHT] = 79;        /* RIGHT */
    c->bind[PC_BIND_CU] = 51;            /* SEMICOLON */
    c->bind[PC_BIND_CD] = 55;            /* PERIOD */
    c->bind[PC_BIND_CL] = 54;            /* COMMA */
    c->bind[PC_BIND_CR] = 56;            /* SLASH */
    c->pad_bind[PC_BIND_A] = 0;          /* SOUTH */
    c->pad_bind[PC_BIND_B] = 1;          /* EAST (+WEST alias in latch) */
    c->pad_bind[PC_BIND_Z] = 3;          /* NORTH */
    c->pad_bind[PC_BIND_START] = 6;      /* START */
    c->pad_bind[PC_BIND_L] = 9;          /* LEFTSHOULDER */
    c->pad_bind[PC_BIND_R] = 10;         /* RIGHTSHOULDER */
    c->pad_bind[PC_BIND_DUP] = 11;       /* DPAD_UP */
    c->pad_bind[PC_BIND_DDOWN] = 12;     /* DPAD_DOWN */
    c->pad_bind[PC_BIND_DLEFT] = 13;     /* DPAD_LEFT */
    c->pad_bind[PC_BIND_DRIGHT] = 14;    /* DPAD_RIGHT */
    c->pad_bind[PC_BIND_CU] = PC_PAD_RSTICK_U;
    c->pad_bind[PC_BIND_CD] = PC_PAD_RSTICK_D;
    c->pad_bind[PC_BIND_CL] = PC_PAD_RSTICK_L;
    c->pad_bind[PC_BIND_CR] = PC_PAD_RSTICK_R;
}

void pc_config_exe_dir(char *out, unsigned out_sz)
{
    out[0] = 0;
#ifdef _WIN32
    char p[1024];
    DWORD n = GetModuleFileNameA(NULL, p, sizeof(p));
    if (!n || n >= sizeof(p)) {
        return;
    }
    char *s = strrchr(p, '\\');
    if (!s) {
        s = strrchr(p, '/');
    }
    if (!s) {
        return;
    }
    *s = 0;
    snprintf(out, out_sz, "%s", p);
#else
    char p[1024];
    ssize_t n = readlink("/proc/self/exe", p, sizeof(p) - 1);
    if (n <= 0) {
        return;
    }
    p[n] = 0;
    char *s = strrchr(p, '/');
    if (!s) {
        return;
    }
    *s = 0;
    snprintf(out, out_sz, "%s", p);
#endif
}

static int file_exists(const char *p)
{
    struct stat st;
    return p && p[0] && stat(p, &st) == 0;
}

static void user_config_path(char *out, unsigned sz)
{
    out[0] = 0;
#ifdef _WIN32
    const char *la = getenv("LOCALAPPDATA");
    if (la && la[0])
        snprintf(out, sz, "%s\\ijim\\ijim_pc.cfg", la);
#else
    const char *x = getenv("XDG_CONFIG_HOME");
    if (x && x[0]) {
        snprintf(out, sz, "%s/ijim/ijim_pc.cfg", x);
        return;
    }
    const char *h = getenv("HOME");
    if (h && h[0])
        snprintf(out, sz, "%s/.config/ijim/ijim_pc.cfg", h);
#endif
}

static char *trim(char *s)
{
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n')
        s++;
    char *e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' ||
                    e[-1] == '\n'))
        *--e = 0;
    return s;
}

static const char *const kBindNames[PC_BIND_COUNT] = {
    "a", "b", "z", "start", "l", "r",
    "dup", "ddown", "dleft", "dright",
    "cu", "cd", "cl", "cr"
};

static void cfg_apply_kv(pc_config_t *c, const char *k, const char *v)
{
    int iv = atoi(v);
    if (!strcmp(k, "window_width")) {
        c->width = iv < 0 ? 0 : iv;
    }
    else if (!strcmp(k, "window_height")) c->height = iv < 0 ? 0 : iv;
    else if (!strcmp(k, "window_x")) {
        c->pos_x = iv;
        c->has_pos |= 1;
    } else if (!strcmp(k, "window_y")) {
        c->pos_y = iv;
        c->has_pos |= 2;
    }
    else if (!strcmp(k, "fullscreen")) c->fullscreen = iv != 0;
    else if (!strcmp(k, "widescreen"))
        c->widescreen = (iv < 0) ? 0 : (iv > 2) ? 2 : iv;
    else if (!strcmp(k, "ram_mb")) c->ram_mb = (iv == 8) ? 8 : 4;
    else if (!strcmp(k, "audio_volume"))
        c->volume = iv < 0 ? 0 : iv > 150 ? 150 : iv;
    else if (!strcmp(k, "audio_mute")) c->mute = iv != 0;
    else if (!strcmp(k, "saves_enabled")) c->saves_on = iv != 0;
    else if (!strcmp(k, "verbose")) c->verbose = iv != 0;
    else if (!strcmp(k, "show_stats")) c->show_stats = iv != 0;
    else if (!strcmp(k, "device_mode")) c->device_mode = (iv != 0) ? 1 : 0;
    else if (!strcmp(k, "state_slot"))
        c->state_slot = (iv < 0) ? 0 : (iv > 9) ? 9 : iv;
    else if (!strcmp(k, "physics_fps"))
        c->physics_fps = (iv <= 30) ? 30 : 60;
    else if (!strcmp(k, "max_fps"))
        c->max_fps = (iv < 30) ? 30 : (iv > 120) ? 120 : iv;
    else if (!strcmp(k, "eeprom_path"))
        snprintf(c->eeprom_path, sizeof(c->eeprom_path), "%s", v);
    else if (!strcmp(k, "pak_path"))
        snprintf(c->pak_path, sizeof(c->pak_path), "%s", v);
    else if (!strcmp(k, "rom_path"))
        snprintf(c->rom_path, sizeof(c->rom_path), "%s", v);
    else if (!strncmp(k, "key_", 4)) {
        for (int i = 0; i < PC_BIND_COUNT; i++)
            if (!strcmp(k + 4, kBindNames[i])) {
                c->bind[i] = iv;
            }
    } else if (!strncmp(k, "pad_", 4)) {
        for (int i = 0; i < PC_BIND_COUNT; i++)
            if (!strcmp(k + 4, kBindNames[i])) {
                c->pad_bind[i] = iv;
            }
    }
    /* unknown keys ignored (forward/backward compatible) */
}

static void cfg_load_file(pc_config_t *c, const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f) {
        return;
    }
    int saw_pad_dpad = 0;
    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        char *s = trim(line);
        if (!s[0] || s[0] == '#' || s[0] == ';') {
            continue;
        }
        char *eq = strchr(s, '=');
        if (!eq) {
            continue;
        }
        *eq = 0;
        char *k = trim(s);
        if (!strcmp(k, "pad_dup") || !strcmp(k, "pad_ddown") ||
            !strcmp(k, "pad_dleft") || !strcmp(k, "pad_dright"))
            saw_pad_dpad = 1;
        cfg_apply_kv(c, k, trim(eq + 1));
    }
    fclose(f);
    /* Auto-migrate legacy configs that stored D-pad (11..14) in pad_cu..cr
     * before D-pad rows and virtual R-Stick bindings were added. */
    if (!saw_pad_dpad &&
        c->pad_bind[PC_BIND_CU] == 11 && c->pad_bind[PC_BIND_CD] == 12 &&
        c->pad_bind[PC_BIND_CL] == 13 && c->pad_bind[PC_BIND_CR] == 14) {
        c->pad_bind[PC_BIND_CU] = PC_PAD_RSTICK_U;
        c->pad_bind[PC_BIND_CD] = PC_PAD_RSTICK_D;
        c->pad_bind[PC_BIND_CL] = PC_PAD_RSTICK_L;
        c->pad_bind[PC_BIND_CR] = PC_PAD_RSTICK_R;
    }
    c->loaded = 1;
    snprintf(c->path, sizeof(c->path), "%s", path);
}

static void cfg_init(void)
{
    cfg_defaults(&g_cfg);
    const char *env = getenv("IJIM_PC_CONFIG");
    if (env && (!strcmp(env, "off") || !strcmp(env, "none") ||
                !strcmp(env, "0"))) {
        g_cfg.disabled = 1;
        if (g_verbose) {
            fprintf(stderr, "[pc_config] disabled via IJIM_PC_CONFIG=%s\n", env);
        }
        return;
    }
    char exe_dir[1024];
    pc_config_exe_dir(exe_dir, sizeof(exe_dir));
    char cand[1024];
    const char *chosen = NULL;
    if (env && env[0] && file_exists(env)) {
        chosen = env;
    } else {
        snprintf(cand, sizeof(cand), "%s/ijim_pc.cfg", exe_dir);
        if (exe_dir[0] && file_exists(cand)) {
            cfg_load_file(&g_cfg, cand);
            chosen = cand;
        } else {
            char up[1024];
            user_config_path(up, sizeof(up));
            if (up[0] && file_exists(up))
                cfg_load_file(&g_cfg, up);
        }
        if (env && env[0] && !chosen)
            fprintf(stderr, "[pc_config] WARNING: IJIM_PC_CONFIG=%s "
                            "not found; using defaults\n", env);
    }
    if (chosen == env && env && env[0])
        cfg_load_file(&g_cfg, env);
    if (!g_cfg.path[0] && exe_dir[0])
        snprintf(g_cfg.path, sizeof(g_cfg.path), "%s/ijim_pc.cfg", exe_dir);
    const char *ve = getenv("IJIM_VERBOSE");
    if ((ve && ve[0] == '1') || g_cfg.verbose) {
        g_verbose = 1;
    }
    /* one summary line always (error+summary class) */
    fprintf(stderr,
            "[pc_config] %s%s win=%dx%d fs=%d wide=%d ram=%d vol=%d mute=%d "
            "saves=%d phys=%d max_fps=%d verbose=%d path=%s\n",
            g_cfg.loaded ? "loaded" : "defaults (no file)",
            g_cfg.disabled ? " DISABLED" : "",
            g_cfg.width, g_cfg.height, g_cfg.fullscreen, g_cfg.widescreen,
            g_cfg.ram_mb, g_cfg.volume, g_cfg.mute, g_cfg.saves_on,
            g_cfg.physics_fps, g_cfg.max_fps,
            g_verbose, g_cfg.path[0] ? g_cfg.path : "(none)");
}

void pc_config_init_once(void)
{
#ifdef _WIN32
    if (g_once_done) {
        return;
    }
    g_once_done = 1;
    cfg_init();
#else
    pthread_once(&g_once, cfg_init);
#endif
}

const pc_config_t *pc_config_get(void)
{
    pc_config_init_once();
    return &g_cfg;
}

pc_config_t *pc_config_mut(void)
{
    pc_config_init_once();
    return &g_cfg;
}

int pc_verbose(void)
{
    const char *ve = getenv("IJIM_VERBOSE");
    if (ve && ve[0] == '1') {
        return 1;
    }
    return g_verbose;
}

void pc_config_set_verbose(int on)
{
    if (on) {
        g_verbose = 1;
        setenv("IJIM_VERBOSE", "1", 1);
    }
}

void pc_config_reset_bindings(void)
{
    pc_config_t d;
    cfg_defaults(&d);
    memcpy(g_cfg.bind, d.bind, sizeof(d.bind));
    memcpy(g_cfg.pad_bind, d.pad_bind, sizeof(d.pad_bind));
}

int pc_physics_fps_mode(void)
{
    int v = g_physics_fps_live;
    if (v != 0) {
        return v;
    }
    pc_config_init_once();
    const char *e = getenv("IJIM_PHYSICS_FPS");
    if (e && e[0]) {
        v = (atoi(e) <= 30) ? 30 : 60;
    } else {
        v = (g_cfg.physics_fps <= 30) ? 30 : 60;
    }
    g_physics_fps_live = v;
    return v;
}

void pc_set_physics_fps_mode(int fps)
{
    int v = (fps <= 30) ? 30 : 60;
    g_physics_fps_live = v;
    pc_config_init_once();
    g_cfg.physics_fps = v;
}

int pc_max_fps_cap(void)
{
    int v = g_max_fps_live;
    if (v != 0) {
        return v;
    }
    pc_config_init_once();
    const char *e = getenv("IJIM_MAX_FPS");
    if (e && e[0]) {
        v = atoi(e);
    } else {
        v = g_cfg.max_fps;
    }
    if (v < 30) {
        v = 30;
    }
    if (v > 120) {
        v = 120;
    }
    g_max_fps_live = v;
    return v;
}

void pc_set_max_fps_cap(int fps)
{
    int v = (fps < 30) ? 30 : (fps > 120) ? 120 : fps;
    g_max_fps_live = v;
    pc_config_init_once();
    g_cfg.max_fps = v;
}

const char *pc_config_path(void)
{
    pc_config_init_once();
    return g_cfg.path;
}

int pc_config_save(void)
{
    pc_config_init_once();
    if (g_cfg.disabled || !g_cfg.path[0]) {
        return -1;
    }
    char tmp[1088];
    snprintf(tmp, sizeof(tmp), "%s.tmp", g_cfg.path);
    FILE *f = fopen(tmp, "w");
    if (!f) {
        fprintf(stderr, "[pc_config] save open %s: %s\n", tmp,
                strerror(errno));
        return -1;
    }
    fprintf(f, "# ijim_pc.cfg — pc_port user config (ws5Pack)\n");
    fprintf(f, "# precedence: env > this file > built-in defaults\n");
    fprintf(f, "window_width=%d\nwindow_height=%d\n",
            g_cfg.width, g_cfg.height);
    if (g_cfg.has_pos == 3) {
        fprintf(f, "window_x=%d\nwindow_y=%d\n", g_cfg.pos_x, g_cfg.pos_y);
    }
    fprintf(f, "fullscreen=%d\n"
            "widescreen=%d\nram_mb=%d\naudio_volume=%d\naudio_mute=%d\n"
            "saves_enabled=%d\nverbose=%d\nshow_stats=%d\ndevice_mode=%d\n"
            "state_slot=%d\nphysics_fps=%d\nmax_fps=%d\n",
            g_cfg.fullscreen, g_cfg.widescreen,
            g_cfg.ram_mb, g_cfg.volume, g_cfg.mute, g_cfg.saves_on,
            g_cfg.verbose, g_cfg.show_stats, g_cfg.device_mode,
            (g_cfg.state_slot < 0) ? 0 : (g_cfg.state_slot > 9) ? 9 : g_cfg.state_slot,
            (g_cfg.physics_fps <= 30) ? 30 : 60,
            (g_cfg.max_fps < 30) ? 30 : (g_cfg.max_fps > 120) ? 120 : g_cfg.max_fps);
    if (g_cfg.eeprom_path[0])
        fprintf(f, "eeprom_path=%s\n", g_cfg.eeprom_path);
    if (g_cfg.pak_path[0])
        fprintf(f, "pak_path=%s\n", g_cfg.pak_path);
    if (g_cfg.rom_path[0])
        fprintf(f, "rom_path=%s\n", g_cfg.rom_path);
    for (int i = 0; i < PC_BIND_COUNT; i++)
        fprintf(f, "key_%s=%d\n", kBindNames[i], g_cfg.bind[i]);
    for (int i = 0; i < PC_BIND_COUNT; i++)
        fprintf(f, "pad_%s=%d\n", kBindNames[i], g_cfg.pad_bind[i]);
    fclose(f);
#ifdef _WIN32
    if (!MoveFileExA(tmp, g_cfg.path, MOVEFILE_REPLACE_EXISTING)) {
        fprintf(stderr, "[pc_config] save MoveFileExA %s: GetLastError=%lu\n",
                tmp, (unsigned long)GetLastError());
        remove(tmp);
        return -1;
    }
#else
    if (rename(tmp, g_cfg.path) != 0) {
        fprintf(stderr, "[pc_config] save rename %s: %s\n", tmp,
                strerror(errno));
        remove(tmp);
        return -1;
    }
#endif
    fprintf(stderr, "[pc_config] saved %s\n", g_cfg.path);
    return 0;
}
