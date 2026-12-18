# Environment verification

Audit date 2026-12-13. Windows native PowerShell. The audit began read-only. After session permissions were expanded, the migration was applied and the builds and tests were run from the original repository.

| Component | Status | Evidence |
| --- | --- | --- |
| Git | PASS | 2.47.1.windows.2. `master` has no commits. Repository status and diff were checked with an exact-path per-command safe.directory override after Windows reported different ownership. |
| VS Code | PASS | Microsoft VS Code 1.146.0 x64 responded through its full CLI path. The first `code` in PATH was Cursor. The CLI could enumerate extensions despite a denied write to its normal log directory. |
| VS Code extensions | PASS | Official ST pack 3.11.0, ST ST-LINK adapter 1.5.1, Microsoft C/C++ 1.35.6, CMake Tools 1.25.10, Python 2026.10.0 and Debugger 2026.6.0 were already installed. |
| STM32CubeIDE | PASS | Installation 2.0.0 confirmed. Existing Day 01 `.project`, `.cproject`, and `.ioc` identified. |
| STM32CubeMX | NOT TESTED | IOC metadata records 6.16.1 and the user's Cube repository contains STM32CubeF4 1.28.3. The standalone CubeMX executable was not found in the inspected locations. |
| STM32CubeProgrammer | PASS | CLI 2.22.0 ran the read-only ST-LINK list command. |
| ST-LINK GDB Server | PASS | CubeIDE bundle executable returned 7.12.0. |
| ARM GCC / G++ | PASS | Both 13.3.1 (ST 13.3.rel1). Separate C17 and C++17 compilation samples returned 0. |
| ARM GDB | PASS | 14.2.90.20240526-git opened the Debug ELF and found `main` at `0x0800073c`. |
| CMake / Ninja | PASS | CMake 4.4.3 / Ninja 1.13.2. Debug and Release configured and built from the original Day 01 sources. |
| Firmware artifacts | PASS | Both builds produced ELF, HEX, BIN, map, and compilation database. |
| Native Windows C17 / C++17 | PASS | MSYS2 UCRT64 GCC/G++ 16.2.0 Rev7 built the C17 and C++17 examples in Debug and Release. |
| Host command-line debugging | PASS | GDB 18.1 broke inside the Unity smoke test, printed the local array as `{2, 4}`, and continued to exit 0. |
| Unity, GoogleTest and GoogleMock | PASS | Unity v2.6.1 and GoogleTest/GoogleMock v1.17.0 built. CTest passed both registered cases in Debug and Release. |
| CTest exit reporting | PASS | CTest 4.4.3 ran independent checks using `cmake -E true` and `cmake -E false`. It returned 0 for passing checks and 8 for intentional failure. The Unity assertion probe also returned 1 directly and 8 through CTest. The probe was then disabled. |
| Python and virtual environment | PASS | Python 3.13.1 (explicit local install) and pip 24.3.1. The repository venv was created and the test scripts compiled with `py_compile`. Store Python 3.12 returned access denied. |
| pytest / pyserial / Python failure probe | PASS | pytest 8.4.2 and pyserial 3.5 installed in `.venv`. The loopback test passed with exit 0 and the intentionally false assertion reported exit 1. |
| VS Code settings, tasks and launches | PASS | Four workspace JSON files parsed. The ST debug type and image properties were checked against the installed adapter schema. |
| VS Code tasks | PASS | Native VS Code ran Build stm32-debug, Test host-debug, and Run pytest. All exited 0 after removing the redundant task PATH override and relying on the CMake preset. |
| VS Code host debug | PASS | The Microsoft C/C++ debug adapter stopped the Unity launch at entry. |
| VS Code Testing view and Python debugger | NOT TESTED | The workspace tasks were exercised. Testing view discovery and the Python debug session were not exercised. |
| USB probe / SWD | FAIL | CubeProgrammer reported `No ST-Link detected!`. The first Windows PnP query was denied. A later PnP query completed without matching STM32 or ST-LINK devices. |
| STM32 flash, breakpoint, watch, memory, registers | NOT TESTED | No probe enumerated. Programming requires approval. |
| WSL | BLOCKED | Session returned `Wsl/E_ACCESSDENIED`. The migration uses native Windows. |
| Repository write | PASS | All 27 migration files were applied after the directory became writable. |

The PATH contained STM32 ARM GCC, CMake, Ninja, Git, and both Cursor and Microsoft VS Code entry points. CubeProgrammer and ST-LINK GDB Server were invoked by full path. The native Python installation was also invoked by full path. The firmware checks first used the source path override in staging and then passed from the repository with the default paths. Initial host configuration and Python dependency downloads failed under the restricted session. After access changed, the official MSYS2 archive and packages, Python dependencies and CMake test frameworks were obtained successfully.

Dependency revisions observed in the Debug build were Unity `cbcd08fa7de711053a3deec6339ee89cad5d2697` and GoogleTest `52eb8108c5bdec04579160ae17225d66034bd723`.

## 2026-12-18 - Windows working tree

- Installed openai.chatgpt 26.1215.22330 with approval and confirmed registration using the Microsoft VS Code CLI. The first code command on PATH launches Cursor.

- CMake host-debug configured and built. CTest passed 3/3 including GoogleTest/GoogleMock, Unity smoke and 10 Unity motor cases for speed and direction. No direct getter test.
- pytest passed 1/1 using pySerial loop://. Initial WinError 5 on .pytest_cache disappeared after moving the cache into build. No physical UART test.
- Clean stm32-debug rebuild linked day01_fundamentals.elf. ARM GDB resolved App_Loop offline. Host GDB stopped in motor_set_speed with speed 100.
- CubeProgrammer listed NUCLEO-F411RE. The installed ST adapter exposes stlinkgdbtarget and string serverPort. Preserved port 41234. No flash, live SWD session or on-board breakpoint attempted.
- Checked workspace JSON, task references, tool paths, CubeMX executable and IOC. Command-line checks do not verify GUI launches, IntelliSense rendering, extension activation or Codex sign-in.
- Current firmware depends on untracked firmware/app and firmware/drivers files. A clean checkout of HEAD does not reproduce this working tree.
