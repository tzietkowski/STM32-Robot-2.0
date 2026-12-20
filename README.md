# STM32 Robot 2.0

The NUCLEO-F411RE controls two encoder-equipped DC motors through an L298N bridge. A PC sends commands over the ST-LINK virtual serial port. Each wheel accepts 0 for stop or 48 to 250 RPM for forward speed control.

## Drive wiring

[![NUCLEO-F411RE, L298N, motor and encoder connections for the 2S LiPo setup](docs/drive-wiring.jpg)](docs/drive-wiring.jpg)

### Power and jumpers

Disconnect USB and the battery before changing wires or jumpers. The 2S LiPo powers the bridge and its onboard regulator. Keep **5V-EN fitted** so the regulator supplies the L298N logic. **Leave the +5V terminal unconnected.** The NUCLEO runs from USB.

| Source | Connect to |
| --- | --- |
| PC USB | NUCLEO ST-LINK USB for board power, programming and serial commands |
| 2S LiPo positive (7.4 V nominal) | L298N VS motor input marked +12V |
| 2S LiPo negative | L298N GND directly, keeping motor current out of the NUCLEO wiring |
| NUCLEO GND (CN10-20) | L298N GND for a common signal reference |
| NUCLEO 3V3 (CN7-16) | VCC on both encoders |
| NUCLEO GND (CN7-19 and CN7-20) | Left and right encoder GND respectively |

The [6 V bench measurements](docs/MOTOR_BRINGUP.md) describe earlier tests. Check startup and speed tracking again on battery power before relying on those results.

### Motor and encoder connections

Remove the **ENA and ENB** jumpers so TIM3 can drive both enable inputs at 20 kHz. Connector numbers below refer to the ST Morpho headers on the [NUCLEO-F411RE (UM1724)](https://www.st.com/resource/en/user_manual/um1724-.pdf#page=59). Follow signal labels because cable colors can vary.

| Signal | Left wheel | Right wheel |
| --- | --- | --- |
| PWM | PC6 (CN10-4) to ENA | PC7 (CN10-19) to ENB |
| Direction 1 | PC8 (CN10-2) to IN1 | PC10 (CN7-1) to IN3 |
| Direction 2 | PC9 (CN10-1) to IN2 | PC11 (CN7-2) to IN4 |
| Motor M1 / M2 | OUT1 / OUT2 | OUT3 / OUT4 |
| Encoder A | PB6 (CN10-17), TIM4 CH1 | PA0 (CN7-28), TIM5 CH1 |
| Encoder B | PB7 (CN7-21), TIM4 CH2 | PA1 (CN7-30), TIM5 CH2 |

Before applying motor power, verify 3.3 V encoder signals and check that each forward wheel turn increases the corresponding count with the ENC command. Keep both wheels raised for the first powered test. Check each wheel separately and keep the power disconnect accessible.

- [Wiring checks and terminal commands](docs/DRIVE_WIRING.md)
- [Motor bring-up, measurements and verification](docs/MOTOR_BRINGUP.md)

## Drive measurements

The plots use encoder data from raised wheels on a current-limited 6 V bench supply. RPM estimates assume 2340 counts per wheel revolution. This scale still needs independent verification.

### Wheel speed at fixed PWM

![Left and right wheel speed versus PWM duty](docs/measurements/pwm-speed.svg)

At 70% duty the left wheel averaged 130.7 RPM and the right 136.8 RPM. This difference is why each wheel has its own controller. Only the left motor completed the 90% measurement. [PWM samples](docs/measurements/bench_steps.csv)

### Tracking a speed command

![Target and measured RPM for both wheels during a 36-second sweep](docs/measurements/speed-tracking.svg)

The dashed line shows the command. At the historical 263 RPM step the wheels averaged 255.55 and 259.20 RPM over the last 20 samples. The current source rejects targets above **250 RPM**. The limit was tested on the host after this sweep. [Full sweep](docs/measurements/kick_start.csv)

### Low-speed startup

![Two three-second starts at 48 RPM before and after the controller changes](docs/measurements/startup-comparison.svg)

At a 48 RPM target, the last 20 readings averaged **54.10 left and 50.65 right** in the [earlier run](docs/measurements/speed_response.csv). They averaged **47.90 left and 47.85 right** in the [updated run](docs/measurements/kick_start.csv). The controller changes included a lower minimum duty after startup, finer timing and a brief startup pulse. These two runs do not isolate the effect of any single change.

## Development

The course introduces Embedded C and Embedded C++ together, then covers STM32 peripherals, firmware engineering, and system integration. Development uses native Windows VS Code with CMake, STM32CubeMX and the NUCLEO-F411RE. The existing CubeIDE project remains available as a fallback. The CMake builds use C17 and C++17.

See [drive verification](docs/MOTOR_BRINGUP.md) for the latest motor tests and [environment verification](docs/ENVIRONMENT_VERIFICATION.md) for the original toolchain checks. Open the repository root in Microsoft VS Code and follow the [setup guide](docs/STM32_VSCODE_SETUP.md). The STM32 launch writes flash and requires approval.

- [Architecture](docs/PROJECT_ARCHITECTURE.md)
- [Active hardware](docs/HARDWARE_INVENTORY.md)
- [Requirements](docs/PROJECT_REQUIREMENTS.md)
- [Learning roadmap](docs/LEARNING_ROADMAP.md)
- [Environment audit](docs/STM32_ENVIRONMENT_AUDIT.md)
- [VS Code setup](docs/STM32_VSCODE_SETUP.md)
- [Testing guide](docs/TESTING_GUIDE.md)
- [Verification](docs/ENVIRONMENT_VERIFICATION.md)
- [Quick start in Polish](docs/QUICK_START_PL.md)
