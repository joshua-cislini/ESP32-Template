# LilyGO T-Display-S3 ESP32 Template

A small PlatformIO template for the **LilyGO T-Display-S3 (ESP32-S3)**, combining the Arduino firmware workflow with portable modules, host-side tests, strict diagnostics, and reproducible tooling.

The starter firmware prints its project name, version, and a greeting over USB serial. It deliberately has no display-driver dependency; add one when your application needs the LCD.

## Features

- PlatformIO debug and release firmware environments for `lilygo-t-display-s3`.
- PSRAM enabled and USB serial monitoring configured at 115200 baud.
- Portable application code separated from the Arduino entry point.
- Native Unity tests that run without a board or emulator.
- Shared warning flags and project metadata in `platformio.ini`.
- clangd, clang-format, and clang-tidy integration.
- VS Code tasks for build, upload, monitor, test, format, and analysis.
- GitHub Actions for formatting, native tests, and debug/release firmware builds.

## Prerequisites

- Python 3 and [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html):
  ```sh
  python -m pip install platformio
  ```
- A native GCC or Clang toolchain for host tests.
- Optional: `clang-format` and `clang-tidy` on `PATH` for quality checks.

The `tools/pio.py` wrapper uses the active Python installation, the PlatformIO IDE's default virtual environment, or `pio` on `PATH`. The firmware toolchain and Arduino framework are installed automatically by PlatformIO.

## Quick Start

```sh
# Build the default debug firmware
python tools/pio.py run

# Build optimized release firmware
python tools/pio.py run -e lilygo-t-display-s3-release

# Upload and open the serial monitor
python tools/pio.py run -t upload
python tools/pio.py device monitor

# Run portable tests on the host
python tools/pio.py test -e native
```

Connect the board before uploading. If automatic port detection selects the wrong device, set `upload_port` and `monitor_port` in the firmware environment or use a local PlatformIO override file.

## Project Layout

```text
include/
  greeting.h                 Portable public interface
src/
  main.cpp                   Arduino setup()/loop() and hardware integration
  greeting.c                 Allocation-free portable implementation
test/
  test_greeting/
    test_main.c              Native Unity test suite
lib/                       Project libraries discovered by PlatformIO
tools/
  pio.py                     PlatformIO discovery for CLI and IDE installs
  quality.py                 Format and static-analysis commands
.vscode/                     Portable editor settings and tasks
.github/workflows/ci.yml     Reproducible CI checks
platformio.ini               Board, build modes, warnings, and metadata
```

Keep hardware-dependent code in the firmware entry point or a board-specific module. Put logic that can run without Arduino in portable modules so the native test environment can build it.

## Configuration

`platformio.ini` is the single configuration point:

| Setting | Purpose |
|---|---|
| `PROJECT_NAME` | Firmware name printed at startup |
| `PROJECT_VERSION` | Firmware version printed at startup |
| `[env] build_flags` | Project metadata shared by all environments |
| `[env] build_src_flags` | Project-only warnings, promoted to errors without auditing vendor code |
| `lilygo-t-display-s3` | Debug firmware, board definition, PSRAM, and serial monitor |
| `lilygo-t-display-s3-release` | Optimized firmware using the same board configuration |
| `native` | Host tests; excludes `src/main.cpp` |

Change the project name and version in `[env]`. Add application dependencies with `lib_deps` in the firmware environment rather than copying host-specific binaries into `lib/`.

`BOARD_HAS_PSRAM` is enabled for this board. Remove it only if you intentionally target a variant without PSRAM.

## Tests

Each subdirectory under `test/` is an independent PlatformIO test suite. Add another suite as `test/test_<module>/test_main.c` or `.cpp`.

The native environment sets `test_build_src = true` and removes `src/main.cpp` from the test build. Portable modules are therefore compiled directly into each suite without pulling in Arduino hardware code.

```sh
# Run every native suite
python tools/pio.py test -e native

# Run one suite
python tools/pio.py test -e native -f test_greeting
```

The example covers normal formatting, default names, truncation, zero-sized buffers, and invalid input. Replace the greeting module and its tests with your own application logic.

## Formatting and Static Analysis

```sh
# Check formatting without modifying files
python tools/quality.py format-check

# Format project sources and headers (lib/ is excluded)
python tools/quality.py format

# Regenerate the compilation database after configuration changes
python tools/pio.py run -t compiledb

# Analyze portable modules with host clang-tidy
python tools/quality.py tidy
```

CLI tidy excludes `src/main.cpp` and analyzes portable modules natively; clang-tidy does not support every Xtensa GCC option. Board-specific translation units remain covered by clangd's cross-compiler-aware diagnostics.

The compilation database is generated only when requested; normal builds produce firmware. It contains local toolchain paths and is ignored by Git. VS Code's `Generate compilation database` task runs when the folder is opened and can also be run manually.

`lib/.clang-format` disables formatting for third-party code. Keep project-owned reusable libraries there only if you want them excluded from the formatting command as well.

## Continuous Integration

The GitHub Actions workflow has two independent jobs:

1. **Quality:** checks clang-format compliance and runs native Unity tests with warnings as errors.
2. **Firmware:** builds both debug and release firmware with warnings as errors.

CI validates compilation and portable behavior. Uploading, serial output, PSRAM, display hardware, and other peripherals still require testing on the physical board.
