# Robot hardware and control architecture

## Drivetrain

A 3D-printed two-wheel chassis carries two Yahboom TT 6 V motors with 1:45 gearboxes and Hall quadrature encoders. One L298N dual bridge drives both wheels. The NUCLEO-F411RE runs from USB and supplies 3.3 V to the encoders. The 2S LiPo feeds the motor bridge and its onboard logic regulator. See the [power and signal connections](DRIVE_WIRING.md).

## Control path

1. The PC sends wheel targets over the ST-LINK virtual COM port using USART2 at 115200 baud.
2. The STM32 reads the left encoder on TIM4 and the right encoder on TIM5. Firmware inverts the TIM5 count change so forward motion is positive on both sides.
3. Every 20 ms, each controller compares its target with the encoder rate and adjusts the PWM duty. TIM3 generates two 20 kHz outputs with independent compare values.
4. The L298N drives the motors. Disabling both channels lets the wheels coast.

In speed mode each wheel accepts zero or 48 to 250 RPM forward. A newly enabled wheel starts at 70% duty. The controller takes over when it detects motion. If feedback is missing, the startup duty falls to 60% at the first update after 60 ms and both outputs turn off at 160 ms. B1, STOP and a two-second communication timeout also disable both outputs. Software timeouts require the firmware to keep running.

## Verification

The [bench measurements](MOTOR_BRINGUP.md) used a current-limited 6 V supply and raised wheels. The encoder scale of 2340 counts per output revolution still needs independent verification. Loaded operation and battery-powered speed tracking remain open.

See the [source layout](PROJECT_STRUCTURE.md) and [terminal commands](DRIVE_WIRING.md).
