/* ijim_v2 — fullRomExecS1: generator-contract forwarding shim.
 * The pinned emitter emits `#include "recomp.h"`; ijim_v2's frozen contract
 * header (docs/hookSpecP1bPrepS1 lineage) IS our recomp.h. This file contains
 * NO semantics of its own -- pure forwarding, so the generated corpus compiles
 * against src/exec_core/ijim_recomp_contract.h byte-unchanged.
 * ijim_exec_core.h rides along because the committed corpus carries the 12
 * disclosed shell-entry refusals (scripts/exec_lane/shell_refusals.py). */
#ifndef IJIM_V2_GEN_RECOMP_FORWARD_H
#define IJIM_V2_GEN_RECOMP_FORWARD_H
#include "exec_core/ijim_recomp_contract.h"
#include "exec_core/ijim_exec_core.h"
#endif
