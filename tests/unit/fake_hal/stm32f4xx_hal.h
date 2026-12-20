#pragma once
#include <stdint.h>

struct TIM_HandleTypeDef
{
    uint32_t arr = 4199;
    uint32_t compare[2] = {};
    int startStatus = 0;
    uint32_t counter = 0;
};
struct GPIO_TypeDef { uint16_t levels = 0; };
enum { HAL_OK = 0, GPIO_PIN_RESET = 0, GPIO_PIN_SET = 1 };
inline int HAL_TIM_PWM_Start(TIM_HandleTypeDef *timer, uint32_t)
{
    return timer->startStatus;
}
inline void HAL_GPIO_WritePin(GPIO_TypeDef *port, uint16_t pins, int level)
{
    if (level)
        port->levels |= pins;
    else
        port->levels &= ~pins;
}
#define __HAL_TIM_GET_AUTORELOAD(timer) ((timer)->arr)
#define __HAL_TIM_GET_COUNTER(timer) ((timer)->counter)
constexpr uint32_t TIM_CHANNEL_ALL = 0x3c;
inline int HAL_TIM_Encoder_Start(TIM_HandleTypeDef *timer, uint32_t channels)
{
    return channels == TIM_CHANNEL_ALL ? timer->startStatus : 1;
}
#define __HAL_TIM_SET_COMPARE(timer, channel, value) ((timer)->compare[channel] = (value))
