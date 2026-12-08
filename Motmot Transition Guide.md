# Motmot Transition Guide

> **Status: temporary.** This guide covers the move to the new repo layout. It will be updated when the interface
> between the base firmware and the control libraries is refined. Until then, the original `motmot` branch stays on
> GitHub next to these changes, so nothing you have in progress is lost.

Motmot is now **Barracuda ASS**, the Active Stability System that uses canards. It is one of several *control
libraries* that run on Kingfisher. This guide is for whoever picks up the Motmot / Barracuda code.

## What changed

Kingfisher's firmware is now split in two:

- **Base firmware** in `Core/`: the board. Clocks, pins, and the drivers for the IMU, barometer, servo, flash
  logging, piezo and ST-LINK export.
- **Control libraries** in `ControlLibraries/`: the application that decides what the rocket does. One library is built
  into the firmware at a time.

```
Core/                         base firmware (CubeMX code + drivers)
  Inc/kingfisher_config.h       board switches, board I/O, which library is built
ControlLibraries/
  control_library.h/.c          the two calls main.c makes, routed to the selected library
  usli_ats/                     the USLI Apogee Targeting System (airbrakes), flown at the subscale launch
  barracuda_ass/                YOUR LIBRARY (formerly Motmot)
  README.md                     library table, how to select and add one
```

## Where your code went

| Before (`motmot` branch) | Now |
|---|---|
| `Core/Src/motmot.c` | `ControlLibraries/barracuda_ass/barracuda_ass.c` |
| (none) | `ControlLibraries/barracuda_ass/barracuda_ass.h`, new |

Your `torque_to_motor_position` function is unchanged, apart from one fix: the `for` loop that clamps the angles was
missing its closing brace and wouldn't compile. It also has an `init` and a `run_once` function now, both empty.

## Getting set up

1. **Start from the new `main`**, not from your old branch:
   ```
   git fetch origin
   git switch -c barracuda-ass origin/main
   ```
2. **Bring over anything you changed since the original `motmot` branch.** Copy your edits into
   `ControlLibraries/barracuda_ass/barracuda_ass.c` by hand. Don't merge the old branch, because it still has the file
   at the old path and git will conflict.
3. **Open the project in CubeIDE.** If it was already open, refresh it (select the project, press F5) and run
   *Project > Clean*. The `ControlLibraries` folder is already a source folder and an include path in the project
   settings, so nothing needs to be set up.
4. **Select your library** in `Core/Inc/kingfisher_config.h`:
   ```c
   #define CONTROL_LIBRARY   CONTROL_LIBRARY_BARRACUDA_ASS
   ```
   Build. With the stubs it compiles cleanly. Switch the line back to `CONTROL_LIBRARY_USLI_ATS` before pushing
   unless you mean to change the default.

## How a library plugs in

`main.c` doesn't know about any library. It calls two functions, and `control_library.c` forwards them to whichever
library is selected:

| Called by `main.c` | Forwarded to Barracuda ASS | What it should do |
|---|---|---|
| `control_library_init()` | `barracuda_ass_init()` | Once at startup: self-test, set up, arm. |
| `control_library_step()` | `barracuda_ass_run_once()` | Repeatedly: read sensors, estimate, control, command servos, log. |

`ControlLibraries/usli_ats/ats.c` is the finished example. Follow its shape: an init with startup checks, then a
fixed-period loop step. Its tuning constants live in `usli_ats/ats_config.h`, so give Barracuda its own
`barracuda_config.h` for gains and limits, and keep board-level settings in `kingfisher_config.h`.

## The drivers you can call today

Libraries currently call the board drivers directly. These are in `Core/Inc/`:

| Need | Driver | Main calls |
|---|---|---|
| Accelerometer and gyro | `imu.h` | `imu_init`, `imu_read` |
| Barometer | `ms5611.h` | `ms5611_init`, `ms5611_update` |
| Servo | `servo.h` | `servo_init`, `servo_attach`, `servo_write_degrees` |
| Flight log in flash | `flashlog.h` | `flashlog_init`, `flashlog_append`, `flashlog_mark_launch` |
| Sounds | `piezo.h` | `piezo_init`, `piezo_set_ready` |

## Things to know before you build on it

1. **The servo driver controls one servo.** It drives a single PWM channel for the ATS flap. Barracuda needs four
   canards, and Kingfisher v2 has four servo outputs. The driver must grow to four channels. That's a base-firmware
   change, so ask before changing `servo.c`, because the ATS library depends on it.
2. **The interface is not final.** The libraries call the drivers directly, and the plan is to replace that with one
   interface for requesting sensor data, commanding servos and supplying log records. Code that calls the drivers
   will need rework when it lands. To lower that cost, write the estimation and PID as plain functions that take
   numbers and return numbers, with no HAL or driver calls. They'll survive the change unmodified.
3. **Build switches live in `kingfisher_config.h`.** `DEBUG`, `ERASE_ON_BOOT` and `ENABLE_PIEZO` apply to all
   libraries. `ERASE_ON_BOOT` formats the flash at boot and destroys the saved flights. Leave it at 0.
4. **Nothing in `Core/` should include a library's header**, other than `main.c` including `control_library.h`.
   Dependencies point one way: libraries use the base firmware, never the other way round.

## What's still open in Barracuda

From the comments in your original file:

- State estimation: turn sensor data into pitch, yaw and roll.
- PID control: a controller that keeps the rocket straight.
- Canard allocation: done in `torque_to_motor_position`, but `max_angle` is a placeholder of 8 until mechanical gives
  the real limit.
- Data logging and actuation: write the data and drive the servos.

## Reference

- `ControlLibraries/README.md`: library table, selecting and adding a library.
- `ControlLibraries/usli_ats/ats.c`: the finished library to copy from.
- The original `motmot` branch on GitHub is untouched.
