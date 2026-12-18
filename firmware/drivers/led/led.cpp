#include "led.hpp"

void Led::on()
{
    port->BSRR = (1U << pin);
}

void Led::off()
{
    port->BSRR = (1U << pin + 16);
}

void Led::toggle()
{
    port->ODR ^= (1U << pin);
}