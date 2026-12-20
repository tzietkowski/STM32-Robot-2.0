# Project architecture

## Current working tree

CubeMX initializes GPIO, USART2 and TIM3/4/5. main.c calls App_Init and App_Loop through a C interface. The C++ terminal handles manual PWM, forward wheel speed targets and B1 stop. Each wheel has a PID controller. TIM3 drives the bridge and TIM4/5 read encoders. The earlier C motor model remains a separate exercise.

See [bench results](MOTOR_BRINGUP.md) and [source layout](PROJECT_STRUCTURE.md). Odometry and ROS 2 remain future work.
