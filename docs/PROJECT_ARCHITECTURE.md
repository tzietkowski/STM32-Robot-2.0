# Robot hardware and control architecture

## Drivetrain

A 3D-printed two-wheel chassis carries two Yahboom TT 6 V motors with 1:45 gearboxes and Hall quadrature encoders. One L298N dual bridge drives both wheels. The NUCLEO-F411RE runs from USB or regulated E5V and supplies 3.3 V to the encoders. The 2S LiPo feeds the motor bridge and its onboard logic regulator. See the [power and signal connections](DRIVE_WIRING.md).

## Control path

1. The PC sends wheel targets over Bluetooth SPP or the ST-LINK virtual COM port.
2. The STM32 reads the left encoder on TIM4 and the right encoder on TIM5. Firmware inverts the TIM5 count change so forward motion is positive on both sides.
3. Every 20 ms, each controller compares its target with the encoder rate and adjusts the PWM duty. TIM3 generates two 20 kHz outputs with independent compare values.
4. The L298N drives the motors. Disabling both channels lets the wheels coast.

In speed mode each wheel accepts zero or 48 to 250 RPM forward. A newly enabled wheel starts at 70% duty. The controller takes over when it detects motion. If feedback is missing, the startup duty falls to 60% at the first update after 60 ms and both outputs turn off at 160 ms. B1, STOP and a transport-specific communication timeout also disable both outputs. Software timeouts require the firmware to keep running.

## Verification

The [bench measurements](MOTOR_BRINGUP.md) used a current-limited 6 V supply and raised wheels. The encoder scale of 2340 counts per output revolution still needs independent verification. Loaded operation and battery-powered speed tracking remain open.

See the [source layout](PROJECT_STRUCTURE.md) and [terminal commands](DRIVE_WIRING.md).

## Bluetooth and USB control

USART2 uses ST-LINK at 115200 baud. USART6 uses [PA11 and PA12](DRIVE_WIRING.md#bluetooth-wiring) at 9600 baud, 8N1. CubeMX configures the pins, clocks and frame format. The application owns the interrupt vectors and enables both NVIC channels at priority 5 after initializing the drive. Keep the corresponding CubeMX NVIC options off to avoid duplicate handlers. Do not mix HAL UART transfers with the application IRQ handlers on these ports.

### Interrupt-driven serial I/O

Each [InterruptUart](../firmware/app/interrupt_uart.hpp) has two fixed-size queues. One slot per queue stays empty to distinguish full from empty. Each index has one writer. Lock-free atomic indices publish data between the interrupt and the main loop.

| Event | Producer | Consumer | Capacity |
| --- | --- | --- | --- |
| RXNE | USART interrupt reads DR and timestamps the byte | Main loop assembles a line of up to 23 printable characters | 63 bytes per port |
| TXE | Main loop queues a complete reply | USART interrupt writes DR and disables TXEIE after the last byte | 255 bytes per port |

The interrupt handlers do no command parsing, number formatting or motor control. Each loop services the encoders and control deadlines before processing at most one received byte per link. The requesting port receives the reply. TXE indicates room in DR, not the end of the last stop bit on the wire.

A receive error or RX overflow raises a fault for the main loop. A queued byte aged 100 ms or more is also rejected. The main loop aborts motion, discards pending input and resynchronizes the affected parser at a line ending. A partial input line expires after 500 ms. A reply that cannot fit is rejected as a whole and motion is aborted.

Both links share one MotorTerminal. While moving, the controlling port owns the drive. PING, STATUS, ENC and DIAG work on either port without extending the deadline. STOP or B1 disarms both motors. A conflicting motion command, UART receive error, invalid frame or full transmit queue also disarms both outputs.

The manual PWM timeout is per wheel. Speed mode accepts KEEP and SET only while active. Valid speed commands renew the deadline. USB uses 2000 ms and Bluetooth uses 500 ms. The Windows Bluetooth client sends KEEP and DIAG in sequence, then waits about 80 ms. The four-pin module has no verified disconnect indication. Silence is timed from the last accepted control frame. Outputs coast when disabled. This software timeout cannot protect against a halted MCU or account for buffered frames in transit. Link loss was verified with wheels raised. See the [wireless results](../README.md#wireless-test-results).
