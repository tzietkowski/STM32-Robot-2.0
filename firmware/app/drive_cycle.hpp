#pragma once

#include "motor_driver.hpp"

// One button press starts a cycle. Another press cancels it, including during pause.
class DriveCycle
{
public:
    DriveCycle(MotorDriver &left, MotorDriver &right, int duty)
        : left_(left), right_(right), duty_(duty) {}

    bool update(uint32_t now, bool pressed)
    {
        if (pressed != previousPressed_)
        {
            previousPressed_ = pressed;
            changedAt_ = now;
        }
        bool clicked = false;
        if (now - changedAt_ >= debounceMs)
        {
            clicked = pressed && armed_;
            armed_ = !pressed;
        }

        if (clicked)
        {
            if (phase_ == Phase::Idle)
                start(Phase::Forward, now);
            else
                stop(Phase::Idle, now);
        }
        else if (now - phaseStart_ >= phaseMs)
        {
            switch (phase_)
            {
            case Phase::Forward:
                stop(Phase::Pause, now);
                break;
            case Phase::Pause:
                start(Phase::Reverse, now);
                break;
            case Phase::Reverse:
                stop(Phase::Idle, now);
                break;
            case Phase::Idle:
                break;
            }
        }
        return phase_ == Phase::Forward || phase_ == Phase::Reverse;
    }

private:
    enum class Phase { Idle, Forward, Pause, Reverse };
    static constexpr uint32_t debounceMs = 20U;
    static constexpr uint32_t phaseMs = 2000U;
    MotorDriver &left_;
    MotorDriver &right_;
    const int duty_;
    Phase phase_ = Phase::Idle;
    uint32_t phaseStart_ = 0;
    uint32_t changedAt_ = 0;
    bool previousPressed_ = true;
    bool armed_ = false;

    void stop(Phase next, uint32_t now)
    {
        left_.stop();
        right_.stop();
        phase_ = next;
        phaseStart_ = now;
    }

    void start(Phase next, uint32_t now)
    {
        const bool ok = next == Phase::Forward
            ? left_.forward(duty_) && right_.forward(duty_)
            : left_.backward(duty_) && right_.backward(duty_);
        if (!ok)
        {
            stop(Phase::Idle, now);
            return;
        }
        phase_ = next;
        phaseStart_ = now;
    }
};
