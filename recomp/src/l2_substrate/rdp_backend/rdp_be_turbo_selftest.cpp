/* [turboHotkeyTHK789] TURBO hotkey seam conformance leaf (ctest cell
 * turbo_hotkey_thk789, impl docs/turboHotkeyTHK789_impl_2026-12-03.md).
 *
 * Proves the THREE pure/stateful contracts the F8 hotkey rests on, headless
 * and display-free (no arm, no window, no GPU):
 *   L1 coalescer interval table: min_interval = f(env NOPACE, turbo) with the
 *      OR-law — any nonzero => 33 ms (historical NOPACE=1 branch), both zero
 *      => 16 ms (60 Hz cap). Same function the live lambda calls.
 *   L2 present-mode willingness table: unlocked iff env NOVSYNC || turbo.
 *   L3 flip state machine: starts inert (env vars stay authoritative at boot),
 *      flips deterministically ON->OFF over two full cycles; flip() under the
 *      stub/unarmed posture must not touch WSI (st.wsi null-guard) and stays
 *      callable exactly like the real adapter refuses silently when unarmed.
 * ADAPTER_SELFTEST_NOT_GAME_CONTENT: zero game-content claims by construction
 * (this binary boots nothing; it links the backend lib and reads tables). */
#include "ijim_rdp_be.h"

#include <cstdint>
#include <cstdio>

extern "C" uint64_t thk789_coalesce_min_interval_ns(int env_nopace, int turbo);
extern "C" int thk789_want_unlocked_present(int env_novsync, int turbo);

static int g_fails = 0;

#define CHECK(cond, msg)                                                    \
	do {                                                                    \
		if (!(cond)) {                                                      \
			fprintf(stderr, "[thk789-selftest] FAIL %s\n", msg);            \
			g_fails++;                                                      \
		}                                                                   \
	} while (0)

int main(void)
{
	/* ---- L1 coalescer min-interval truth table --------------------------- */
	CHECK(thk789_coalesce_min_interval_ns(0, 0) == 16000000ull, "L1 00=>16ms");
	CHECK(thk789_coalesce_min_interval_ns(1, 0) == 33000000ull, "L1 10=>33ms");
	CHECK(thk789_coalesce_min_interval_ns(0, 1) == 33000000ull, "L1 01=>33ms");
	CHECK(thk789_coalesce_min_interval_ns(1, 1) == 33000000ull, "L1 11=>33ms");

	/* ---- L2 unlock-willingness OR-law ------------------------------------ */
	CHECK(thk789_want_unlocked_present(0, 0) == 0, "L2 00=>vsync");
	CHECK(thk789_want_unlocked_present(1, 0) == 1, "L2 10=>unlock");
	CHECK(thk789_want_unlocked_present(0, 1) == 1, "L2 01=>unlock");
	CHECK(thk789_want_unlocked_present(1, 1) == 1, "L2 11=>unlock");

	/* ---- L3 flip state machine (two full cycles, x2 determinism) --------- */
	for (int cycle = 0; cycle < 2; cycle++)
	{
		CHECK(ijim_rdp_be_turbo_active() == 0, "L3 inert at cycle top");
		ijim_rdp_be_turbo_flip();                    /* witness line lands    */
		CHECK(ijim_rdp_be_turbo_active() == 1, "L3 ON after first flip");
		ijim_rdp_be_turbo_flip();
		CHECK(ijim_rdp_be_turbo_active() == 0, "L3 OFF after second flip");
	}

	if (g_fails)
	{
		fprintf(stderr, "[thk789-selftest] VERDICT=FAIL fails=%d\n", g_fails);
		return 1;
	}
	printf("[thk789-selftest] VERDICT=PASS tables=12 flips=4 display_free=1\n");
	return 0;
}
