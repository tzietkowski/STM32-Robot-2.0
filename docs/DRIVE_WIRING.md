# NUCLEO-F411RE drive bench wiring and terminal

Disconnect all sources before wiring. Identify terminals by their labels and measured function. Cable colors and encoder connector order are unknown. Verify A/B levels and the 3V3 current budget before connecting. PA0 is not 5 V tolerant. The timer inputs have no internal pulls. If outputs are open collector without onboard pull-ups, add external pull-ups to 3V3.

## Signal wiring

| Morpho pin | MCU | Destination |
| --- | --- | --- |
| CN10-4 | PC6 TIM3_CH1 | L298N ENA, jumper removed |
| CN10-2 | PC8 | IN1 |
| CN10-1 | PC9 | IN2 |
| CN10-19 | PC7 TIM3_CH2 | L298N ENB, jumper removed |
| CN7-1 | PC10 | IN3 |
| CN7-2 | PC11 | IN4 |
| CN10-17 | PB6 TIM4_CH1 | Left encoder A |
| CN7-21 | PB7 TIM4_CH2 | Left encoder B |
| CN7-28 | PA0 TIM5_CH1 | Right encoder A |
| CN7-30 | PA1 TIM5_CH2 | Right encoder B |
| CN7-16 | 3V3 | Both encoder VCC inputs |
| CN7-19, CN7-20 | GND | Left and right encoder ground |
| CN10-20 | GND | Bridge logic ground |

## Power and motor wiring

    PC USB -> ST-LINK USB -> NUCLEO
    2S LiPo positive (7.4 V nominal) -> L298N VS (+12V terminal)
    2S LiPo negative ----------------> L298N GND (direct return)
    NUCLEO GND (CN10-20) ------------> L298N GND (common reference)
    Onboard regulator (5V-EN fitted) -> L298N logic
    L298N +5V terminal --------------> Leave unconnected
    OUT1 / OUT2 -----------------------> Left motor M1 / M2
    OUT3 / OUT4 -----------------------> Right motor M1 / M2

The LiPo feeds the [onboard regulator](https://docs.sunfounder.com/projects/sf-components/en/latest/component_l298n_module.html) through VS. Keep 5V-EN fitted and remove the separate ENA and ENB jumpers. Never apply battery voltage to the +5V terminal. The earlier unloaded logic voltage reading was 4.98 V. The 6 V bench measurements are separate from this battery setup. Keep motor return current out of NUCLEO wiring. Check supply and driver current limits against motor ratings. Use pull-downs on ENA and ENB if the module does not hold them low during MCU reset. Check actual wheel direction individually with wheels clear. Swap the affected motor pair only with power off if needed.

## Terminal

Run `.\.venv\Scripts\python.exe desktop\motor_terminal.py COM5` on Windows. Omit COM5 to list ports. Close other serial clients first. Use 115200 8N1 with one ASCII command per line.

- LEFT n, RIGHT n, FORWARD n command forward PWM in percent (0..100). Each channel expires after two seconds without a new command for that channel. STOP or B1 stops both.
- ENC returns signed cumulative counts from TIM4 and TIM5. ENC does not change the timeout. Use ENC RESET only at rest to zero both software origins without changing timer counters. During speed control the firmware rejects ENC RESET and stops both outputs.
- ENC STREAM polls ENC from the Windows client at about 10 Hz. Any key exits and sends STOP. The client cannot accept other commands while streaming.
- Test first with the bridge disconnected and encoder power verified. Use STOP, ENC RESET and ENC STREAM. If mechanically safe, turn one marked output shaft one revolution in each direction and compare counts against A/B traces. Repeat for the other wheel. Do not force a gearbox. Confirm counts per revolution before computing RPM.
- Polling assumes movement below half the hardware range between updates. A debugger halt suspends software timeouts. Disconnect motor power before debugging or flashing.

References: [UM1724 table 29](https://www.st.com/resource/en/user_manual/dm00105823.pdf#page=59), [MCU pin definitions](https://www.st.com/resource/en/datasheet/stm32f411re.pdf), [L298 electrical limits](https://www.st.com/resource/en/datasheet/l298.pdf).

## Forward PID speed hold

Use the updated Windows terminal and matching firmware. From idle enter RPM 100 0 for the left wheel, RPM 0 100 for the right or RPM 100 100 for both. Zero disables a channel. Each nonzero target must be 48..250 RPM inclusive. The provisional scale is 2340 counts/rev. Each newly enabled wheel starts at 70% until a sample contains at least three forward counts. If the controller still sees fewer than three forward counts per sample at the first update at or after 60 ms, it reduces duty to 60%. At 160 ms without credible motion it disables both wheels. Changing a moving target does not repeat the kick. The PID floor drops from 60% to 59% after 200 ms at or above 20 RPM. The maximum is 85%. Targets close to these limits may be unreachable under load.

The terminal displays feedback and sends KEEP every 250 ms. Type another RPM pair and press Enter to change targets. The client sends SET only while armed. Esc, empty Enter, STOP followed by Enter or B1 disarms both motors. The wheels coast. No active braking or reverse. Missing KEEP for two seconds disarms the controller. A raw RPM command alone therefore gives a short trial. STATUS reads feedback without refreshing the deadline. The legacy PI_OFF reply means speed mode is inactive.

Verify each wheel separately on the current-limited bench before combined operation. Keep the wheels raised and make the power disconnect accessible. Validate the encoder scale, dropout handling, speed tracking and transients before loaded operation.

The Windows client decodes DIAG into measured and target RPM, signed speed error (target minus measurement), duty and control interval. Duty comes from the timer compare register.
