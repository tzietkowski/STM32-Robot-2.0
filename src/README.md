# Portable application logic

Place learner-written control code here. Add each module as a CMake library in the root build and link it through the `robot_logic` interface target. Keep the public API independent of STM32 HAL headers. Firmware binds this API to hardware in the target application. Host tests use the same source through the same library target.

Day 05B starts with specifying the behavior of the motor API and writing tests. The course learner supplies the implementation.
