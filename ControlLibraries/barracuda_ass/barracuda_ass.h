/* barracuda_ass.h -- Barracuda Active Stability System (ASS) control library, using canards.
 *
 * Formerly the "motmot" branch. STATUS: work in progress. Only canard allocation exists so far;
 * state estimation, PID control, and data logging and actuation are still to be written.
 *
 * Select this library with CONTROL_LIBRARY_BARRACUDA_ASS in Core/Inc/kingfisher_config.h.
 */
#ifndef BARRACUDA_ASS_H
#define BARRACUDA_ASS_H

/* Initialise the library. Call once before the main loop. Does nothing yet. */
void barracuda_ass_init(void);

/* One control step. Call forever from main's while(1). Does nothing yet. */
void barracuda_ass_run_once(void);

/* Canard allocation: turn roll, pitch and yaw torques into one angle per canard (Top, Right, Bottom, Left).
 * Each angle is clamped to +/- max_angle. */
void torque_to_motor_position(float t_roll, float t_pitch, float t_yaw, float motor_positions[4]);

#endif
