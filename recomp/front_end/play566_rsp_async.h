#ifndef IJIM_PLAY566_RSP_ASYNC_H
#define IJIM_PLAY566_RSP_ASYNC_H

/* Interactive-only parallel pure-LLE RSP worker thread (Core #2).
 * Installs async execution hooks into ijim_rspexec when interactive play is
 * armed; 100% inert on headless, era, and ctest builds. */
void play566_rsp_async_arm(void);
void play566_rsp_async_shutdown(void);

#endif
