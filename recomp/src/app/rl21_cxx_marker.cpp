/* ijim_v2 — [rl21] CXX-driver witness TU (compiled into ijim_v2_exec ONLY when
 * the REAL renderer backend is configured). Purpose: give the executable a
 * native C++ source so CMake selects the C++ link driver naturally — this
 * box's cmake 3.31.6 deterministically mis-generates an EMPTY ninja link rule
 * (`$PRE_LINK && $POST_BUILD`) when LINKER_LANGUAGE is switched explicitly on
 * this target. Contains nothing callable from guest paths. */

extern "C" int ijim_rdp_link_driver_witness(void);

int ijim_rdp_link_driver_witness(void) { return 1; }
