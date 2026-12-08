/* kingfisher_config.h -- configuration of the Kingfisher base firmware.
 *
 * Everything here belongs to the board and the shared firmware, not to any one control library:
 * build switches, board I/O, servo pulse limits, and which control library is built.
 * Each control library keeps its own tuning in its own config (e.g. ControlLibraries/usli_ats/ats_config.h).
 *
 * GRAVITY lives in imu.h; METERS_TO_FEET and SEA_LEVEL_PRESSURE_HPA live in ms5611.h.
 */
#ifndef KINGFISHER_CONFIG_H
#define KINGFISHER_CONFIG_H

#include "main.h"
#include "imu.h"
#include "ms5611.h"

/* ***************** CONTROL LIBRARY (build-time selection) ***************** */
/* Exactly one control library is linked into the firmware. See ControlLibraries/README.md. */
#define CONTROL_LIBRARY_USLI_ATS        1
#define CONTROL_LIBRARY_BARRACUDA_ASS   2

#define CONTROL_LIBRARY                 CONTROL_LIBRARY_USLI_ATS

/* ***************** META (build switches) ***************** */
#ifdef DEBUG
#undef DEBUG
#endif
/* 1 = enable SWO diagnostics such as periodic IMU measurements. */
#define DEBUG               0
/* 1 = print saved CSV files over SWO at startup, then stop before arming. */
#define DUMP_MODE           0
/* 1 = play piezo startup, status, event and fault sounds; 0 = silent. */
#define ENABLE_PIEZO        1
/* 1 = format littlefs at boot. Destroys files. Use once, then restore 0 and reflash. */
#define ERASE_ON_BOOT       0

/* ***************** SERVO ***************** */
/* Same mapping as the Arduino Servo library: 0..180 "degrees" -> 544..2400 us pulse. */
#define SERVO_MIN_PULSE_US  544
#define SERVO_MAX_PULSE_US  2400

/* ***************** BOARD I/O ***************** */
/* Status LED = D1 on the SPARE net (PA1). (LED2 on MCU_STATUS isn't wired to the MCU on this PCB revision.) */
#define STATUS_LED_PORT   SPARE_GPIO_Port
#define STATUS_LED_PIN    SPARE_Pin

#endif
