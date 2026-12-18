#include "app.h"
#include "led.hpp"

static Led greenLed(GPIOA, 5);

void App_Init(void)
{
    greenLed.off(); // Zgaszenie
}

void App_Loop(void)
{
    static bool previousState = true;
    bool currentState = (GPIOC->IDR & (1U << 13)) != 0;

    if (previousState && !currentState)
    {
        greenLed.toggle();
    }

    previousState = currentState;
}