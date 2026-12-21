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

struct USART_TypeDef
{
    uint32_t SR = 0, DR = 0, CR1 = 0, CR3 = 0;
};
constexpr uint32_t USART_SR_PE = 1U;
constexpr uint32_t USART_SR_FE = 1U << 1;
constexpr uint32_t USART_SR_NE = 1U << 2;
constexpr uint32_t USART_SR_ORE = 1U << 3;
constexpr uint32_t USART_SR_RXNE = 1U << 5;
constexpr uint32_t USART_SR_TXE = 1U << 7;
constexpr uint32_t USART_CR1_RXNEIE = 1U << 5;
constexpr uint32_t USART_CR1_TXEIE = 1U << 7;
constexpr uint32_t USART_CR3_EIE = 1U;
