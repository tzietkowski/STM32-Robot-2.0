#pragma once
#include "stm32f4xx_hal.h"

class Encoder
{
public:
    enum class Polarity { Normal, Inverted };
    explicit Encoder(TIM_HandleTypeDef &timer, Polarity polarity = Polarity::Normal)
        : timer_(timer), polarity_(polarity) {}
    bool init();
    void update();
    void reset();
    int64_t getPosition() const { return position_; }

private:
    TIM_HandleTypeDef &timer_;
    const Polarity polarity_;
    uint32_t previous_ = 0;
    int64_t position_ = 0;
    int64_t modulus_ = 0;
};
