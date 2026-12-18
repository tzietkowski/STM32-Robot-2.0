# Project architecture

## Current working tree

CubeMX owns the Day 01 STM32CubeIDE project. After HAL, GPIO and USART2 initialization, main.c calls App_Init and repeatedly calls App_Loop through a C interface to firmware/app/app.cpp. The loop polls PC13 and toggles PA5 via the C++ Led driver on a falling edge. Board behavior remains unverified.

The CMake robot_logic interface supplies src/motor/motor.c to host tests and firmware. It models speed commands (0..255) and direction. STOP clears speed. The firmware loop does not drive motors. The IOC has no encoder or PWM timer configured. See [source layout](PROJECT_STRUCTURE.md).

## Target agreed with the learner

Python desktop commands over UART supply wheel targets. Each wheel needs its own speed PID using RPM derived from sampled timer Encoder Mode counts. Hardware PWM and direction GPIO drive the L298N. Wheel displacements feed odometry. Return telemetry over UART. ROS 2 integration is a later goal.

Timer assignments, pin mapping, sample period, saturation, safe stop, power, protocol and scheduling remain open. Check the [bench status](HARDWARE_INVENTORY.md) before design work.
