#pragma once

#include "stm32f4xx_hal.h"

// One L298N bridge with both direction pins on the same GPIO port.
class MotorDriver
{
public:
    MotorDriver(TIM_HandleTypeDef &timer, uint32_t channel, GPIO_TypeDef *port,
                uint16_t in1, uint16_t in2)
        : timer_(timer), channel_(channel), port_(port), in1_(in1), in2_(in2) {}

    bool init();
    bool forward(int dutyPercent);
    bool forwardBasisPoints(int duty);
    bool backward(int dutyPercent);
    void stop();

private:
    bool drive(uint16_t activePin, int basisPoints);

    TIM_HandleTypeDef &timer_;
    const uint32_t channel_;
    GPIO_TypeDef *const port_;
    const uint16_t in1_;
    const uint16_t in2_;
    uint16_t activePin_ = 0;
    bool ready_ = false;
};
