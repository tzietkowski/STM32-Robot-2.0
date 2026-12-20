#pragma once

#include "stm32f4xx.h"

class Led
{
private:
    const uint8_t pin;
    GPIO_TypeDef *const port;

public:
    Led(GPIO_TypeDef *portAddress, uint8_t pinNumber) : pin(pinNumber), port(portAddress)
    {
    }

    void on();
    void off();
    void toggle();
};