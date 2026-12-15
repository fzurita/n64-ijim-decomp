/* ijim_v2 — [audioOutputSinkCureAOSC827] owner-facing AI PCM host sink.
 *
 * WHAT THIS IS: the missing LAST STAGE of the audio chain. The L2 AI drain
 * model (dev_window ai section) already tracks, on the SIMULATED clock only,
 * exactly when each guest-armed DMA buffer finishes playing (ares n64/ai
 * sample() semantics + [AV545] silicon end-of-transfer raise law). This module
 * registers as that model's OBSERVER, copies the played payload out of RDRAM
 * at retirement (observe-only), and feeds it fire-and-forget into an SDL2
 * output device (SDL_QueueAudio mixer — the guest NEVER waits on the sink;
 * backlog beyond cap drops loudly, timing of the guest-visible AI events is
 * owned ENTIRELY by the untouched drain machine). Optionally tees the identical
 * byte stream to a WAV file for durable, md5-able evidence.
 *
 * FORMAT LAW (read-only reference ~/git_repos/ares n64/ai): AI consumes 32-bit
 * semantic words W with lanes L=(W>>16), R=(W&0xFFFF) per 4-byte step
 * => 16-bit SIGN-EXTENDED STEREO INTERLEAVED PCM; sample rate follows the
 * DACRATE latch via ijim_devwin_ai_sample_rate_hz() (ares io.cpp:64-73).
 * SUBSTRATE BYTE-LAW [AOSC827 correction]: runtime producers place those words
 * into phys[] HOST-ENDIAN (LE on x86), NOT linear-BE; assembly reads native u32
 * cells and emits L-first halves. Endianness claims require SAMPLE-DOMAIN
 * verification (tonality/autocorrelation vs reference playback) — byte
 * histograms are swap-invariant and blind to sample-assembly corruption.
 *
 * SIMULATED-CLOCK INVARIANT: this sink consumes COPIES at whatever pace the
 * host device drains them. No host latency, underrun or drop ever writes a
 * guest cell, changes a completion tick, or gates a raise. Guest-side AI event
 * cadence is provably unchanged (the observer hook in devwin runs strictly
 * AFTER every register/timing mutation of its retire step).
 *
 * DEFAULT-OFF TRIPLE GATE (pin-invariance):
 *   build gate    — compiles ONLY under -DIJIM_PLAY566_SDL=ON (same CMake
 *                   branches as play566_interact.c); pinned builds gain zero
 *                   objects, zero links, zero call sites.
 *   runtime gate  — arms iff the PLAY566 interactive front-end is armed
 *                   (operator env IJIM_PLAY566_INTERACTIVE=1) OR a diagnostic
 *                   capture was requested via IJIM_AUDIO_WAV=<path>.
 *   opt-out       — IJIM_AUDIO=0 disables BOTH (owner kill switch).
 * Volume: IJIM_AUDIO_GAIN=<percent> (default 100 = raw N64 full-scale;
 * integer s16 gain applied identically to device AND WAV tee).
 * [audioCrackleProbe] Device pacing law: feeds land at buffer RETIREMENT, so
 * at exact realtime the queue would hold ~one chunk and any guest-thread
 * jitter starves the device (measured 14% of feeds arriving with <1 chunk
 * queued, clustered 2-per-VI-field). The stream therefore opens PAUSED and
 * resumes once IJIM_AUDIO_PREROLL_MS (default 120) of audio is queued. If a
 * host stall (e.g. Win32 modal window resize drag, modal dialog, or level load
 * silence) later drains the stream below 4 ms, it automatically pauses,
 * rebuilds the preroll cushion, and resumes with a 4 ms click-free fade-in;
 * gentle proportional dynamic rate control (SDL_SetAudioStreamFrequencyRatio)
 * holds steady-state buffer depth at target across long sessions and rate
 * switches without drift-induced underruns.
 * MusyX DACRATE changes (22047/24004/32006 measured in one leg) ride
 * SDL_SetAudioStreamFormat (queue preserved) instead of destroy/reopen.
 * IJIM_AUDIO_PREROLL_MS=0 restores immediate resume. IJIM_AUDIO_CRACKLE=1
 * enables the depth/gap census printed at shutdown (always counted).
 * Every emission is STDERR; zero bytes on the hashed stdout stream.
 */
#ifndef PLAY566_AUDIO_H
#define PLAY566_AUDIO_H

#include "l2_substrate/mem.h"

/* Register the sink observer. Returns 0 INERT (no registration, no side
 * effect), 1 ARMED. Safe to call once from the composition root after
 * play566_arm_if_requested(); mem supplies the RDRAM view used for copies. */
int play566_audio_arm(ijim_mem_t *mem, int interactive_armed);

/* Finalize WAV sizes/close device + print [audioAOSC827] SUMMARY (STDERR).
 * Idempotent; safe when never armed (no-op). */
void play566_audio_shutdown(void);

/* [menuParity] Live volume/mute control from the Game menu (pc_port
 * Settings parity). Gain is integer percent 0..150 clamped; applied to
 * device + WAV tee staging identically (same law as IJIM_AUDIO_GAIN).
 * Safe before arm (values take effect at arm) and from the UI thread
 * while the sink runs on the guest thread (atomics). */
void play566_audio_set_gain(int percent);
int  play566_audio_gain(void);
void play566_audio_set_mute(int mute);
int  play566_audio_mute(void);

#endif /* PLAY566_AUDIO_H */
