/* control_library.h -- what the Kingfisher base firmware needs from a control library.
 *
 * main.c calls only these two functions. Which library they run is chosen at build time by
 * CONTROL_LIBRARY in Core/Inc/kingfisher_config.h.
 *
 * Every control library provides:
 *   init()      Called once, before the main loop. Self-test, configure, arm.
 *   run_once()  Called repeatedly from the main loop. Read sensors, decide, command, log.
 *
 * See ControlLibraries/README.md for the library list and how to add one.
 */
#ifndef CONTROL_LIBRARY_H
#define CONTROL_LIBRARY_H

/* Initialise the selected control library. Call once before the main loop. */
void control_library_init(void);

/* Run one step of the selected control library. Call forever from main's while(1). */
void control_library_step(void);

#endif
