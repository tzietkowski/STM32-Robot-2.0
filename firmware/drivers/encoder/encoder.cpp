#include "encoder.hpp"

bool Encoder::init()
{
    modulus_ = static_cast<int64_t>(__HAL_TIM_GET_AUTORELOAD(&timer_)) + 1;
    if (HAL_TIM_Encoder_Start(&timer_, TIM_CHANNEL_ALL) != HAL_OK)
        return false;
    reset();
    return true;
}

void Encoder::reset()
{
    previous_ = __HAL_TIM_GET_COUNTER(&timer_);
    position_ = 0;
}

void Encoder::update()
{
    // Sample before travel reaches half a counter range in either direction.
    const uint32_t current = __HAL_TIM_GET_COUNTER(&timer_);
    int64_t delta = static_cast<int64_t>(current) - previous_;
    previous_ = current;
    if (delta > modulus_ / 2)
        delta -= modulus_;
    else if (delta < -modulus_ / 2)
        delta += modulus_;
    position_ += (polarity_ == Polarity::Inverted ? -delta : delta);
}
