/* ijim_v2 — L2 OS_EVENT_* table.
 *
 * The libultra event-message identifiers the substrate posts to guest queues.
 * Values per docs/recovery_dossier_2026-11-20.md §4 (the guest libultra the
 * retail ELF was linked against). These are substrate constants (legitimate
 * hardware/OS semantics), NOT game data.
 */
#ifndef IJIM_V2_EVENTS_H
#define IJIM_V2_EVENTS_H

typedef enum {
    IJIM_OS_EVENT_VI = 3,  /* VI retrace            */
    IJIM_OS_EVENT_SP = 4,  /* RSP (signal processor)*/
    IJIM_OS_EVENT_SI = 5,  /* serial interface       */
    IJIM_OS_EVENT_AI = 7,  /* audio interface        */
    IJIM_OS_EVENT_PI = 8,  /* parallel interface/DMA */
    IJIM_OS_EVENT_DP = 9   /* display processor      */
} ijim_os_event_t;

#endif /* IJIM_V2_EVENTS_H */
