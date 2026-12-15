/* ijim_v2 — [audioOutputSinkCureAOSC827] AI PCM host sink — implementation.
 * Law comments live in play566_audio.h. Guest-thread contract of the feed
 * callback: bounded work only (one <=256KiB staging copy + non-blocking
 * SDL_PutAudioStreamData OR an explicit drop), zero guest-memory writes,
 * zero stdout.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <stdatomic.h>

#include <SDL3/SDL.h>

#include "play566_audio.h"
#include "dev_window/ijim_devwin.h"

#define PA_TAG          "[audioAOSC827]"
#define PA_MAX_LEN      0x40000u          /* AI_LENGTH mask caps at 0x3FFF8    */
#define PA_BACKLOG_MS   500u              /* queue cap in ms of audio          */
#define PA_LEDGER_EVERY 64ull             /* stderr FEED line cadence after #8 */
#define PA_FADE_FRAMES  128u              /* ~4 ms linear ramp on resume edge  */

static int              g_on;             /* 0 = inert (never armed)           */
static int              g_dbg;            /* IJIM_AUDIO_DBG truth-table census */
static int              g_dbg_done;       /* printed once at first NON-ZERO cell */
static ijim_mem_t      *g_mem;
static int              g_interactive;    /* open a device iff owner play path */
static _Atomic int      g_gain = 100;     /* IJIM_AUDIO_GAIN percent [menuParity: live-settable] */
static _Atomic int      g_mute = 0;       /* [menuParity] menu mute (0=gain law) */

static SDL_AudioStream  *g_stream;
static uint32_t          g_rate_hz;       /* rate the STREAM input is set to   */
static uint32_t          g_dst_bps;       /* output-format bytes/sec (avail)   */
static int               g_dev_failed;    /* named refusal already printed     */

static FILE             *g_wav;
static char              g_wav_path[1024];
static unsigned long long g_wav_bytes;
static int               g_wav_hdr_written;   /* [AOSC827-fix] lazy rate latch */

static uint8_t           g_stage[PA_MAX_LEN];      /* host-LE converted staging */
static uint8_t           g_fade_stage[PA_MAX_LEN]; /* SDL-only fade-in copy     */

/* census (all STDERR-reported; never hashed-stream) */
static unsigned long long N_FEEDS, N_BYTES, N_OOR_DROP, N_Q_OK, N_Q_DROP_BYTES,
                          N_RATE_SWITCHES;

/* [audioCrackleProbe + PI-DRC/re-preroll cure] queue-depth / preroll / DRC state.
 * Feeds land in 60 Hz field bursts at buffer retirement, and AI single-slot
 * interrupt latency introduces a guest-vs-wall production deficit (measured
 * -0.46% on title, -1.30% mean / -3.35% peak in Canyonlands), while Win32
 * modal window resize drags (WM_ENTERSIZEMOVE) or level loads can pause guest
 * production for >120 ms and drain the stream to empty.
 *
 * Three-part host-only cure (zero guest-state side effects):
 *  1. Output-domain buffer depth tracking via SDL_GetAudioStreamAvailable(),
 *     accurate across mid-stream 22047/24004/32006 Hz DACRATE switches.
 *  2. Auto re-preroll ONLY on true empty underrun (< 1.0 ms): pauses the
 *     device, refills to IJIM_AUDIO_PREROLL_MS (default 120 ms, 500 ms
 *     failsafe), and applies a 4 ms linear fade-in at the resume edge.
 *  3. Proportional-Integral Dynamic Rate Control (PI-DRC) via
 *     SDL_SetAudioStreamFrequencyRatio (clamped +/-4.5% max, smooth slew
 *     limit): integral term eliminates steady-state Canyonlands deficit
 *     without ever draining into re-preroll micro-silences. */
static int               g_crackle;       /* IJIM_AUDIO_CRACKLE census on      */
static int               g_preroll_ms = 120; /* IJIM_AUDIO_PREROLL_MS          */
static int               g_resumed;       /* device stream resumed?            */
static int               g_need_fadein;   /* apply 4 ms ramp on next SDL put   */
static uint64_t          g_open_ns;       /* SDL_GetTicksNS at (re)open/pause  */
static uint64_t          g_last_feed_ns;  /* previous feed wall stamp          */
static double            g_ema_ms;        /* smoothed buffered ms for DRC      */
static double            g_drc_int;       /* PI integral term (steady drift)   */
static uint64_t          g_drc_last_ns;   /* wall stamp of last DRC update     */
static float             g_cur_ratio = 1.0f;
static unsigned          g_drc_tick;
static unsigned long long N_DEPTH_HIST[8];/* depth-before-put ms buckets:
                                           * 0, <1chunk, 1-2, 2-4, 4-8, 8-16,
                                           * 16-64, >=64 (ms of queued audio) */
static unsigned long long N_DEPTH_LT_CHUNK;   /* feeds with depth < one chunk */
static unsigned long long N_GAP_HIST[4];  /* inter-feed wall gap vs chunk ms:
                                           * <0.5x, 0.5-1.5x, 1.5-2.5x, >2.5x */
static uint64_t          N_GAP_MAX_NS;
static unsigned long long N_PREROLL_RESUMES;
static unsigned long long N_REPREROLLS;
static unsigned long long N_FEEDS_STREAM; /* feeds while stream open          */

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
static void stream_refresh_dst_bps(uint32_t fallback_rate_hz)
{
    SDL_AudioSpec dst;
    memset(&dst, 0, sizeof dst);
    if (g_stream && SDL_GetAudioStreamFormat(g_stream, NULL, &dst) &&
        dst.freq > 0 && dst.channels > 0 && SDL_AUDIO_BYTESIZE(dst.format) > 0) {
        g_dst_bps = (uint32_t)dst.freq * (uint32_t)dst.channels *
                    (uint32_t)SDL_AUDIO_BYTESIZE(dst.format);
    } else {
        g_dst_bps = (fallback_rate_hz ? fallback_rate_hz : 32006u) * 4u;
    }
}

static double stream_avail_ms(void)
{
    if (!g_stream) return 0.0;
    int av = SDL_GetAudioStreamAvailable(g_stream);
    if (av > 0 && g_dst_bps > 0u)
        return (double)av * 1000.0 / (double)g_dst_bps;
    int q = SDL_GetAudioStreamQueued(g_stream);
    if (q > 0 && g_rate_hz > 0u)
        return (double)q * 1000.0 / (double)(g_rate_hz * 4u);
    return 0.0;
}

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
    stream_refresh_dst_bps(rate_hz);
    g_open_ns = SDL_GetTicksNS();
    g_last_feed_ns = 0;
    g_cur_ratio = 1.0f;
    g_ema_ms = (double)g_preroll_ms;
    g_drc_int = 0.0;
    g_drc_last_ns = g_open_ns;
    g_drc_tick = 0u;
    g_need_fadein = 0;
    if (g_preroll_ms > 0) {
        /* stay PAUSED until the feed path sees preroll depth (below) */
        g_resumed = 0;
        g_need_fadein = 1;
    } else {
        SDL_ResumeAudioStreamDevice(g_stream);
        g_resumed = 1;
    }
    fprintf(stderr, PA_TAG " DEV OPENED (SDL3) want=%uHz fmt=S16 ch=2 dst_bps=%u preroll_ms=%d resumed=%d\n",
            rate_hz, g_dst_bps, g_preroll_ms, g_resumed);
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
     * as bytes [W&FF, W>>8&FF, W>>16&FF, W>>24]. Correct assembly: read each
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
        { const int eff_gain = atomic_load_explicit(&g_mute, memory_order_relaxed) ? 0
                                      : atomic_load_explicit(&g_gain, memory_order_relaxed);
        if (eff_gain != 100) {
            long gl = (long)sL * eff_gain / 100, gr = (long)sR * eff_gain / 100;
            sL = (short)(gl > 32767 ? 32767 : (gl < -32768 ? -32768 : gl));
            sR = (short)(gr > 32767 ? 32767 : (gr < -32768 ? -32768 : gr));
        } }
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
            SDL_AudioSpec sspec;
            memset(&sspec, 0, sizeof sspec);
            sspec.freq = (int)latch_hz; sspec.format = SDL_AUDIO_S16; sspec.channels = 2;
            if (SDL_SetAudioStreamFormat(g_stream, &sspec, NULL)) {
                if (N_RATE_SWITCHES <= 8ull)
                    fprintf(stderr, PA_TAG " RATE-SWITCH %u->%uHz format-change (queue preserved)\n",
                            g_rate_hz, latch_hz);
                g_rate_hz = latch_hz;
                stream_refresh_dst_bps(latch_hz);
                g_drc_int *= 0.5; /* gently relax learned drift on rate switch */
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
        uint32_t backlog_ms = ((uint32_t)g_preroll_ms + 400u > PA_BACKLOG_MS)
                                  ? ((uint32_t)g_preroll_ms + 400u) : PA_BACKLOG_MS;
        uint32_t cap  = (uint32_t)((uint64_t)g_rate_hz * 4ull * backlog_ms / 1000ull);
        uint64_t now_ns = SDL_GetTicksNS();
        double avail_before_ms = stream_avail_ms();
        /* [audioCrackleProbe] census: depth BEFORE this put, wall gap */
        {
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
        /* Auto re-preroll ONLY on true empty underrun (< 1.0 ms, e.g., Win32
         * modal resize drag or save-state load pause). Normal Canyonlands
         * production-rate deficits (-0.5%..-3.4%) are absorbed smoothly by the
         * PI-DRC loop below without ever pausing or causing micro-silences. */
        if (g_preroll_ms > 0 && g_resumed) {
            double re_thresh = (g_preroll_ms >= 24) ? 1.0 : ((double)g_preroll_ms * 0.05);
            if (avail_before_ms < re_thresh) {
                SDL_PauseAudioStreamDevice(g_stream);
                g_resumed = 0;
                g_open_ns = now_ns;
                g_need_fadein = 1;
                g_drc_tick = 0u;
                N_REPREROLLS++;
                if (N_REPREROLLS <= 8ull)
                    fprintf(stderr, PA_TAG " UNDERRUN RE-PREROLL #%llu feeds=%llu avail=%.1fms (rebuilding %dms cushion)\n",
                            N_REPREROLLS, N_FEEDS, avail_before_ms, g_preroll_ms);
            }
        }
        if ((uint64_t)back + (uint64_t)nb > (uint64_t)cap) {
            N_Q_DROP_BYTES += nb;                       /* drop-new policy    */
        } else {
            const void *put_buf = g_stage;
            /* Click-free 4 ms linear fade-in at the start of an empty/re-prerolled
             * stream (SDL-only copy; WAV tee above stays 100% verbatim). */
            if (g_need_fadein && !g_resumed && nw > 0u) {
                int16_t *fdst = (int16_t *)g_fade_stage;
                const int16_t *fsrc = (const int16_t *)g_stage;
                unsigned ramp = (nw < PA_FADE_FRAMES) ? nw : PA_FADE_FRAMES;
                memcpy(fdst, fsrc, nb);
                for (unsigned i = 0; i < ramp; i++) {
                    long num = (long)(i + 1u);
                    fdst[2u*i]      = (int16_t)((long)fsrc[2u*i]      * num / (long)ramp);
                    fdst[2u*i + 1u] = (int16_t)((long)fsrc[2u*i + 1u] * num / (long)ramp);
                }
                put_buf = g_fade_stage;
                g_need_fadein = 0;
            }
            if (!SDL_PutAudioStreamData(g_stream, put_buf, (int)nb)) {
                N_Q_DROP_BYTES += nb;
                if (!g_dev_failed) {
                    g_dev_failed = 1;
                    fprintf(stderr, PA_TAG " QUEUE REFUSED err=%s"
                            " (sink continues WAV-only)\n", SDL_GetError());
                }
            } else N_Q_OK += nb;
        }
        /* Preroll resume + Proportional-Integral Dynamic Rate Control (PI-DRC).
         * Integral term tracks steady-state guest-AI vs host-wall clock deficit
         * (measured -0.46% title, -1.30% mean / -3.35% peak in Canyonlands due
         * to AI single-slot interrupt latency) with zero steady-state error,
         * while the proportional term cushions transient spikes so the buffer
         * stays centered near g_preroll_ms without underrun micro-silences. */
        if (!g_resumed) {
            double avail_after_ms = stream_avail_ms();
            uint64_t held_ms = (now_ns - g_open_ns) / 1000000ull;
            if ((avail_after_ms >= (double)g_preroll_ms && avail_after_ms > 0.0) ||
                (held_ms >= 500ull && avail_after_ms > 0.0)) {
                float start_ratio = (float)(1.0 + g_drc_int);
                if (start_ratio < 0.955f) start_ratio = 0.955f;
                if (start_ratio > 1.045f) start_ratio = 1.045f;
                if (SDL_SetAudioStreamFrequencyRatio(g_stream, start_ratio))
                    g_cur_ratio = start_ratio;
                SDL_ResumeAudioStreamDevice(g_stream);
                g_resumed = 1;
                g_ema_ms = avail_after_ms;
                g_drc_last_ns = now_ns;
                g_drc_tick = 0u;
                N_PREROLL_RESUMES++;
                if (g_crackle || N_PREROLL_RESUMES <= 8ull)
                    fprintf(stderr, PA_TAG " PREROLL RESUME #%llu feeds=%llu avail=%.1fms held_ms=%llu ratio=%.4f\n",
                            N_PREROLL_RESUMES, N_FEEDS, avail_after_ms,
                            (unsigned long long)held_ms, (double)g_cur_ratio);
            }
        } else if (g_preroll_ms > 0) {
            double avail_after_ms = stream_avail_ms();
            g_ema_ms = g_ema_ms * 0.92 + avail_after_ms * 0.08;
            if (++g_drc_tick >= 8u) {
                g_drc_tick = 0u;
                double dt_s = (g_drc_last_ns && now_ns > g_drc_last_ns)
                                  ? (double)(now_ns - g_drc_last_ns) / 1e9 : 0.0;
                g_drc_last_ns = now_ns;
                double err_s = (g_ema_ms - (double)g_preroll_ms) / 1000.0;
                /* Anti-windup: only integrate over normal non-stalled spans. */
                if (dt_s > 0.0 && dt_s < 0.25) {
                    g_drc_int += 0.12 * err_s * dt_s;
                    if (g_drc_int < -0.045) g_drc_int = -0.045;
                    if (g_drc_int >  0.045) g_drc_int =  0.045;
                }
                double skew = g_drc_int + 0.35 * err_s;
                if (skew < -0.045) skew = -0.045;
                if (skew >  0.045) skew =  0.045;
                float target_ratio = (float)(1.0 + skew);
                /* Smooth slew-rate limit (<= 0.002 per ~50 ms step). */
                float want = target_ratio;
                if (want > g_cur_ratio + 0.002f)      want = g_cur_ratio + 0.002f;
                else if (want < g_cur_ratio - 0.002f) want = g_cur_ratio - 0.002f;
                float diff = want - g_cur_ratio;
                if (diff < 0.0f) diff = -diff;
                if (diff >= 0.0003f) {
                    if (SDL_SetAudioStreamFrequencyRatio(g_stream, want))
                        g_cur_ratio = want;
                }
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

/* [menuParity] live setters (UI thread -> guest-thread sink via atomics) */
void play566_audio_set_gain(int percent)
{
    if (percent < 0) percent = 0;
    if (percent > 150) percent = 150;
    atomic_store_explicit(&g_gain, percent, memory_order_relaxed);
}
int play566_audio_gain(void)
{
    return atomic_load_explicit(&g_gain, memory_order_relaxed);
}
void play566_audio_set_mute(int mute)
{
    atomic_store_explicit(&g_mute, mute ? 1 : 0, memory_order_relaxed);
}
int play566_audio_mute(void)
{
    return atomic_load_explicit(&g_mute, memory_order_relaxed);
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
            " preroll_ms=%d preroll_resumes=%llu re_prerolls=%llu drc_ratio=%.4f gap_max_ms=%llu\n",
            N_FEEDS_STREAM, N_DEPTH_LT_CHUNK, g_preroll_ms,
            N_PREROLL_RESUMES, N_REPREROLLS, (double)g_cur_ratio,
            (unsigned long long)(N_GAP_MAX_NS / 1000000ull));
    fprintf(stderr, PA_TAG " DEPTH_HIST[0,lt1chunk,1-2,2-4,4-8,8-16,16-64,>=64ms]="
            "%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu\n",
            N_DEPTH_HIST[0], N_DEPTH_HIST[1], N_DEPTH_HIST[2], N_DEPTH_HIST[3],
            N_DEPTH_HIST[4], N_DEPTH_HIST[5], N_DEPTH_HIST[6], N_DEPTH_HIST[7]);
    fprintf(stderr, PA_TAG " GAP_HIST[<0.5x,0.5-1.5x,1.5-2.5x,>2.5x chunk]=%llu,%llu,%llu,%llu\n",
            N_GAP_HIST[0], N_GAP_HIST[1], N_GAP_HIST[2], N_GAP_HIST[3]);
}
