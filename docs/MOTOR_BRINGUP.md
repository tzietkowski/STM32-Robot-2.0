# Motor bring-up | 2026-12-20

## Current operating range

Use 0 to stop a wheel or 48 to 250 RPM inclusive for forward speed control. For example, RPM 48 250 runs both wheels at opposite ends of the supported range. The firmware rejects invalid RPM or SET pairs and stops both outputs. Manual PWM remains 0 to 100%. The 263 RPM rows below document earlier experiments. Both wheels fell short at that target in the final sweep.

The 48 to 250 RPM limit passed the host tests after the last hardware sweep. The installed build at the time of this report still accepted 263 RPM. The [battery wiring](DRIVE_WIRING.md) differs from the 6 V identification setup.

[View the wiring diagram and three measurement plots](../README.md).

## From PWM to wheel speed

The first goal was to turn one wheel. We then ran both wheels in both directions, added UART commands, measured encoder counts and closed the speed loop for forward motion. See [wiring and commands](DRIVE_WIRING.md).

TIM3 runs at 84 MHz. With PSC = 0 and ARR = 4199 each PWM period takes 4200 ticks, giving 20 kHz. At 25% the compare register held 1050. The motor did not start at 25% or 50%, but did at 100%. Early manual starts occurred around 56% left and 58% right. Later starts at 59-60% were inconsistent. Supply and load matter. The earlier battery trials and the regulated supply trials are separate experiments.

TIM4 and TIM5 count both quadrature channels at x4. The right count sign is reversed in software. RPM = change in counts / elapsed seconds / 39 assumes 2340 counts per output revolution. Check that assumption by counting several complete wheel turns. All RPM values below use this provisional scale.

## Open-loop measurements

[Encoder samples](measurements/bench_steps.csv) were recorded with wheels raised and a current-limited 6 V motor supply. Each wheel ran separately for one second with roughly 20 ms samples. Speed comes from the last 300 ms. The first-order fit in desktop/analyze_drive.py estimates tau, the time to reach about 63% of final speed. Coast measures continued motion after disabling the drive.

| Wheel | PWM % | Counts/s | Estimated RPM | Tau ms | Coast ms |
|---|---:|---:|---:|---:|---:|
| LEFT | 60 | 1830 | 46.9 | 157 | 240 |
| RIGHT | 60 | 1870 | 48.0 | 142 | 240 |
| LEFT | 65 | 3433 | 88.0 | 102 | unconfirmed |
| RIGHT | 65 | 3633 | 93.2 | 100 | unconfirmed |
| LEFT | 70 | 5097 | 130.7 | 84 | 601 |
| RIGHT | 70 | 5335 | 136.8 | 88 | 600 |
| LEFT | 75 | 6819 | 174.9 | 81 | 780 |
| RIGHT | 75 | 7066 | 181.2 | 86 | 760 |
| LEFT | 80 | 8537 | 218.9 | 79 | 921 |
| RIGHT | 80 | 8762 | 224.7 | 89 | 880 |
| LEFT | 85 | 10287 | 263.8 | 83 | 1080 |
| RIGHT | 85 | 10283 | 263.7 | 82 | 1020 |
| LEFT | 90 | 11912 | 305.4 | 81 | 1180 |

The initial observation window was too short at 70%. Later trials allowed two seconds and required 200 ms without pulses. The 65% stop times remain unknown. At 85% an unexpected count change on the idle wheel prompted a successful retry. At 90% the right encoder changed by four counts while idle. The series stopped there. No paired 90%, 95% or 100% calibration exists. The longest observed coast was 1.18 s. No full-speed reversal or active braking was validated.

## How to read the firmware

1. Start in firmware/app/app.cpp. The loop handles serial input and the button.
2. Follow motor_terminal.hpp. It reads encoder changes and updates each wheel about every 20 ms.
3. Read PIDController::step in pid_controller.hpp. A ramp limits target changes to 500 RPM/s. A lookup table estimates the PWM needed for that speed. P corrects the current speed error and I corrects persistent error. The integral is limited to avoid accumulating excessive correction at saturation. D reacts to filtered changes in measured speed.
4. The motor driver converts the result to timer ticks. Each wheel has its own measured curve and interpolated PI gains over 60-85%. The derivative term remains provisional.

## Closed-loop results before the low-speed change

[Recorded response](measurements/speed_response.csv) with both wheels running. Each row averages the final 20 reported readings of a three-second step. The two 48 RPM rows show startup and return from high speed. This averaging window differs from the desktop settling report.

| Target RPM | Left RPM | Right RPM |
|---:|---:|---:|
| 48 | 54.10 | 50.65 |
| 60 | 60.00 | 60.15 |
| 80 | 79.80 | 80.00 |
| 100 | 100.10 | 100.10 |
| 125 | 125.40 | 125.20 |
| 150 | 149.95 | 150.00 |
| 175 | 174.70 | 175.45 |
| 200 | 200.00 | 200.10 |
| 225 | 225.10 | 224.70 |
| 250 | 249.95 | 249.85 |
| 263 | 260.70 | 263.25 |
| 48 | 54.15 | 52.15 |

At the sampled targets from 60 through 250 RPM the largest mean error reported by the board was 0.45 RPM. Host timing and count estimates differed by roughly 1-2%. These figures describe feedback tracking only. At 263 RPM the left wheel averaged 2.30 RPM low. At 48 RPM it averaged 6.10 RPM high on startup. A 60% minimum left little room to slow down.

The next version retained 60% for startup and allowed 59% after 200 ms above 20 RPM. It also improved interval timing and added DIAG. Only idle communication was checked on that version. Moving tests followed later in this report.

## Verification and handover

The first readability refactor passed Debug and Release builds, 24 host C/C++ tests and 21 Python tests. A local comparison of 108000 simulated controller updates returned identical PWM commands before and after refactoring. The Debug build was flashed and verified over SWD on the NUCLEO-F411RE. After reset, COM5 returned OK for STOP, STATUS (PI_OFF), ENC (both zero) and DIAG. No motion was commanded.

- [x] Verify flash and idle responses to STOP, STATUS, ENC and DIAG.
- [ ] On the raised, current-limited bench check each encoder sign and counts per revolution. Investigate idle-wheel counts.
- [ ] Verify B1, STOP and loss of KEEP at low speed. Confirm coast to rest.
- [x] Repeat the recorded target sequence and save the startup kick trace below.
- [ ] Verify the final command limits on the board and repeat cold starts.
- [ ] Review results before merging. Loaded operation and controlled reversal remain future work.


### 2026-12-20 | Aborted bench run

The first post-refactor sweep stopped before the first 50 ms STATUS sample returned a speed. STATUS reported PI_OFF at the 48 RPM target. Counts changed from (0, 0) to (+2, -3) and remained stable after STOP. DIAG showed a 20003 us control interval. A negative encoder delta can disarm the controller. The exact trip cause was not logged. No speed plateau was measured. The subsequent encoder check is documented below.

Repeat at 48 RPM also returned PI_OFF on the first STATUS poll. Counts were (+2, -3) both before starting and at that poll. DIAG reported 20001 us. After STOP both readings were (+2, -4). The final negative count alone cannot establish what triggered the shutdown.

### Independent 70% PWM checks

[Manual measurements](measurements/manual70.csv) with PID disabled. Left gained 3478 counts in 0.8 s, approximately 124.97 RPM over the last three intervals. Right changed from -4 to -7 at the first 100 ms sample, triggering STOP. It settled at -19. Neither inactive encoder changed during the other test. Both counts were stable across the final 400 ms check. Verify physical direction and right encoder signals before another powered run.

### Right encoder reconnected

[Right at 70%](measurements/right70_reconnected.csv) gained 3567 counts in 0.8 s, approximately 128.39 RPM over the last three intervals. [First 48 RPM start](measurements/startup48.csv) averaged 48.40 left and 47.75 right over the final 20 readings. On the [next start](measurements/startup48_retry.csv) the left count stayed at 10741 while the right gained 180 counts by 159 ms. PI_OFF followed, consistent with the 160 ms feedback timeout. Left wheel motion was not independently observed. STOP and stable counts confirmed. Higher targets remain untested on this build.


## Startup kick and completed sweep

Each newly enabled wheel starts at 70% until a sample contains at least three forward counts. If motion is still missing at the first control update at or after 60 ms, reduce duty to 60%. Keep the 160 ms feedback timeout. Changing a moving target does not repeat the kick.

Debug flashed and verified. Both firmware builds passed, 25 native and 21 Python tests passed. One raised-wheel sweep completed with the startup kick. STOP confirmed with stable counts and zero duty. Repeatability and loaded performance remain open. [Raw trace](measurements/kick_start.csv). Board RPM means over the final 20 samples of each step.

| Target | Left | Right |
|---:|---:|---:|
| 48 | 47.90 | 47.85 |
| 60 | 59.70 | 60.05 |
| 80 | 79.80 | 80.00 |
| 100 | 100.10 | 100.10 |
| 125 | 124.80 | 124.95 |
| 150 | 150.00 | 150.00 |
| 175 | 174.80 | 175.40 |
| 200 | 200.10 | 200.50 |
| 225 | 225.30 | 225.10 |
| 250 | 250.05 | 250.35 |
| 263 | 255.55 | 259.20 |
| 48 | 45.80 | 46.30 |

Neither wheel held the 263 RPM target within 3 RPM. On return to 48 RPM, the left and right readings stayed within 3 RPM after 1.91 and 1.56 seconds respectively. Host-timed encoder estimates were roughly 1% higher across the middle range. The encoder scale remains provisional.
