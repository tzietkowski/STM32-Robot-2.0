# Robot serial protocol

The [Python terminal](../desktop/motor_terminal.py) sends one ASCII request, then reads one reply on the same port. Use the outgoing Bluetooth Classic SPP port or the ST-LINK virtual COM port. See [wiring and setup](DRIVE_WIRING.md).

## Bytes and lines

| Path | STM32 pins | UART rate | Control deadline |
| --- | --- | --- | --- |
| Bluetooth module to USART6 | PA11 TX, PA12 RX | 9600 baud | 500 ms |
| ST-LINK to USART2 | PA2 TX, PA3 RX | 115200 baud | 2000 ms |

Both UARTs use 8N1 with no hardware flow control. The idle line is high. Each byte takes one low start bit, eight data bits least significant first, and one high stop bit. At 9600 baud this takes about 1.042 ms per byte. Bluetooth and Windows can add latency. A serial read may contain part of a line or several lines.

Use uppercase keywords, single ASCII spaces and unsigned decimal arguments. Send at most 23 printable characters before the terminator. Python sends LF (0x0A). Firmware accepts CR (0x0D), LF or CRLF and ignores empty lines during normal parsing. Replies end with CRLF. Escapes below denote bytes. Do not send literal backslashes. There is no application checksum, sequence number or length field.

```text
PC   -> STM32   RPM 48 48\n
Hex             52 50 4D 20 34 38 20 34 38 0A
STM32 -> PC     OK RPM 48 48\r\n
Hex             4F 4B 20 52 50 4D 20 34 38 20 34 38 0D 0A
```

The request takes 100 UART bits, about 10.42 ms at 9600 baud. The response acknowledges command acceptance. Read STATUS or DIAG to check actual speed.

## Requests and replies

| Request | Successful reply or example | Effect |
| --- | --- | --- |
| PING | OK PING | Check the round trip |
| STOP | OK STOP | Disable both outputs and cancel speed mode |
| LEFT 70 | OK LEFT 70 | Manual left PWM, 0 to 100 percent |
| RIGHT 70 | OK RIGHT 70 | Manual right PWM, 0 to 100 percent |
| FORWARD 70 | OK FORWARD 70 | Set both manual PWM outputs |
| RPM 48 48 | OK RPM 48 48 | Start or update forward speed control, left then right |
| SET 80 60 | OK SET 80 60 | Update an active speed controller only |
| KEEP | OK KEEP | Renew active speed control without changing targets |
| STATUS | OK STATUS RPM LEFT=45 RIGHT=47 | Measured speeds while regulating |
| STATUS | OK STATUS PI_OFF | Speed control is inactive. Manual PWM may still be active |
| ENC | OK ENC LEFT=7406 RIGHT=7458 | Signed cumulative encoder counts |
| ENC RESET | OK ENC LEFT=0 RIGHT=0 | Reset software origins. Use only at rest |
| DIAG | OK DIAG followed by nine integers | Read the controller snapshot |

Each speed argument is either 0 (disable that wheel) or 48 to 250 RPM inclusive. Two zeros disarm both channels. Send STOP before switching between manual PWM and speed control. ENC RESET during speed control is rejected. Manual PWM can remain active during ENC RESET.

The interactive client normalizes case and spacing. During speed hold it translates a new RPM pair into SET and sends KEEP and DIAG automatically. ENC STREAM and QUIT are local client actions. The firmware does not accept those strings.

## Diagnostic fields

This sample comes from the [wireless trial](measurements/wireless-48rpm.csv).

```text
OK DIAG 173038 20005 4200 48 45 2591 48 47 2567
```

| Position after DIAG | Value | Meaning |
| --- | ---: | --- |
| 1 | 173038 | HAL tick in ms, printed as signed 32-bit |
| 2 | 20005 | Last control interval in microseconds |
| 3 | 4200 | TIM3 period in counts, ARR + 1 |
| 4 | 48 | Left target RPM |
| 5 | 45 | Left measured RPM |
| 6 | 2591 | Left compare register CCR1 |
| 7 | 48 | Right target RPM |
| 8 | 47 | Right measured RPM |
| 9 | 2567 | Right compare register CCR2 |

Duty in percent equals 100 times CCR divided by the period. The sample gives 61.69% left and 61.12% right. The client computes speed error as target minus measured. Speed fields represent the last controller update. After STOP verify physical rest by observing stable ENC counts over time.

## Timing, ownership and recovery

- Only the active control port can renew motion. Both links can query PING, STATUS, ENC and DIAG or issue STOP. Queries do not refresh the motion deadline.
- In speed mode send KEEP well inside the deadline. The Bluetooth terminal waits about 80 ms after the KEEP and DIAG transactions before repeating. The actual interval includes both round trips. Valid RPM and SET commands also refresh the deadline.
- Manual PWM expires independently for each wheel. KEEP only applies to speed mode. On timeout the bridge outputs are disabled and the wheels coast. Timeout is measured from the last accepted control message, not from radio disconnection.
- A rejected command normally returns ERR STOPPED and disarms both motors. A UART fault, overflow or expired command can also stop motion without an immediate response. A partial line expires after 500 ms without another byte. Queued bytes aged 100 ms or more are rejected.
- After an incomplete reply, stop sending motion commands. Use B1 or remove motor power if needed. Reestablish framing with a line ending, send STOP and verify zero PWM with DIAG. Do not replay a previous start automatically.

See [interrupt handling](PROJECT_ARCHITECTURE.md), [command parsing](../firmware/app/motor_terminal.hpp) and [reply formatting](../firmware/app/app.cpp).
