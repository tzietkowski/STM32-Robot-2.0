# Project requirements

## Confirmed

- Follow an intensive 30-day Embedded C/C++ course and begin applying for Junior Embedded Developer positions after Day 30.
- Introduce Embedded C and Embedded C++ from Day 01. Assume beginner-level C, basic C++ through Arduino, and basic electronics skills sufficient to connect modules using schematics.
- Build on prior experience with Python, PHP, Arduino, ESP32, industrial automation, robotics, and test automation.
- Develop natively on Windows with VS Code, retain the STM32CubeIDE project and configure STM32 devices with STM32CubeMX.
- Develop a computer-controlled mobile robot with encoder-equipped DC motors.
- Prepare a public GitHub portfolio project. Obtain approval before publication.
- Teach and communicate in Polish. Write source code, comments, commits, and technical documentation in English.
- Use AI for hints, explanations, diagnostics, and review. The learner writes the exercise solutions.

## Proposed language baselines

- C17 and C++17. Both modes passed ARM compilation checks during the environment audit.

## Proposed robot MVP

- Two DC motors with quadrature encoders for differential drive.
- Closed-loop motor speed control.
- Computer-based control and telemetry.
- Obstacle detection.
- Communication timeout and safe motor stop.
- Unit and integration tests.
- Reproducible build and documentation.

## Open questions

- Which available hardware meets the electrical, mechanical, and debugging requirements?
- Which UART protocol, and desktop controls will the robot need?
- What behavior, operating limits, and acceptance tests should the robot meet?
- Which firmware structure fits the requirements, and does it justify FreeRTOS after the bare-metal assessments?
- Which [target features](PROJECT_ARCHITECTURE.md) belong in the first demonstration?
