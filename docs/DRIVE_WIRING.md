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

- LEFT n, RIGHT n, FORWARD n command forward PWM in percent (0..100). On USB each channel expires after two seconds without a new command for that channel. STOP or B1 stops both.
- ENC returns signed cumulative counts from TIM4 and TIM5. ENC does not change the timeout. Use ENC RESET only at rest to zero both software origins without changing timer counters. During speed control the firmware rejects ENC RESET and stops both outputs.
- ENC STREAM polls ENC from the Windows client at about 10 Hz. Any key exits and sends STOP. The client cannot accept other commands while streaming.
- Test first with the bridge disconnected and encoder power verified. Use STOP, ENC RESET and ENC STREAM. If mechanically safe, turn one marked output shaft one revolution in each direction and compare counts against A/B traces. Repeat for the other wheel. Do not force a gearbox. Confirm counts per revolution before computing RPM.
- Polling assumes movement below half the hardware range between updates. A debugger halt suspends software timeouts. Disconnect motor power before debugging or flashing.

References: [UM1724 table 29](https://www.st.com/resource/en/user_manual/dm00105823.pdf#page=59), [MCU pin definitions](https://www.st.com/resource/en/datasheet/stm32f411re.pdf), [L298 electrical limits](https://www.st.com/resource/en/datasheet/l298.pdf).

## Forward PID speed hold

Use the updated Windows terminal and matching firmware. From idle enter RPM 100 0 for the left wheel, RPM 0 100 for the right or RPM 100 100 for both. Zero disables a channel. Each nonzero target must be 48..250 RPM inclusive. The provisional scale is 2340 counts/rev. Each newly enabled wheel starts at 70% until a sample contains at least three forward counts. If the controller still sees fewer than three forward counts per sample at the first update at or after 60 ms, it reduces duty to 60%. At 160 ms without credible motion it disables both wheels. Changing a moving target does not repeat the kick. The PID floor drops from 60% to 59% after 200 ms at or above 20 RPM. The maximum is 85%. Targets close to these limits may be unreachable under load.

The USB terminal displays feedback and sends KEEP with a 250 ms pause between polls. Type another RPM pair and press Enter to change targets. The client sends SET only while armed. Esc, empty Enter, STOP followed by Enter or B1 disarms both motors. The wheels coast. No active braking or reverse. The control deadline is 2 s over USB or 500 ms over Bluetooth. A raw RPM command alone therefore gives a short trial. STATUS reads feedback without refreshing the deadline. The legacy PI_OFF reply means speed mode is inactive.

Verify each wheel separately on the current-limited bench before combined operation. Keep the wheels raised and make the power disconnect accessible. Validate the encoder scale, dropout handling, speed tracking and transients before loaded operation.

The Windows client decodes DIAG into measured and target RPM, signed speed error (target minus measurement), duty and control interval. Duty comes from the timer compare register.

## Bluetooth wiring

The diagram and USB power path above describe the original drive bench. For the first test keep USB power on the NUCLEO and power the module separately with a common ground. The IOC now assigns PA11 and PA12 to USART6 at 9600 baud. The radio link was verified with the paired linvor module on the bench. Leave the motor supply disconnected during communication tests.

| JY-MCU BT_BOARD V1.04 | NUCLEO-F411RE or supply |
| --- | --- |
| RXD | PA11, CN10-14, USART6_TX, AF8 |
| TXD | PA12, CN10-12, USART6_RX, AF8 |
| GND | Common ground with NUCLEO, MB102 and driver |
| VCC | Regulated 5 V from MB102 only after verifying the carrier input rating |

Leave STATE and KEY disconnected for the initial UART test. The reported board has four fitted pins and no button. STATE and KEY are labels only for this test. The board marking alone does not establish the radio model, regulator or pin order. Confirm the carrier accepts 5 V and uses 3.3 V UART logic before wiring. Do not feed 5 V into RXD. Identify pins by their labels.

PC6 and PC7 must stay on TIM3 CH1 and CH2 (AF2). Connecting the module TXD to PC7 would join two outputs. PA11 and PA12 can also serve USB FS on the target MCU. Leave USB FS disabled. The on-board ST-LINK USB serial path uses PA2 and PA3 on USART2.

### External board power

With all power disconnected, check the board revision and jumper markings. For MB1136 external power, JP5 bridges pins 2 and 3 and JP1 is open. Feed regulated 5 V to CN7-6 (E5V), never raw 2S battery voltage. The specified E5V input range is 4.75 to 5.25 V and the input current limit is 500 mA. Verify polarity, common ground and the regulator output under the combined load. Keep the L298N +5V terminal isolated. Route motor current directly back to the battery.

If using ST-LINK USB with E5V, apply external power first, verify LD3, then connect USB. With USB unplugged the ST-LINK virtual COM port is unavailable. The current system clock uses HSI and PLL, so it does not require the ST-LINK clock output.

References include [STM32F411 pin functions](https://www.st.com/resource/en/datasheet/stm32f411re.pdf#page=45), [UM1724 power sequence](https://www.st.com/resource/en/user_manual/um1724-.pdf#page=22) and [UM1724 Table 29](https://www.st.com/resource/en/user_manual/um1724-.pdf#page=59).

### Windows Bluetooth terminal

Pair the module in Windows Bluetooth settings and identify its outgoing Bluetooth Classic serial port. Use the actual outgoing port in place of COM6. Close other serial tools on that port. Keep motor power disconnected during the first check.

~~~powershell
.\.venv\Scripts\python.exe desktop\motor_terminal.py
.\.venv\Scripts\python.exe desktop\motor_terminal.py COM6 --bt --check
.\.venv\Scripts\python.exe desktop\motor_terminal.py COM6 --bt
~~~

The check requires STOP, PING, inactive STATUS, encoder counts and zero target and PWM values from DIAG. The Bluetooth terminal runs the same check on startup. A local echo is insufficient. Opening either terminal sends STOP, so connect before starting motion.

With both wheels secured off the ground and the link verified, use RPM 48 48 for a supervised trial. Esc, empty Enter or B1 stops the drive. Verify timeout by interrupting the radio link with wheels raised. Manual PWM commands last at most 500 ms per wheel over Bluetooth. Speed mode sends KEEP until stopped. Never leave the terminal controlling a moving robot unattended.

### Interrupt regression check

Disconnect motor power and close other serial clients. Supply the actual ST-LINK and outgoing Bluetooth ports in that order. The script sends STOP, diagnostics, fragmented commands, short bursts and an intentionally oversized frame. It never requests motion.

~~~powershell
.\.venv\Scripts\python.exe desktop\check_dual_uart.py COM5 COM6
~~~

Both links recovered after the oversized frame. The concurrent run returned 500 valid USB replies and 60 Bluetooth replies. Both final diagnostics showed zero PWM. On the interrupt build, both raised wheels ran at a 48 RPM target with a current-limited 6 V supply. Bluetooth STOP disabled PWM. Closing the outgoing Bluetooth port without STOP also disabled PWM. USB polling placed the cutoff 478 to 550 ms after the final KEEP, consistent with the 500 ms deadline. Both encoders settled and reconnecting did not restart either wheel. This test did not measure radio range or stopping distance on the floor.
