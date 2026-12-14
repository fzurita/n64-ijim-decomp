/* ijim_v2 — [audioOutputSinkCureAOSC827] AI PCM host sink — implementation.
 * Law comments live in play566_audio.h. Guest-thread contract of the feed
 * callback: bounded work only (one <=256KiB staging copy + non-blocking
 * SDL_QueueAudio OR an explicit drop), zero guest-memory writes, zero stdout.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>

#include <SDL3/SDL.h>

#include "play566_audio.h"
#include "dev_window/ijim_devwin.h"

#define PA_TAG        "[audioAOSC827]"
#define PA_MAX_LEN    0x40000u            /* AI_LENGTH mask caps at 0x3FFF8    */
#define PA_BACKLOG_S  2u                  /* queue cap in seconds of audio     */
#define PA_LEDGER_EVERY 64ull             /* stderr FEED line cadence after #8 */

static int              g_on;             /* 0 = inert (never armed)           */
static int              g_dbg;            /* IJIM_AUDIO_DBG truth-table census */
static int              g_dbg_done;       /* printed once at first NON-ZERO cell */
static ijim_mem_t      *g_mem;
static int              g_interactive;    /* open a device iff owner play path */
static int              g_gain = 100;     /* IJIM_AUDIO_GAIN percent           */

static SDL_AudioStream  *g_stream;
static uint32_t          g_rate_hz;       /* rate the STREAM was opened at     */
static int               g_dev_failed;    /* named refusal already printed     */

static FILE             *g_wav;
static char              g_wav_path[1024];
static unsigned long long g_wav_bytes;
static int               g_wav_hdr_written;   /* [AOSC827-fix] lazy rate latch */

static uint8_t           g_stage[PA_MAX_LEN];   /* host-LE converted staging */

/* census (all STDERR-reported; never hashed-stream) */
static unsigned long long N_FEEDS, N_BYTES, N_OOR_DROP, N_Q_OK, N_Q_DROP_BYTES,
                          N_RATE_SWITCHES;

/* [audioCrackleProbe] queue-depth / preroll witness.
 * Structural defect measured here: feeds arrive only at buffer RETIREMENT
 * (devwin ai_lazy_retire promotion), i.e. each 768B chunk is delivered to
 * the device exactly when its simulated playback ends. At exact realtime
 * production the steady-state SDL queue therefore holds ~ONE chunk: any
 * guest-thread pacing jitter starves the device -> silence gap -> pop.
 * CURE: open the stream PAUSED and resume only once >= IJIM_AUDIO_PREROLL_MS
 * of audio is queued (builds a persistent cushion; production==consumption
 * preserves it). IJIM_AUDIO_PREROLL_MS=0 restores legacy immediate resume.
 * Default 120 ms (~14 chunks). Failsafe: resume after 1000 ms wall with any
 * queued audio so sparse streams are never held indefinitely. The census
 * (IJIM_AUDIO_CRACKLE=1) histograms depth-before-put + inter-feed wall gaps;
 * counters compile always, sampling costs one SDL_GetTicksNS per feed. */
static int               g_crackle;       /* IJIM_AUDIO_CRACKLE census on    */
static int               g_preroll_ms = 120; /* IJIM_AUDIO_PREROLL_MS        */
static int               g_resumed;       /* device stream resumed?          */
static uint64_t          g_open_ns;       /* SDL_GetTicksNS at (re)open      */
static uint64_t          g_last_feed_ns;  /* previous feed wall stamp        */
static unsigned long long N_DEPTH_HIST[8];/* depth-before-put ms buckets:
                                           * 0, <1chunk, 1-2, 2-4, 4-8, 8-16,
                                           * 16-64, >=64 (ms of queued audio) */
static unsigned long long N_DEPTH_LT_CHUNK;   /* feeds with depth < one chunk */
static unsigned long long N_GAP_HIST[4];  /* inter-feed wall gap vs chunk ms:
                                           * <0.5x, 0.5-1.5x, 1.5-2.5x, >2.5x */
static uint64_t          N_GAP_MAX_NS;
static unsigned long long N_PREROLL_RESUMES;
static unsigned long long N_FEEDS_STREAM; /* feeds while stream open         */

/* ---------------- WAV tee ----------------------------------------------- */
static void wr32(FILE *f, uint32_t v){ fputc((int)(v&0xFF),f);
    fputc((int)((v>>8)&0xFF),f); fputc((int)((v>>16)&0xFF),f);
    fputc((int)((v>>24)&0xFF),f); }
static void wr16(FILE *f, uint16_t v){ fputc((int)(v&0xFF),f);
    fputc((int)((v>>8)&0xFF),f); }

/* Header is written LAZILY at the first payload arrival: the DACRATE latch
 * only settles once MusyX runs osAiSetFrequency (measured probe1: latch was
 * still 0 at arm time, answered 0x89F -> 22,047 Hz at first retire).        */
static void wav_ensure_hdr(void)
{
    if (!g_wav || g_wav_hdr_written) return;
    uint32_t rate = ijim_devwin_ai_sample_rate_hz();
    fprintf(stderr, PA_TAG " WAV HDR lazy rate=%uHz (DACRATE latch @feed#%llu)\n",
            rate, N_FEEDS);
    fwrite("RIFF", 1, 4, g_wav); wr32(g_wav, 0u);        /* patch at close    */
    fwrite("WAVEfmt ", 1, 8, g_wav); wr32(g_wav, 16u);
    wr16(g_wav, 1u);                     /* PCM                               */
    wr16(g_wav, 2u);                     /* channels: stereo (ares ai.cpp DAC)*/
    wr32(g_wav, rate);                   /* sample rate (DACRATE latch law)   */
    wr32(g_wav, rate * 4u);              /* byte rate: s16 x2ch               */
    wr16(g_wav, 4u);                     /* block align                       */
    wr16(g_wav, 16u);                    /* bits/sample (ares /32768.0 s16)   */
    fwrite("data", 1, 4, g_wav); wr32(g_wav, 0u);        /* patch at close    */
    g_wav_hdr_written = 1;
}

static void wav_open(const char *path)
{
    g_wav = fopen(path, "wb");
    if (!g_wav) { fprintf(stderr, PA_TAG " WAV-OPEN REFUSED path=%s err=%s\n",
                                path, strerror(errno)); return; }
    snprintf(g_wav_path, sizeof g_wav_path, "%s", path);
}

static void wav_close(void)
{
    if (!g_wav) return;
    if (g_wav_hdr_written) {
        unsigned long long total = 44ull + g_wav_bytes;
        fseek(g_wav, 4, SEEK_SET);          wr32(g_wav, (uint32_t)(total - 8));
        fseek(g_wav, 40, SEEK_SET);         wr32(g_wav, (uint32_t)g_wav_bytes);
    }
    fclose(g_wav); g_wav = NULL;
    fprintf(stderr, PA_TAG " WAV FINALIZED path=%s pcm_bytes=%llu\n",
            g_wav_path, g_wav_bytes);
}

/* ---------------- device -------------------------------------------------- */
static void dev_try_open(uint32_t rate_hz)
{
    /* INTERACTIVE-class ONLY (pinned/era postures never reach here): bring up
     * JUST the audio subsystem — SDL_INIT_VIDEO stays untouched so zero window
     * or display dependency sneaks into the sink path.                       */
    static int s_audio_inited = 0;
    if (!s_audio_inited) {
        if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            g_dev_failed = 1;
            fprintf(stderr, PA_TAG " AUDIO-SUBSYS REFUSED err=%s"
                    " (sink continues WAV-only)\n", SDL_GetError());
            return;
        }
        s_audio_inited = 1;
    }
    SDL_AudioSpec spec;
    memset(&spec, 0, sizeof spec);
    spec.freq = (int)rate_hz;      /* ijim_devwin_ai_sample_rate_hz latch law */
    spec.format = SDL_AUDIO_S16;   /* staging already carries host-order s16  */
    spec.channels = 2;             /* ares n64/ai/ai.cpp left/right lanes     */
    g_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
                                         &spec, NULL, NULL);
    if (!g_stream) {
        g_dev_failed = 1;          /* named refusal; engine continues regardless*/
        fprintf(stderr, PA_TAG " DEVICE-OPEN REFUSED rate=%u err=%s"
                " (sink continues WAV-only)\n", rate_hz, SDL_GetError());
        return;
    }
    g_rate_hz = rate_hz;
    g_open_ns = SDL_GetTicksNS();
    g_last_feed_ns = 0;
    if (g_preroll_ms > 0) {
        /* stay PAUSED until the feed path sees preroll depth (below) */
        g_resumed = 0;
    } else {
        SDL_ResumeAudioStreamDevice(g_stream);
        g_resumed = 1;
    }
    fprintf(stderr, PA_TAG " DEV OPENED (SDL3) want=%uHz fmt=S16 ch=2 preroll_ms=%d resumed=%d\n",
            rate_hz, g_preroll_ms, g_resumed);
}

/* ---------------- the observer tap (guest-thread context) ----------------- */
static void pa_ai_sink_cb(uint32_t dram_paddr, uint32_t len)
{
    if (__builtin_expect((uint64_t)dram_paddr + (uint64_t)len >
                         (uint64_t)g_mem->size, 0)) {
        N_OOR_DROP++;                   /* latch pointed outside RDRAM: drop   */
        if (N_OOR_DROP <= 4ull)
            fprintf(stderr, PA_TAG " OOB-DROP #%llu addr=0x%X len=%u size=0x%X\n",
                    N_OOR_DROP, dram_paddr, len, g_mem->size);
        return;
    }
    const uint8_t *src = g_mem->phys + dram_paddr;  /* raw cell byte image   */
    N_FEEDS++; N_BYTES += len;

    /* SAMPLE ASSEMBLY LAW — [AOSC827 endian correction, owner-ear-certified]:
     * our NATIVE substrate's runtime producers place guest words into the
     * phys[] image HOST-ENDIAN (LE on x86): a MusyX AI word W=(L<<16)|R lands
     * as bytes [W&FF, W>>8&FF, W>>16&FF, W>>24]. The original lane decoded
     * these cells with the Ares/hardware LINEAR-BE law ((b0<<8)|b1), which
     * byte-inverts every halfword -> white-noise mixer stream (owner-heard,
     * orch forensics md5 fcd23113… evidence). Correct assembly: read each
     * 4-byte cell as a host-native u32, then emit SEMANTIC halves L=(W>>16),
     * R=(W&0xFFFF) — hardware channel order per ares ai.cpp sample(). Guest
     * buffer itself is NEVER written (observe-only law); transform lands in
     * STAGING ONLY.                                                    */
    unsigned nw = len / 4u;              /* semantic AI words                 */
    int16_t *dst = (int16_t *)g_stage;
    for (unsigned i = 0; i < nw; i++) {
        uint32_t w;
        memcpy(&w, src + 4u*i, 4u);      /* host-native placement             */
        short sL = (short)(uint16_t)(w >> 16);
        short sR = (short)(uint16_t)(w & 0xFFFFu);
        if (g_gain != 100) {
            long gl = (long)sL * g_gain / 100, gr = (long)sR * g_gain / 100;
            sL = (short)(gl > 32767 ? 32767 : (gl < -32768 ? -32768 : gl));
            sR = (short)(gr > 32767 ? 32767 : (gr < -32768 ? -32768 : gr));
        }
        dst[2u*i] = sL; dst[2u*i + 1u] = sR;
    }
    unsigned nb = nw * 4u;               /* == len (bytes preserved)          */

    if (__builtin_expect(g_dbg && !g_dbg_done, 0)) {
        /* TRUTH TABLE (_DBG): raw bytes vs engine accessor vs native copy.
         * Prints ONCE at the first NON-ZERO cell (zero cells match both laws
         * degenerately and prove nothing).                                   */
        for (unsigned k = 0; k + 4u <= len; k += 4u) {
            uint32_t acc = 0u;
            (void) ijim_mem_read32(g_mem, (dram_paddr + k) & 0x1FFFFFFFu, &acc);
            uint32_t nat; memcpy(&nat, src + k, 4u);
            if (nat == 0u && acc == 0u) continue;
            const uint8_t *c = src + k;
            fprintf(stderr, PA_TAG " DBG first-nonzero-cell pa=0x%x bytes=%02x %02x %02x %02x"
                    " accessor=0x%08x memcpy_u32=0x%08x -> image=%s\n",
                    dram_paddr + k, c[0], c[1], c[2], c[3], acc, nat,
                    (acc == nat && (acc & 0xFFu) == c[0])
                     ? "HOST-NATIVE-SLOT(accessor reads native u32; byte image is LE)" :
                    ((acc == __builtin_bswap32(nat))
                     ? "BE-IMAGE(accessor reads MSB-first)" : "UNKNOWN"));
            g_dbg_done = 1; break;
        }
    }

    if (g_wav) { wav_ensure_hdr(); fwrite(g_stage, 1, nb, g_wav);
                 g_wav_bytes += nb; }

    /* FIRE-AND-FORGET mixer feed. Device opens LAZILY at the first arrival of
     * the owner play path, on the DACRATE-latch rate law. Backlog beyond
     * PA_BACKLOG_S seconds DROPS NEW data (counted loudly): host audio can
     * NEVER apply back-pressure to the guest thread, and guest-visible AI
     * timing was already decided by the untouched drain machine.            */
    if (g_interactive && !g_stream && !g_dev_failed) dev_try_open(
                                        ijim_devwin_ai_sample_rate_hz());
    else if (g_stream) {
        uint32_t latch_hz = ijim_devwin_ai_sample_rate_hz();
        if (__builtin_expect(latch_hz != g_rate_hz, 0)) {  /* MusyX reconfig */
            N_RATE_SWITCHES++;
            /* [audioCrackleProbe] SDL_SetAudioStreamFormat (SDL >=3.2,
             * SDL_audio.h:1100-1129): queued data keeps the format current
             * when it was added and continues to play; only the INPUT side
             * changes. The legacy destroy/reopen DISCARDED the whole queue
             * (tens of ms of audio) at every MusyX rate change (measured:
             * 22047<->32006<->24004 switches inside one boot-to-canyon leg)
             * -> an audible gap/pop per switch, and threw away any preroll
             * cushion. Fall back to reopen only if the format call refuses. */
            SDL_AudioSpec src;
            memset(&src, 0, sizeof src);
            src.freq = (int)latch_hz; src.format = SDL_AUDIO_S16; src.channels = 2;
            if (SDL_SetAudioStreamFormat(g_stream, &src, NULL)) {
                if (N_RATE_SWITCHES <= 8ull)
                    fprintf(stderr, PA_TAG " RATE-SWITCH %u->%uHz format-change (queue preserved)\n",
                            g_rate_hz, latch_hz);
                g_rate_hz = latch_hz;
            } else {
                if (N_RATE_SWITCHES <= 4ull)
                    fprintf(stderr, PA_TAG " RATE-SWITCH %u->%uHz reopen (format-change refused: %s)\n",
                            g_rate_hz, latch_hz, SDL_GetError());
                SDL_DestroyAudioStream(g_stream); g_stream = NULL; g_dev_failed = 0;
                dev_try_open(latch_hz);
            }
        }
    }
    if (g_stream) {
        int back_i = SDL_GetAudioStreamQueued(g_stream);
        uint32_t back = (back_i > 0) ? (uint32_t)back_i : 0u;
        uint32_t cap  = (uint32_t)(g_rate_hz * 4u * PA_BACKLOG_S);
        /* [audioCrackleProbe] census: depth BEFORE this put, wall gap */
        {
            uint64_t now_ns = SDL_GetTicksNS();
            uint32_t bytes_per_ms = g_rate_hz * 4u / 1000u;
            uint32_t depth_ms = bytes_per_ms ? back / bytes_per_ms : 999u;
            unsigned bkt = (back == 0u) ? 0u
                : (back < nb) ? 1u
                : (depth_ms < 2u) ? 2u : (depth_ms < 4u) ? 3u
                : (depth_ms < 8u) ? 4u : (depth_ms < 16u) ? 5u
                : (depth_ms < 64u) ? 6u : 7u;
            N_DEPTH_HIST[bkt]++;
            if (back < nb) N_DEPTH_LT_CHUNK++;
            N_FEEDS_STREAM++;
            if (g_last_feed_ns) {
                uint64_t gap = now_ns - g_last_feed_ns;
                uint64_t chunk_ns = (uint64_t)nb * 1000000000ull /
                                    ((uint64_t)g_rate_hz * 4ull);
                unsigned gb = (gap * 2ull < chunk_ns) ? 0u
                    : (gap * 2ull < chunk_ns * 3ull) ? 1u
                    : (gap * 2ull < chunk_ns * 5ull) ? 2u : 3u;
                N_GAP_HIST[gb]++;
                if (gap > N_GAP_MAX_NS) N_GAP_MAX_NS = gap;
            }
            g_last_feed_ns = now_ns;
        }
        if ((uint64_t)back + (uint64_t)nb > (uint64_t)cap) {
            N_Q_DROP_BYTES += nb;                       /* drop-new policy    */
        } else {
            if (!SDL_PutAudioStreamData(g_stream, g_stage, (int)nb)) {
                N_Q_DROP_BYTES += nb;
                if (!g_dev_failed) {
                    g_dev_failed = 1;
                    fprintf(stderr, PA_TAG " QUEUE REFUSED err=%s"
                            " (sink continues WAV-only)\n", SDL_GetError());
                }
            } else N_Q_OK += nb;
        }
        /* [audioCrackleProbe] preroll resume: build cushion once, then leave
         * the device running free (steady depth ~= cushion, preserved because
         * production rate == consumption rate on average). */
        if (!g_resumed) {
            int q_i = SDL_GetAudioStreamQueued(g_stream);
            uint32_t q = (q_i > 0) ? (uint32_t)q_i : 0u;
            uint32_t need = (uint32_t)g_rate_hz * 4u *
                            (uint32_t)g_preroll_ms / 1000u;
            uint64_t held_ms = (SDL_GetTicksNS() - g_open_ns) / 1000000ull;
            if ((q >= need && q > 0u) || (held_ms >= 1000ull && q > 0u)) {
                SDL_ResumeAudioStreamDevice(g_stream);
                g_resumed = 1;
                N_PREROLL_RESUMES++;
                if (g_crackle || g_preroll_ms > 0)
                    fprintf(stderr, PA_TAG " PREROLL RESUME feeds=%llu queued=%uB held_ms=%llu\n",
                            N_FEEDS, q, (unsigned long long)held_ms);
            }
        }
    }
    if (N_FEEDS <= 8ull || (N_FEEDS % PA_LEDGER_EVERY) == 0ull)
        fprintf(stderr, PA_TAG " FEED #%llu addr=0x%X len=%u q_ok=%llu\n",
                N_FEEDS, dram_paddr, len, N_Q_OK);
}

/* ---------------- arm / shutdown ------------------------------------------ */
static long env_gain(void)
{
    const char *e = getenv("IJIM_AUDIO_GAIN");
    if (!e || !*e) return 100;
    long g = strtol(e, NULL, 10);
    if (g < 0) g = 0;
    if (g > 150) g = 150;
    return g;
}

int play566_audio_arm(ijim_mem_t *mem, int interactive_armed)
{
    const char *off = getenv("IJIM_AUDIO");
    if (off && off[0] == '0') return 0;                 /* owner kill switch   */
    const char *wavp = getenv("IJIM_AUDIO_WAV");
    if (!interactive_armed && !(wavp && wavp[0])) return 0;   /* INERT         */
    g_mem = mem;
    g_interactive = interactive_armed;
    g_gain = (int)env_gain();
    g_dbg = getenv("IJIM_AUDIO_DBG") ? 1 : 0;
    g_crackle = getenv("IJIM_AUDIO_CRACKLE") ? 1 : 0;
    { const char *e = getenv("IJIM_AUDIO_PREROLL_MS");
      if (e && *e) { long v = strtol(e, NULL, 10);
                     g_preroll_ms = (v < 0) ? 0 : (v > 2000) ? 2000 : (int)v; } }
    if (wavp && wavp[0]) wav_open(wavp);   /* header is LAZY (see above)      */
    ijim_devwin_set_ai_sink_cb(pa_ai_sink_cb);          /* LAST step: tap live */
    g_on = 1;
    fprintf(stderr, PA_TAG " ARMED interactive=%d gain=%d%% wav=%s preroll_ms=%d crackle=%d\n",
            g_interactive, g_gain, (wavp && wavp[0]) ? wavp : "(none)",
            g_preroll_ms, g_crackle);
    return 1;
}

void play566_audio_shutdown(void)
{
    if (!g_on) return;
    g_on = 0;
    ijim_devwin_set_ai_sink_cb(NULL);                   /* FIRST step: unarm   */
    if (g_stream) {
        if (SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO)
            SDL_DestroyAudioStream(g_stream);
        g_stream = NULL;
    }
    if (SDL_WasInit(SDL_INIT_AUDIO) & SDL_INIT_AUDIO)
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    if (SDL_WasInit(0) == 0)
        SDL_Quit();
    wav_close();
    fprintf(stderr, PA_TAG " SUMMARY feeds=%llu bytes=%llu q_ok=%llu"
            " q_drop_bytes=%llu oor_drop=%llu rate_switches=%llu dev_failed=%d\n",
            N_FEEDS, N_BYTES, N_Q_OK, N_Q_DROP_BYTES, N_OOR_DROP,
            N_RATE_SWITCHES, g_dev_failed);
    fprintf(stderr, PA_TAG " CRACKLE feeds_stream=%llu depth_lt_chunk=%llu"
            " preroll_ms=%d preroll_resumes=%llu gap_max_ms=%llu\n",
            N_FEEDS_STREAM, N_DEPTH_LT_CHUNK, g_preroll_ms,
            N_PREROLL_RESUMES, (unsigned long long)(N_GAP_MAX_NS / 1000000ull));
    fprintf(stderr, PA_TAG " DEPTH_HIST[0,lt1chunk,1-2,2-4,4-8,8-16,16-64,>=64ms]="
            "%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu\n",
            N_DEPTH_HIST[0], N_DEPTH_HIST[1], N_DEPTH_HIST[2], N_DEPTH_HIST[3],
            N_DEPTH_HIST[4], N_DEPTH_HIST[5], N_DEPTH_HIST[6], N_DEPTH_HIST[7]);
    fprintf(stderr, PA_TAG " GAP_HIST[<0.5x,0.5-1.5x,1.5-2.5x,>2.5x chunk]=%llu,%llu,%llu,%llu\n",
            N_GAP_HIST[0], N_GAP_HIST[1], N_GAP_HIST[2], N_GAP_HIST[3]);
}
