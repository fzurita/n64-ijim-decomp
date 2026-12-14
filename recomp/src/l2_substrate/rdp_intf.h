/* ijim_v2 — L2 RDP interface — INTERFACE CONTRACT ONLY (Phase 2 seam).
 *
 * Contract established by lane parallelRdpFeasibilityP2
 * (~/git_repos/indiana_jones/docs/parallelRdpFeasibilityP2_impl_2026-11-20.md
 * §3 "Integration surface"), quoted here so the seam is pinned WITHOUT
 * vendoring or linking any third-party renderer in this repo:
 *
 *  INPUT: per-command arrays of u32 words —
 *    `CommandProcessor::enqueue_command(unsigned num_words, const uint32_t *words)`
 *    (rdp_device.hpp:135), dispatch `op = (words[0] >> 24) & 63`
 *    (mupen-copy rdp_device.cpp:918). NOT raw display-list byte blobs at
 *    the library boundary: the glue splits DlistWWords into u32 pairs and
 *    forwards per-command slices (parallel_imp.cpp:175/184).
 *  OUTPUT: RDRAM-resident framebuffers (RDP writes go into emulated RDRAM —
 *    exactly the tick-driven capture world needs) + VI-filtered scanout
 *    (rdp_device.hpp:152-154; scanout is the display-time VI transform —
 *    the stage that owns the real VI filtering/dither this substrate
 *    deliberately does NOT port, see vi.h doctrine comment).
 *  INTERIM RENDERER: llvmpipe/lavapipe software ICD pinned
 *    (VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json) per the lane's
 *    §6/§8 remediation — correctness substrate now, GPU backend later.
 *
 * THIS MODULE links NO third-party code. It is the v2-side staging ring for
 * the u32 command stream plus the declared output seam, with compile-time
 * contract checks. The renderer itself attaches in Phase 2.
 *   TODO(RDP-RENDERER): attach paraLLEl-RDP (MIT, pinned per
 *   docs/THIRD_PARTY.md) behind this seam, llvmpipe-pinned interim.
 *   TODO(RDP-VI-HANDSHAKE): scanout request/return plumbing (VI regs ->
 *   filtered image) lands with the renderer.
 */
#ifndef IJIM_V2_RDP_INTF_H
#define IJIM_V2_RDP_INTF_H

#include <stdint.h>

#define IJIM_RDP_CMDRING_CAP 65536u   /* u32 words of staged command stream */

/* Contract shape: enqueue takes (num_words, const uint32_t *words), matching
 * the paraLLEl enqueue_command signature class pinned above. A Phase-2
 * renderer adapter MUST be assignable to this function-pointer type —
 * checked at compile time in rdp_intf.c. */
typedef int (*ijim_rdp_cmd_enqueue_fn)(uint32_t num_words, const uint32_t *words);

void ijim_rdp_init(void);

/* Enqueue one RDP command as a u32 word slice (per the contract above).
 * Returns 0 on success, -1 bad args, -2 ring overflow (nothing partially
 * staged on overflow). */
int ijim_rdp_cmd_enqueue(uint32_t num_words, const uint32_t *words);

/* Staged-word count and indexed peek (ring order). */
uint32_t ijim_rdp_cmd_count(void);
int      ijim_rdp_cmd_peek(uint32_t i, uint32_t *word_out);

/* Decode of the last enqueued command's op field, per the contract formula
 * op = (words[0] >> 24) & 63. Valid only if at least one command enqueued;
 * returns -1 otherwise. */
int ijim_rdp_last_op(void);

/* Output seam: is a scanout image available? Always 0 until the Phase-2
 * renderer attaches (TODO(RDP-RENDERER)) — honestly N-A, never faked. */
int ijim_rdp_scanout_ready(void);

#endif /* IJIM_V2_RDP_INTF_H */
