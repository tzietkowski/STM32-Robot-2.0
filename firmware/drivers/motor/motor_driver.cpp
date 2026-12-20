#include "motor_driver.hpp"

bool MotorDriver::init()
{
    stop();
    if (!ready_)
        ready_ = HAL_TIM_PWM_Start(&timer_, channel_) == HAL_OK;
    return ready_;
}

void MotorDriver::stop()
{
    __HAL_TIM_SET_COMPARE(&timer_, channel_, 0U);
    HAL_GPIO_WritePin(port_, in1_ | in2_, GPIO_PIN_RESET);
    activePin_ = 0;
}

bool MotorDriver::forward(int dutyPercent)
{
    if (dutyPercent < 0 || dutyPercent > 100)
    {
        stop();
        return false;
    }
    return drive(in1_, dutyPercent * 100);
}

bool MotorDriver::forwardBasisPoints(int duty)
{
    return drive(in1_, duty);
}

bool MotorDriver::backward(int dutyPercent)
{
    if (dutyPercent < 0 || dutyPercent > 100)
    {
        stop();
        return false;
    }
    return drive(in2_, dutyPercent * 100);
}

bool MotorDriver::drive(uint16_t activePin, int basisPoints)
{
    if (!ready_)
        return false;

    if (basisPoints == 0)
    {
        stop();
        return true;
    }

    // Reject a direct reversal. The caller must wait for the wheel to stop.
    if (basisPoints < 0 || basisPoints > 10000 ||
        (activePin_ != 0 && activePin_ != activePin))
    {
        stop();
        return false;
    }

    // TIM3 uses ARR = 4199, so 100% is represented by CCR = 4200.
    const uint32_t period = __HAL_TIM_GET_AUTORELOAD(&timer_) + 1U;
    const uint32_t compare = (period * static_cast<uint32_t>(basisPoints) + 5000U) / 10000U;
    HAL_GPIO_WritePin(port_, activePin, GPIO_PIN_SET);
    __HAL_TIM_SET_COMPARE(&timer_, channel_, compare);
    activePin_ = activePin;
    return true;
}
