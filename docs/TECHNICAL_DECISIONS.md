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

## 2026-12-19 - Motor control
Use one MotorDriver per L298N bridge with separate TIM3 channels and a shared timer period. The driver accepts duty in percent (0-100). The existing C motor model uses 0-255 and is not connected to this interface yet. Direct reversal commands stop the channel and return false. The caller must allow mechanical stopping before requesting the opposite direction again.

## 2026-12-19 - UART bench terminal
USART2 over ST-LINK VCP uses 115200 8N1. Send one uppercase ASCII line at a time and wait for its reply. LEFT n and RIGHT n update one channel, FORWARD n updates both (integer percent 0..100). STOP or B1 stops both. Each wheel expires independently 2000 ms after its last valid command. OK echoes the request and confirms command acceptance only. ERR STOPPED indicates rejected input. This polling implementation targets manual bench trials. It has no heartbeat or independent hardware timeout. A paused CPU cannot enforce the software deadline.
Encoder counts use signed 64-bit software accumulation of wrap-corrected deltas in the main loop. ENC STREAM polls from Python. See [drive wiring](DRIVE_WIRING.md).
Both wheels physically moved forward. Keep the wiring unchanged and invert TIM5 deltas after wrap correction so forward is positive on both sides.

## 2026-12-20 - Forward speed bench mode
This historical interface was superseded by continuous PID and the 48 to 250 RPM limits below. RPM left right started a single two-second test from idle with two targets of 48..263 RPM. The provisional scale is 2340 counts/rev. A 20 ms polled loop uses actual elapsed seconds and counts/s, a 500 RPM/s startup reference ramp from the lowest calibrated rate, interpolated feedforward and midpoint PI gains from the 6 V unloaded sweep. Output is limited to 60..85% in PI mode. Conditional integration pauses during ramp and outward saturation. STOP, B1, bad input, negative motion, 160 ms missing credible motion or an interval above 40 ms disarm both outputs. Stopping uses coast. No reversal. STATUS reports PI feedback or PI_OFF. Manual PWM remains independent of PI limits.

## 2026-12-20 - Continuous forward PID
Supersedes the fixed-duration PI interface. The Windows client renews an active loop with KEEP every 250 ms, with a two-second firmware timeout. SET updates an active loop only. Zero disables an individual channel. The 20 ms loop uses filtered derivative on measurement (provisional Td 5 ms, filter 60 ms), a symmetric reference ramp and the previous feedforward and PI maps. See DRIVE_WIRING.md for controls.

## 2026-12-20 - Low-speed PID trial
Start at 60%. Permit a 59% correction floor after 200 ms of valid motion at or above 20 RPM. Keep feedforward, gains and the 85% ceiling unchanged. Use SysTick fractional milliseconds for control intervals. DIAG reports tick, sample microseconds, period, and each target, measured RPM and CCR. This improves interval resolution but does not calibrate the oscillator. Deploy firmware and desktop client together.


## 2026-12-20 | Wheel startup after intermittent stalls

Each newly enabled wheel starts at 70% until a sample contains at least three forward counts. If motion is still missing at the first control update at or after 60 ms, reduce duty to 60%. Keep the 160 ms feedback timeout. Changing a moving target does not repeat the kick.


## 2026-12-20 | Forward speed limits

The supported nonzero command range is now 48 to 250 RPM per wheel. Zero stops that wheel. The earlier 263 RPM target exceeded the speed both wheels could sustain during the final sweep. Keep the 85% PID ceiling, the startup kick and manual PWM unchanged. Reject out-of-range commands instead of silently adjusting them. See [measurements](MOTOR_BRINGUP.md).
