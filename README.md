# Launch Rail Board (LRB)

Firmware for the UCSOAR Launch Rail Board, targeting the **STM32G491MESx**.
This README focuses on the application code in `Components/`; generated
startup/RTOS infrastructure and vendor code are intentionally not covered in
depth. Each Git submodule has its own README for its internals.

## Application structure

`Components/main_avionics.cpp` is the application entry point. Its `run_main()`
initializes `CubeTask`, `DebugTask`, `CANBusTask`, and `NAU7802Task`, then starts
the scheduler. `ProfilerTask` is initialized when runtime statistics are
enabled.

### Startup flow

The generated `main()` initializes the MCU and creates the idle-time
`defaultTask`, then calls `run_interface()`. That bridge reaches
`main_avionics.cpp`, where the application tasks are created before
`osKernelStart()` starts the scheduler. The default task is created earlier,
but its loop only runs once the scheduler is active.

![LRB firmware startup flow](docs/images/startup-flow.svg)

| Component | Responsibility |
| --- | --- |
| `Components/Communication/CANTask.cpp` | Active RS485 communications task; encodes telemetry/control messages with EmbeddedProto, CRC16, and COBS. FDCAN is an optional, currently stubbed backend. |
| `Components/NAU7802Task.cpp` | Reads the NAU7802 over I2C, filters samples, supports calibration/tare, and queues load-cell telemetry when logging is enabled. |
| `Components/SoarDebug/DebugTask.cpp` | Receives USART2 console commands and forwards sensor/communications commands to their tasks. |
| `Components/LRBControl/LRBControlTask.cpp` | Builds and sends the board's system/rocket state through `CANBusTask`. |
| `Components/Communication/TelemetryTask.cpp` | Telemetry scheduling/logging task implementation. |
| `Components/Communication/LRBProtoTask.cpp` | Protocol message handlers for control, command, and telemetry messages. |

Task queue, stack, and priority settings are in
`Components/SystemDefines.hpp`. See each task's source and header for its
commands, event handling, and implementation details.

## Getting started

Clone the repository with its submodules:

```sh
git clone --recurse-submodules https://github.com/UCSOAR/LaunchRailBoard.git
cd LaunchRailBoard
```

If you already cloned it without submodules, initialize them with:

```sh
git submodule update --init --recursive
```

The communications submodule uses an SSH URL, so GitHub SSH access must be
configured to fetch it. Open the repository in STM32CubeIDE by importing the
existing project (or opening `.project` directly if it is not recognized), then
build the `Debug` or `Release` configuration. The included `.launch` files
provide IDE launch configurations. `LRB.ioc` contains the STM32CubeMX
peripheral configuration.

## Debug console

The debug console uses USART2 (`UART::Debug`); the receiver uses carriage return
(`\r`) as the command terminator. Board communications use USART3 / RS485
(`UART::FSB`).

### Debug console commands

Type `h` in the console for the command list printed by the firmware.

| Command | Action |
| --- | --- |
| `sysinfo` | Print heap and runtime information |
| `sysreset` | Trigger the firmware's reset/assert path |
| `rs485_tx` | Queue a test load-cell packet (1234 g) |
| `nau_read` | Read and print one NAU7802 sample |
| `nau_stat` | Print sensor, calibration, and configuration status |
| `nau_drdy` | Print data-ready status |
| `nau_on`, `nau_off`, `nau_tog` | Enable, suspend, or toggle periodic sampling |
| `nau_log`, `nau_nolog` | Enable or disable calibrated telemetry logging |
| `nau_c500`, `nau_c1000` | Capture the 500 g and 1000 g calibration points |
| `nau_tare` | Tare using a stable sample average (after calibration) |
| `nau_g1`, `nau_g2`, `nau_g4`, `nau_g8`, `nau_g128` | Set the NAU7802 gain |
| `top`, `topq` | Start or stop the profiler when runtime stats are enabled |

## API documentation and diagrams

API documentation is generated from the application components with
[Doxygen](https://www.doxygen.nl/) and [Graphviz](https://graphviz.org/).
Install both tools, then run from the repository root:

```sh
doxygen Doxyfile
```

Open `build/docs/html/index.html` in a browser. The generated HTML includes
class, collaboration, include-dependency, and call/caller graphs for
`Components/` where Doxygen can infer those relationships. Graphviz must be
installed and its `dot` executable available on `PATH` for diagrams to render.
Generated documentation is placed under the ignored `build/` directory.

`Doxyfile` documents `Components/` only, keeping the API and diagrams focused
on application tasks rather than generated code or external dependencies.
