# Project structure

| Path | Responsibility |
| --- | --- |
| `exercises/day01_fundamentals/` | CubeIDE project, IOC, startup, linker scripts, application entry point, HAL and CMSIS |
| `firmware/CMakeLists.txt` | Explicit Day 01 source list and NUCLEO-F411RE build settings |
| `firmware/app/` | UART commands, timing, wheel feedback and PID control |
| `firmware/drivers/` | Motor, encoder and LED hardware interfaces |
| `desktop/` | Windows serial terminal, bench measurements and analysis scripts |
| `docs/measurements/` | Recorded CSV traces and SVG charts |
| `src/` | Earlier portable C motor exercise |
| `tests/unit/` | Windows-native C17 and C++17 tests registered with CTest |
| `tests/integration/` | Python integration tests and future UART fixtures |
| `cmake/` | ARM toolchain discovery |
| `.vscode/` | Workspace tasks, IntelliSense, testing and debug configurations |
| `build/<preset>/` | Local build output and compilation database |
| `docs/` | Course notes, development setup and verification evidence |

New control modules should be compiled from one set of sources. Add each module as a CMake library in the root build, then link it through `robot_logic`; both firmware and host tests already consume that target. Put STM32 HAL calls at the hardware boundary. A host test can supply inputs directly or use a fake for the boundary. Keep CubeMX-managed hardware setup under the existing exercise directory, and update the explicit firmware source list when generated sources change.
