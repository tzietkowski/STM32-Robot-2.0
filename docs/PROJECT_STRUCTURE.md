# Project structure

| Path | Responsibility |
| --- | --- |
| `exercises/day01_fundamentals/` | CubeIDE project, IOC, startup, linker scripts, application entry point, HAL and CMSIS |
| `firmware/CMakeLists.txt` | Firmware source list and NUCLEO-F411RE build settings |
| `src/` | HAL-independent application logic and its public interfaces |
| `tests/unit/` | Windows-native C17 and C++17 tests registered with CTest |
| `tests/integration/` | Python integration tests and future UART fixtures |
| `cmake/` | ARM toolchain discovery |
| `.vscode/` | Workspace tasks, IntelliSense, testing and debug configurations |
| `build/<preset>/` | Local build output and compilation database |
| `docs/` | Robot documentation |
