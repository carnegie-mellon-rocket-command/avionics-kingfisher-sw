/* ats.h -- public interface of the USLI ATS (Apogee Targeting System) control library.
 *
 * WHERE THINGS LIVE
 *   Core/                       base firmware: CubeMX-generated clocks, pins, SPI1/I2C1/TIM2 setup, and the drivers
 *     main.c / main.h             calls control_library_init() / control_library_step()
 *     kingfisher_config.h         board-level switches, board I/O, which control library is built
 *     imu.c                       LSM6DSOX accelerometer/gyro (uses ST's lsm6dsox_reg.c driver)
 *     ms5611.c                    MS5611 barometer over SPI -> pressure, altitude
 *     servo.c                     PWM driver for the flap servo
 *     flashlog.c                  writes flight data to the on-board flash, and dumps it as CSV afterwards
 *   ControlLibraries/           the control libraries; one is selected at build time
 *     control_library.h/.c        the two calls main.c makes, routed to the selected library
 *     usli_ats/                   THIS LIBRARY
 *       ats.c                       THE PROGRAM: startup checks, the 30 ms flight loop, launch/landing detection, ATS control
 *       ats_config.h                all tunable constants + ATS build switches (TEST_SERVO, SKIP_ATS, LOG_BEFORE_LAUNCH)
 *       kalman.c                    Kalman filter -> filtered altitude / velocity / acceleration
 *     barracuda_ass/              Barracuda ASS library (canards), in progress
 *
 * STATUS LED (D1): slow heartbeat = checking/not armed; solid = verified and ready.
 *   Fast continuous blink = fault/not armed. Slow steady blink = landed/data saved.
 */
#ifndef ATS_H
#define ATS_H

/* Initialise sensors, flash, filter and servo; self-test the flaps. Call once before the main loop. */
void ats_init(void);

/* One 30 ms tick: read sensors, filter, detect launch, drive the flaps, log. Call forever from main's while(1). */
void ats_run_once(void);

#endif
