# Technical decision log

Use **Accepted** for agreed decisions, **Proposed** for candidates, and **Open** for unresolved questions.

| Date | Context | Decision or proposal | Rationale | Status |
| --- | --- | --- | --- | --- |
| 2026-12-03 | Development environment | Windows, STM32CubeIDE, and STM32CubeMX | Match the agreed development and STM32 configuration workflow. | Accepted |
| 2026-12-03 | Course scope | Teach Embedded C and Embedded C++ from the beginning | Build both language skills for the target role. | Accepted |
| 2026-12-03 | Language baselines | C17 and C++17 | Both modes passed compilation checks with the installed ARM toolchain. | Proposed |
| 2026-12-03 | Scheduling and firmware structure | Evaluate FreeRTOS after defining requirements | Scheduling needs, timing constraints, and hardware are still open. | Open |
| 2026-12-06 | Primary learning board | Use the STM32 NUCLEO-F411RE | The board matches the target of an existing local project. USB detection and SWD Hot Plug identification are verified. Firmware execution and breakpoint debugging remain pending. | Proposed |
| 2026-12-06 | Secondary learning board | Use the STM32F4 Discovery | The available board provides a second STM32F4 target for later portability exercises. | Proposed |
| 2026-12-06 | Drivetrain | Use two N20 encoder motors for differential drive | The proposed drive requires independent wheel feedback. Verify quadrature signals, mechanical fit, and motor ratings. | Proposed |
| 2026-12-06 | Desktop application | Use Python | Builds on prior Python experience for computer control and telemetry. Transport and interface details remain open. | Proposed |
| 2026-12-06 | Firmware learning sequence | Establish bare-metal firmware before considering FreeRTOS integration | Use the bare-metal assessments to check peripheral, timing, and debugging skills before introducing scheduling. | Proposed |
| 2026-12-06 | Motor driver | Use L298N modules for initial laboratory experiments after compatibility checks | The modules are available. Final driver selection depends on electrical verification of the motor, driver, and power source. | Proposed |
| 2026-12-06 | Native Windows host exercises and unit tests | Use MSYS2 UCRT64 GCC/G++ with existing CMake, Ninja, and CTest | Provides native Windows output and familiar GCC options alongside the ARM GNU toolchain. Installation requires approval. Native build and test execution remain to be verified. | Proposed |
| 2026-12-13 | VS Code migration | Add CMake presets around the existing CubeIDE exercise and share portable sources through a library target | Reuse generated hardware setup and compile the same control code on Windows and STM32. | Accepted |
| 2026-12-18 | Toolchain | Retain UCRT64 for host and ARM GCC for firmware in native VS Code | Both Debug presets passed. | Accepted |
| 2026-12-18 | Robot 2.0 | NUCLEO-F411RE, Yahboom TT pair in place of proposed N20, L298N and Python over UART | Learner confirmed the [target architecture](PROJECT_ARCHITECTURE.md). Electrical validation remains open. | Accepted |
