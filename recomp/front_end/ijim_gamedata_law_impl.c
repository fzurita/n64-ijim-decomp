/* ijim_gamedata_law_impl.c — [ownerMenuUiOUM829] non-inline twin of
 * front_end/ijim_gamedata_law.h: cfg dir mkdir, storage.cfg + bindings.cfg
 * round-trip, default map, describe. Compiled ONCE into ijim_v2_exec (and
 * linked into the ctest leaf) so every consumer shares one implementation.
 * Pure host file I/O + tables: no SDL, no X11, no Vulkan, no guest state. */
#include "ijim_gamedata_law.h"

#include <errno.h>
#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

int ijim_cfg_ensure_dir(const char *dir)
{
	char tmp[600];
	snprintf(tmp, sizeof tmp, "%s", dir);
	for (char *s = tmp + 1; *s; s++)
	{
		if (*s == '/' || *s == '\\')
		{
#ifdef _WIN32
			if (s == tmp + 2 && tmp[1] == ':')
				continue;
			*s = '\0';
			_mkdir(tmp);
			*s = '/';
#else
			*s = '\0';
			mkdir(tmp, 0775);
			*s = '/';
#endif
		}
	}
#ifdef _WIN32
	if (_mkdir(tmp) != 0 && errno != EEXIST)
#else
	if (mkdir(tmp, 0775) != 0 && errno != EEXIST)
#endif
		return -1;
	return 0;
}

/* ---- storage.cfg --------------------------------------------------------
 * Format (line-oriented, trivially greppable):
 *   # ijim storage.cfg v1
 *   data_dir=/path/to/gamedata
 */
int ijim_storage_eep_exists(char *buf, size_t len)
{
	ijim_storage st;
	char cfg[700];
	char dir[600];
	ijim_cfg_dir(cfg, sizeof cfg);
	snprintf(cfg + strlen(cfg), sizeof(cfg) - strlen(cfg), "/storage.cfg");
	if (ijim_storage_load(cfg, &st) != 0)
		memset(&st, 0, sizeof st);
	ijim_storage_eep_path(&st, buf, len);
	(void)dir;
	FILE *f = fopen(buf, "rb");
	if (!f)
		return 0;
	fclose(f);
	return 1;
}

/* ---- [saveEepromAndStatesUi] atomic write + ui_prefs -------------------- */
int ijim_atomic_write_file(const char *path, const void *data, size_t len)
{
	if (!path || !path[0] || (!data && len > 0))
		return -1;
	/* Ensure parent directory exists (dir before last '/' or '\\'). */
	{
		char parent[1024];
		const char *slash = NULL;
		for (const char *p = path; *p; p++)
			if (*p == '/' || *p == '\\') slash = p;
		if (slash && slash != path) {
			size_t n = (size_t)(slash - path);
			if (n >= sizeof parent) return -1;
			memcpy(parent, path, n);
			parent[n] = '\0';
			ijim_cfg_ensure_dir(parent);
		}
	}
	size_t plen = strlen(path);
	char *tmp = (char *)malloc(plen + 8u);
	if (!tmp)
		return -1;
	snprintf(tmp, plen + 8u, "%s.tmp", path);
	FILE *f = fopen(tmp, "wb");
	if (!f) { free(tmp); return -1; }
	size_t nw = len ? fwrite(data, 1, len, f) : 0;
	int fl = fflush(f);
	int cl = fclose(f);
	if (nw != len || fl != 0 || cl != 0) {
		remove(tmp);
		free(tmp);
		return -1;
	}
#ifdef _WIN32
	if (!MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
		remove(tmp);
		free(tmp);
		return -1;
	}
#else
	if (rename(tmp, path) != 0) {
		remove(tmp);
		free(tmp);
		return -1;
	}
#endif
	free(tmp);
	return 0;
}

void ijim_ui_prefs_default(ijim_ui_prefs *o)
{
	o->show_stats = 1;
	o->state_slot = 0;
	o->volume = -1;
	o->mute = 0;
	o->widescreen = 0;
	o->win_w = 0;
	o->win_h = 0;
}

static int clamp_slot(int v) { return v < 0 ? 0 : (v > 9 ? 9 : v); }

int ijim_ui_prefs_load(const char *path, ijim_ui_prefs *out)
{
	ijim_ui_prefs_default(out);
	FILE *f = fopen(path, "rb");
	if (!f)
		return -1;
	char line[128];
	int parsed = 0;
	while (fgets(line, sizeof line, f)) {
		if (strncmp(line, "show_stats=", 11) == 0) {
			out->show_stats = atoi(line + 11) ? 1 : 0;
			parsed = 1;
		} else if (strncmp(line, "state_slot=", 11) == 0) {
			out->state_slot = clamp_slot(atoi(line + 11));
			parsed = 1;
		} else if (strncmp(line, "volume=", 7) == 0) {
			int v = atoi(line + 7);
			out->volume = v < 0 ? -1 : (v > 150 ? 150 : v);
			parsed = 1;
		} else if (strncmp(line, "mute=", 5) == 0) {
			out->mute = atoi(line + 5) ? 1 : 0;
			parsed = 1;
		} else if (strncmp(line, "widescreen=", 11) == 0) {
			out->widescreen = atoi(line + 11) ? 1 : 0;
			parsed = 1;
		} else if (strncmp(line, "win_w=", 6) == 0) {
			int v = atoi(line + 6);
			out->win_w = (v >= 320 && v <= 7680) ? v : 0;
			parsed = 1;
		} else if (strncmp(line, "win_h=", 6) == 0) {
			int v = atoi(line + 6);
			out->win_h = (v >= 240 && v <= 4320) ? v : 0;
			parsed = 1;
		}
	}
	fclose(f);
	return parsed ? 0 : -2;
}

int ijim_ui_prefs_save(const char *path, const ijim_ui_prefs *in)
{
	char text[384];
	int vol = in->volume < 0 ? -1 : (in->volume > 150 ? 150 : in->volume);
	int ww = (in->win_w >= 320 && in->win_w <= 7680) ? in->win_w : 0;
	int wh = (in->win_h >= 240 && in->win_h <= 4320) ? in->win_h : 0;
	int n = snprintf(text, sizeof text,
	                 "# ijim ui_prefs.cfg v1\nshow_stats=%d\nstate_slot=%d\nvolume=%d\nmute=%d\nwidescreen=%d\nwin_w=%d\nwin_h=%d\n",
	                 in->show_stats ? 1 : 0, clamp_slot(in->state_slot), vol,
	                 in->mute ? 1 : 0, in->widescreen ? 1 : 0, ww, wh);
	if (n < 0)
		return -1;
	return ijim_atomic_write_file(path, text, (size_t)n);
}

int ijim_storage_save(const char *path, const ijim_storage *s)
{
	FILE *f = fopen(path, "wb");
	if (!f)
		return -1;
	fprintf(f, "# ijim storage.cfg v1\n");
	fprintf(f, "data_dir=%s\n", s && s->data_dir[0] ? s->data_dir : "");
	fclose(f);
	return 0;
}

int ijim_storage_load(const char *path, ijim_storage *out)
{
	memset(out, 0, sizeof *out);
	FILE *f = fopen(path, "rb");
	if (!f)
		return -1;
	char line[640];
	int parsed = 0;
	while (fgets(line, sizeof line, f))
	{
		if (line[0] == '#' || line[0] == '\n')
			continue;
		if (strncmp(line, "data_dir=", 9) == 0)
		{
			char *v = line + 9;
			size_t n = strlen(v);
			while (n && (v[n - 1] == '\n' || v[n - 1] == '\r'))
				v[--n] = '\0';
			snprintf(out->data_dir, sizeof out->data_dir, "%s", v);
			parsed = 1;
		}
	}
	fclose(f);
	return parsed ? 0 : -2;
}

/* ---- bindings.cfg ------------------------------------------------------
 * Format (one line per field; hex for keysyms, decimal for sdl/pad):
 *   # ijim bindings.cfg v1
 *   device=gamepad
 *   A.key=0x00000020,0x0000006a
 *   A.sdl=44,13
 *   A.pad=0
 *   ...
 * Missing fields fall back to the shipped default for that action; an
 * unbound slot prints as -1.
 */
static const char *const s_act_tag[IJIM_ACT_COUNT] = {
	"A", "B", "Z", "START", "L", "R",
	"DUP", "DDOWN", "DLEFT", "DR",
	"CUP", "CDOWN", "CLEFT", "CRIGHT"
};

void ijim_bindings_default(ijim_bindings *o)
{
	memset(o, 0, sizeof *o);
	o->device = IJIM_DEV_GAMEPAD;   /* gwpc825 merged posture: pad live    */
	for (int i = 0; i < IJIM_ACT_COUNT; i++)
	{
		o->b[i].key_x11[0] = IJIM_BIND_NONE;
		o->b[i].key_x11[1] = IJIM_BIND_NONE;
		o->b[i].key_sdl[0] = (int16_t)IJIM_BIND_NONE;
		o->b[i].key_sdl[1] = (int16_t)IJIM_BIND_NONE;
		o->b[i].pad_btn = (int16_t)IJIM_BIND_NONE;
	}
	/* Keyboard slots: EXACT current map (play566_interact.c sample_input
	 * SDL branch + rdp_be_impl.cpp XlibPlatform::poll_pad keysym list). */
#define DEFK(act, x0, x1, s0, s1) do { \
	o->b[act].key_x11[0] = (x0); o->b[act].key_x11[1] = (x1); \
	o->b[act].key_sdl[0] = (int16_t)(s0); o->b[act].key_sdl[1] = (int16_t)(s1); } while (0)
	DEFK(IJIM_ACT_A,     0x00000020 /*space*/, 0x0000006a /*j*/,  44 /*SPACE*/, 13 /*J*/);
	DEFK(IJIM_ACT_B,     0x0000006b /*k*/,     0x0000ffe3 /*Ctrl_L*/, 14 /*K*/, 224 /*LCTRL*/);
	DEFK(IJIM_ACT_Z,     0x0000ffe1 /*Shift_L*/, 0x0000007a /*z*/, 225 /*LSHIFT*/, 29 /*Z*/);
	DEFK(IJIM_ACT_START, 0x0000ff0d /*Return*/, IJIM_BIND_NONE,    40 /*RETURN*/, -1);
	DEFK(IJIM_ACT_L,     0x00000071 /*q*/,     IJIM_BIND_NONE,    20 /*Q*/, -1);
	DEFK(IJIM_ACT_R,     0x00000065 /*e*/,     IJIM_BIND_NONE,    8 /*E*/, -1);
	DEFK(IJIM_ACT_DUP,    0x0000ff52 /*Up*/,    IJIM_BIND_NONE,  82 /*UP*/,    -1);
	DEFK(IJIM_ACT_DDOWN,  0x0000ff54 /*Down*/,  IJIM_BIND_NONE,  81 /*DOWN*/,  -1);
	DEFK(IJIM_ACT_DLEFT,  0x0000ff51 /*Left*/,  IJIM_BIND_NONE,  80 /*LEFT*/,  -1);
	DEFK(IJIM_ACT_DR,     0x0000ff53 /*Right*/, IJIM_BIND_NONE,  79 /*RIGHT*/, -1);
	DEFK(IJIM_ACT_CUP,    0x0000003b /*;*/,     IJIM_BIND_NONE,  51 /*;*/,     -1);
	DEFK(IJIM_ACT_CDOWN,  0x0000002e /*.*/,     IJIM_BIND_NONE,  55 /*.*/,     -1);
	DEFK(IJIM_ACT_CLEFT,  0x0000002c /*,*/,     IJIM_BIND_NONE,  54 /*,*/,     -1);
	DEFK(IJIM_ACT_CRIGHT, 0x0000002f /* slash */, IJIM_BIND_NONE,  56 /* slash */, -1);
#undef DEFK
	/* Gamepad slots: SDL_GAMEPAD_BUTTON_* indices + virtual trigger/R-stick codes. */
	o->b[IJIM_ACT_A].pad_btn      = 0;   /* A / South       */
	o->b[IJIM_ACT_B].pad_btn      = 1;   /* B / East        */
	o->b[IJIM_ACT_Z].pad_btn      = 3;   /* Y / North       */
	o->b[IJIM_ACT_START].pad_btn  = 6;   /* START           */
	o->b[IJIM_ACT_L].pad_btn      = 9;   /* LEFTSHOULDER    */
	o->b[IJIM_ACT_R].pad_btn      = 10;  /* RIGHTSHOULDER   */
	o->b[IJIM_ACT_DUP].pad_btn    = 11;  /* DPAD_UP         */
	o->b[IJIM_ACT_DDOWN].pad_btn  = 12;  /* DPAD_DOWN       */
	o->b[IJIM_ACT_DLEFT].pad_btn  = 13;  /* DPAD_LEFT       */
	o->b[IJIM_ACT_DR].pad_btn     = 14;  /* DPAD_RIGHT      */
	o->b[IJIM_ACT_CUP].pad_btn    = IJIM_PAD_RSTICK_U;
	o->b[IJIM_ACT_CDOWN].pad_btn  = IJIM_PAD_RSTICK_D;
	o->b[IJIM_ACT_CLEFT].pad_btn  = IJIM_PAD_RSTICK_L;
	o->b[IJIM_ACT_CRIGHT].pad_btn = IJIM_PAD_RSTICK_R;
}

int ijim_bindings_save(const char *path, const ijim_bindings *b)
{
	FILE *f = fopen(path, "wb");
	if (!f)
		return -1;
	fprintf(f, "# ijim bindings.cfg v1\n");
	fprintf(f, "device=%s\n", b->device == IJIM_DEV_GAMEPAD ? "gamepad" : "keyboard");
	for (int i = 0; i < IJIM_ACT_COUNT; i++)
	{
		fprintf(f, "%s.key=0x%08x,0x%08x\n", s_act_tag[i],
		        (unsigned)b->b[i].key_x11[0], (unsigned)b->b[i].key_x11[1]);
		fprintf(f, "%s.sdl=%d,%d\n", s_act_tag[i],
		        (int)b->b[i].key_sdl[0], (int)b->b[i].key_sdl[1]);
		fprintf(f, "%s.pad=%d\n", s_act_tag[i], (int)b->b[i].pad_btn);
	}
	fclose(f);
	return 0;
}

static int parse_two_ints(const char *v, int a[2])
{
	char buf[128];
	snprintf(buf, sizeof buf, "%s", v);
	char *save = NULL;
	int got = 0;
	char *tok = strtok_r(buf, ",", &save);
	while (tok && got < 2)
	{
		a[got++] = (int)strtol(tok, NULL, 0);
		tok = strtok_r(NULL, ",", &save);
	}
	while (got < 2)
		a[got++] = IJIM_BIND_NONE;
	return 0;
}

int ijim_bindings_load(const char *path, ijim_bindings *out)
{
	ijim_bindings_default(out);
	FILE *f = fopen(path, "rb");
	if (!f)
		return -1;
	char line[256];
	int parsed_any = 0;
	while (fgets(line, sizeof line, f))
	{
		if (line[0] == '#' || line[0] == '\n')
			continue;
		char *eq = strchr(line, '=');
		if (!eq)
			continue;
		*eq = '\0';
		char *val = eq + 1;
		size_t n = strlen(val);
		while (n && (val[n - 1] == '\n' || val[n - 1] == '\r'))
			val[--n] = '\0';
		if (strcmp(line, "device") == 0)
		{
			out->device = strcmp(val, "gamepad") == 0 ? IJIM_DEV_GAMEPAD
			                                         : IJIM_DEV_KEYBOARD;
			parsed_any = 1;
			continue;
		}
		for (int i = 0; i < IJIM_ACT_COUNT; i++)
		{
			char key[32];
			int a[2];
			snprintf(key, sizeof key, "%s.key", s_act_tag[i]);
			if (strcmp(line, key) == 0)
			{
				parse_two_ints(val, a);
				out->b[i].key_x11[0] = a[0];
				out->b[i].key_x11[1] = a[1];
				parsed_any = 1;
				break;
			}
			snprintf(key, sizeof key, "%s.sdl", s_act_tag[i]);
			if (strcmp(line, key) == 0)
			{
				parse_two_ints(val, a);
				out->b[i].key_sdl[0] = (int16_t)a[0];
				out->b[i].key_sdl[1] = (int16_t)a[1];
				parsed_any = 1;
				break;
			}
			snprintf(key, sizeof key, "%s.pad", s_act_tag[i]);
			if (strcmp(line, key) == 0)
			{
				out->b[i].pad_btn = (int16_t)strtol(val, NULL, 0);
				parsed_any = 1;
				break;
			}
		}
	}
	fclose(f);
	/* Strip legacy stale WASD secondary slots on D-pad rows from older
	 * bindings.cfg files (WASD drives the analog stick, not the D-pad). */
	for (int d = IJIM_ACT_DUP; d <= IJIM_ACT_DR; d++)
	{
		if (ijim_kbd_dir_skip_sdl(d, out->b[d].key_sdl[1]))
			out->b[d].key_sdl[1] = (int16_t)IJIM_BIND_NONE;
		if (ijim_kbd_dir_skip_x11(d, out->b[d].key_x11[1]))
			out->b[d].key_x11[1] = IJIM_BIND_NONE;
	}
	return parsed_any ? 0 : -2;
}

/* X11 keysym -> short display name for the common bound keys (falls back to
 * hex). Keeps the settings screen readable without a full keysym table. */
static const char *keysym_name(int32_t ks)
{
	switch (ks)
	{
	case 0x00000020: return "SPACE";
	case 0x00000061: return "a";  case 0x00000062: return "b";
	case 0x00000063: return "c";  case 0x00000064: return "d";
	case 0x00000065: return "e";  case 0x00000066: return "f";
	case 0x00000067: return "g";  case 0x00000068: return "h";
	case 0x00000069: return "i";  case 0x0000006a: return "j";
	case 0x0000006b: return "k";  case 0x0000006c: return "l";
	case 0x0000006d: return "m";  case 0x0000006e: return "n";
	case 0x0000006f: return "o";  case 0x00000070: return "p";
	case 0x00000071: return "q";  case 0x00000072: return "r";
	case 0x00000073: return "s";  case 0x00000074: return "t";
	case 0x00000075: return "u";  case 0x00000076: return "v";
	case 0x00000077: return "w";  case 0x00000078: return "x";
	case 0x00000079: return "y";  case 0x0000007a: return "z";
	case 0x0000003b: return ";";
	case 0x0000002c: return ",";
	case 0x0000002e: return ".";
	case 0x0000002f: return "/";
	case 0x0000ff0d: return "ENTER";
	case 0x0000ffe1: return "SHIFT";
	case 0x0000ffe3: return "CTRL";
	case 0x0000ff51: return "LEFT"; case 0x0000ff52: return "UP";
	case 0x0000ff53: return "RIGHT"; case 0x0000ff54: return "DOWN";
	default: return NULL;
	}
}

static const char *pad_btn_name(int btn)
{
	switch (btn)
	{
	case 0: return "PAD-A";   case 1: return "PAD-B";
	case 2: return "PAD-X";   case 3: return "PAD-Y";
	case 4: return "PAD-BACK"; case 5: return "PAD-GUIDE";
	case 6: return "PAD-START"; case 7: return "PAD-LSTICK";
	case 8: return "PAD-RSTICK"; case 9: return "PAD-L1";
	case 10: return "PAD-R1";  case 11: return "PAD-DUP";
	case 12: return "PAD-DDOWN"; case 13: return "PAD-DLEFT";
	case 14: return "PAD-DRIGHT";
	default: return ijim_pad_virtual_name(btn);
	}
}

void ijim_bind_describe(const ijim_binding *bd, char *buf, size_t len)
{
	char k[64] = "";
	if (bd->key_x11[0] != IJIM_BIND_NONE)
	{
		const char *n0 = keysym_name(bd->key_x11[0]);
		snprintf(k, sizeof k, "%s", n0 ? n0 : "?");
		if (bd->key_x11[1] != IJIM_BIND_NONE)
		{
			const char *n1 = keysym_name(bd->key_x11[1]);
			char tail[48];
			snprintf(tail, sizeof tail, " / %s", n1 ? n1 : "?");
			strncat(k, tail, sizeof k - strlen(k) - 1);
		}
	}
	else
		snprintf(k, sizeof k, "--");
	const char *pn = pad_btn_name(bd->pad_btn);
	snprintf(buf, len, "%-22s %s", k, pn ? pn : "--");
}
