# STM32 Robot 2.0

A 30-day portfolio project for a Junior Embedded C/C++ Developer role. The planned result is a PC-controlled mobile robot with encoder-equipped DC motors.

The course introduces Embedded C and Embedded C++ together, then covers STM32 peripherals, firmware engineering, and system integration. Development uses native Windows VS Code with CMake, STM32CubeMX and the NUCLEO-F411RE. The existing CubeIDE project remains available as a fallback. The CMake builds use C17 and C++17.

**Status:** Local Git repository initialized. The preliminary hardware inventory and draft 30-day roadmap are available. The NUCLEO-F411RE was detected over USB and identified over SWD in Hot Plug mode.

Day 05B covers unit testing with Unity and GoogleTest/GoogleMock. Windows host tests use the MSYS2 UCRT64 toolchain. Programming requires approval. See the migration verification report for the latest results.

- [Requirements](docs/PROJECT_REQUIREMENTS.md)
- [Learning roadmap](docs/LEARNING_ROADMAP.md)
- [Environment audit](docs/STM32_ENVIRONMENT_AUDIT.md)
- [VS Code setup](docs/STM32_VSCODE_SETUP.md)
- [Testing guide](docs/TESTING_GUIDE.md)
- [Verification](docs/ENVIRONMENT_VERIFICATION.md)
- [Quick start in Polish](docs/QUICK_START_PL.md)
