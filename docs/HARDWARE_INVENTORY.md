# Hardware inventory

## Robot 2.0 bench status (2026-12-20)

- NUCLEO-F411RE, two Yahboom TT 6 V motors with 1:45 gearboxes and Hall quadrature A/B encoders, L298N and a 3D-printed 2WD chassis.
- LiPo 2S (7.4 V nominal), MB102, bench supply, multimeter, logic analyzer and Creality K2 Pro. The 2S LiPo feeds L298N VS and its onboard logic regulator with 5V-EN fitted. The +5V terminal is unused. USB powers the NUCLEO.
- The learner ran both motors using manual L298N inputs and observed A/B pulses from both encoders on a logic analyzer. ENA and ENB jumpers are removed. The STM32 subsequently drove both wheels on a current-limited 6 V supply. See [bench results](MOTOR_BRINGUP.md).
- Both encoders operated at 3.3 V. Verify the exact pinout, supply range, output levels, pull-ups and power scheme before connecting. The catalog value of 2340 counts per output revolution at x4 awaits measurement.

## Original inventory

The following list records availability at the initial audit. The environment audit checked connected devices and installed drivers at the time of the audit. It did not establish that the inventoried boards or USB-UART converter work. A dash in the quantity column means no count was confirmed.

| Category | Item | Quantity | Identification or inspection notes |
| --- | --- | --- | --- |
| Development boards | STM32 NUCLEO-F411RE | 1 | MB1136 rev C |
| Development boards | STM32F4 Discovery | 1 | MB997B |
| Development boards | MINI-STM32 V3.0 | — | Exact MCU pending verification |
| Development boards | STM32 Blue Pill | — | Exact MCU pending verification |
| Development boards | Arduino Mega 2560 | — | |
| Development boards | Arduino UNO | — | |
| Development boards | Arduino Sensor Shield V5.0 | — | |
| Sensors | BMP280 pressure and temperature sensor | — | |
| Sensors | KAMAMI KAmodMEMS2 accelerometer module | — | |
| Sensors | HC-SR04 ultrasonic distance sensor | — | |
| Sensors | RCWL-9610A ultrasonic sensor module | — | |
| Sensors | Infrared reflective sensor modules | 4 | |
| Sensors | Four-channel infrared avoidance controller | — | |
| Motors and mechanical components | N20 DC geared motors with encoders | 4 | Motor ratings, gear ratio, and encoder specifications pending verification |
| Motors and mechanical components | L298N dual H-bridge motor driver modules | More than 2 | |
| Motors and mechanical components | MG90S micro servo | — | |
| Motors and mechanical components | Existing two-wheel-drive robot chassis | — | |
| Motors and mechanical components | DC geared motors installed on the chassis | 2 | Without encoders |
| Motors and mechanical components | Drive wheels | 2 | |
| Motors and mechanical components | 3D printing capabilities | — | |
| Displays and input devices | I2C OLED display | — | Likely SSD1306. Controller pending verification. |
| Displays and input devices | SPI TFT display | — | 2.4 inch, 240 × 320, touchscreen and SD card slot |
| Displays and input devices | Character LCD | — | Likely HD44780-compatible 16 × 2 |
| Displays and input devices | Analog joystick with push button | — | |
| Displays and input devices | 4 × 4 matrix keypad | — | |
| Displays and input devices | CJMCU-2812-8 addressable RGB LED module | — | |
| Displays and input devices | Assorted discrete LEDs | — | |
| Communication | JY-MCU BT Board V1.04 Bluetooth UART module | — | Exact chipset pending verification |
| Communication | USB-UART converter | — | |
| Power and prototyping | Breadboard power supply modules | — | Reported 3.3 V / 5 V |
| Power and prototyping | Four-AA battery holder | — | |
| Power and prototyping | Li-Ion / LiPo batteries | — | |
| Power and prototyping | Breadboards | — | **The discolored breadboard is unsuitable for use until inspected.** |
| Power and prototyping | Jumper wires | — | |
| Power and prototyping | Resistors and capacitors | — | |
| Laboratory equipment | Digital multimeter | — | |
| Laboratory equipment | Logic analyzer | — | |
| Laboratory equipment | Laboratory power supply | — | |
| Laboratory equipment | Soldering iron | — | |

Electrical specifications and compatibility remain pending. Verify component markings, ratings, signal levels, and encoder characteristics before designing connections or powering a setup.
