# Control Libraries

Kingfisher is a control platform. The **base firmware** in `Core/` owns the board: clocks, pins, the sensor, flash,
servo and piezo drivers, and the ST-LINK export. A **control library** in this folder is the application on top of it:
the code that decides what the rocket's moving parts do. One library is built into the firmware at a time.

| Library | Folder | Application | Status |
|---|---|---|---|
| USLI ATS | `usli_ats/` | Apogee Targeting System using airbrakes | Flown, builds |
| Barracuda ASS | `barracuda_ass/` | Active Stability System using canards (formerly the `motmot` branch) | Canard allocation only |

## Selecting a library

Set `CONTROL_LIBRARY` in `Core/Inc/kingfisher_config.h`:

```c
#define CONTROL_LIBRARY   CONTROL_LIBRARY_USLI_ATS       // or CONTROL_LIBRARY_BARRACUDA_ASS
```

`main.c` only calls `control_library_init()` once and `control_library_step()` forever. `control_library.c` routes
those to the selected library. The other library's code is still compiled but never called, and the linker drops it.

## Where settings go

- **Board and shared firmware** (build switches such as `DEBUG`, `ERASE_ON_BOOT`, `ENABLE_PIEZO`, board I/O, servo pulse
  limits): `Core/Inc/kingfisher_config.h`.
- **One library's tuning** (rocket constants, PID gains, timings, filter noise): that library's own config, for example
  `usli_ats/ats_config.h`.

## Adding a library

1. Make a folder here, such as `ControlLibraries/my_library/`, with a header and a source file that provide an `init` and
   a `run_once` function.
2. Add a `CONTROL_LIBRARY_MY_LIBRARY` number in `Core/Inc/kingfisher_config.h`.
3. Add a branch for it in `control_library.c`.
4. Put its tuning constants in a config header in its own folder.
5. Add a row to the table above.

## Current limitation

The libraries still call the board drivers (`imu_read`, `ms5611_update`, `servo_*`, `flashlog_*`) directly. The goal is a
single universal interface through which a library requests sensor data, commands servo positions, and supplies log
records, so a library never touches board hardware. That interface isn't written yet. The two-function
`control_library.h` is the start of it.
