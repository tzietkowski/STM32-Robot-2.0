#pragma once

#include "motor_driver.hpp"
#include "encoder.hpp"
#include "pid_controller.hpp"
#include <charconv>
#include <cstring>

class MotorTerminal
{
public:
    MotorTerminal(MotorDriver &left, MotorDriver &right, Encoder &leftEnc, Encoder &rightEnc)
        : motors_{&left, &right}, encoders_{&leftEnc, &rightEnc} {}

    int measuredRpm(unsigned i) const { return rpm_[i]; }
    unsigned targetRpm(unsigned i) const { return targets_[i]; }
    uint32_t sampleUs() const { return sampleUs_; }
    bool regulating() const { return closedLoop_; }

    bool update(uint32_t now, bool pressed, uint32_t subTickUs = 0)
    {
        subTickUs_ = subTickUs;
        if (pressed || (length_ && now - lastByte_ >= 500U))
            abort();
        if (closedLoop_)
        {
            if (now - lastKeepAliveMs_ >= commandTimeoutMs || !regulate(now))
                abort();
            return closedLoop_;
        }
        for (unsigned i = 0; i < 2; ++i)
        {
            if (running_[i] && now - started_[i] >= commandTimeoutMs)
            {
                motors_[i]->stop();
                running_[i] = false;
            }
        }
        return running_[0] || running_[1];
    }

    void abort()
    {
        closedLoop_ = false;
        for (unsigned i = 0; i < 2; ++i)
        {
            motors_[i]->stop();
            targets_[i] = 0;
            rpm_[i] = 0;
            running_[i] = false;
        }
        if (length_)
            discard_ = true;
        length_ = 0;
    }

    void receiveError()
    {
        abort();
        discard_ = true;
    }

    // One command per line. Discard damaged frames through the next delimiter.
    const char *feed(char c, uint32_t now, bool pressed)
    {
        if (c == '\r' || c == '\n')
        {
            if (discard_)
            {
                discard_ = false;
                return "ERR STOPPED";
            }
            if (!length_)
                return nullptr;
            line_[length_] = '\0';
            length_ = 0;
            if (!pressed && execute(now))
                return line_;
            abort();
            return "ERR STOPPED";
        }
        if (pressed || c < ' ' || c > '~' || length_ >= sizeof(line_) - 1)
            receiveError();
        if (!discard_)
        {
            line_[length_++] = c;
            lastByte_ = now;
        }
        return nullptr;
    }

private:
    MotorDriver *motors_[2];
    Encoder *encoders_[2];
    PIDController control_[2]{PIDController(PIDController::Wheel::Left),
                             PIDController(PIDController::Wheel::Right)};
    static constexpr uint32_t commandTimeoutMs = 2000U;
    static constexpr uint32_t feedbackTimeoutMs = 160U;
    static constexpr uint32_t controlPeriodUs = 20000U;
    uint32_t lastKeepAliveMs_ = 0;
    bool closedLoop_ = false;
    unsigned targets_[2]{};
    int rpm_[2]{};
    int64_t previous_[2]{};
    bool starting_[2]{};
    uint32_t lastMotion_[2]{};
    uint32_t subTickUs_ = 0;
    uint32_t sampledAtUs_ = 0;
    uint32_t sampleUs_ = 0;
    bool running_[2]{};
    uint32_t started_[2]{};
    char line_[24]{};
    unsigned length_ = 0;
    bool discard_ = false;
    uint32_t lastByte_ = 0;

    bool readTargets(unsigned *requested) const
    {
        // Both "RPM " and "SET " have a four-character prefix.
        const char *end = line_ + std::strlen(line_);
        const auto first = std::from_chars(line_ + 4, end, requested[0]);
        if (first.ec != std::errc{} || first.ptr == end || *first.ptr != ' ')
            return false;
        const auto second = std::from_chars(first.ptr + 1, end, requested[1]);
        if (second.ec != std::errc{} || second.ptr != end ||
            !PIDController::validRpm(requested[0]) || !PIDController::validRpm(requested[1]))
            return false;
        return true;
    }

    bool startSpeed(uint32_t now)
    {
        if (running_[0] || running_[1])
            return false;
        unsigned requested[2]{};
        if (!readTargets(requested))
            return false;
        if (!requested[0] && !requested[1])
        {
            abort();
            return true;
        }
        for (unsigned i = 0; i < 2; ++i)
        {
            const bool continuing = closedLoop_ && targets_[i] && requested[i];
            targets_[i] = requested[i];
            if (continuing)
                continue;
            control_[i].reset();
            previous_[i] = encoders_[i]->getPosition();
            starting_[i] = targets_[i] != 0;
            lastMotion_[i] = now;
            rpm_[i] = 0;
            if (targets_[i] == 0)
                motors_[i]->stop();
            else if (!motors_[i]->forward(70))
                return false;
        }
        if (!closedLoop_)
        {
            sampledAtUs_ = now * 1000U + subTickUs_;
            sampleUs_ = 0;
        }
        lastKeepAliveMs_ = now;
        closedLoop_ = true;
        return true;
    }

    bool regulate(uint32_t now)
    {
        const uint32_t nowUs = now * 1000U + subTickUs_;
        const uint32_t us = nowUs - sampledAtUs_;
        if (us < controlPeriodUs)
            return true;
        if (us > 2 * controlPeriodUs)
            return false;
        sampledAtUs_ = nowUs;
        sampleUs_ = us;
        return regulateWheel(0, now) && regulateWheel(1, now);
    }

    bool regulateWheel(unsigned wheel, uint32_t now)
    {
        const int64_t position = encoders_[wheel]->getPosition();
        const int64_t delta = position - previous_[wheel];
        previous_[wheel] = position;

        const float countsPerSecond = static_cast<float>(delta) * 1000000.0f / sampleUs_;
        const float speed = countsPerSecond / PIDController::countsPerRpm;
        if (speed < 0)
            rpm_[wheel] = static_cast<int>(speed - 0.5f);
        else
            rpm_[wheel] = static_cast<int>(speed + 0.5f);

        if (targets_[wheel] == 0)
            return true;
        if (delta < 0 || now - lastMotion_[wheel] >= feedbackTimeoutMs)
            return false;

        // Hand off to PID on the first credible sample. Limit the kick to 60 ms.
        if (starting_[wheel] && (delta >= 3 || now - lastMotion_[wheel] >= 60U))
        {
            starting_[wheel] = false;
            if (delta < 3)
                return motors_[wheel]->forward(60);
        }
        if (delta < 3)
            return true;

        lastMotion_[wheel] = now;
        const float seconds = sampleUs_ * 0.000001f;
        const int duty = control_[wheel].step(targets_[wheel], countsPerSecond, seconds);
        return motors_[wheel]->forwardBasisPoints(duty);
    }

    bool execute(uint32_t now)
    {
        if (std::strcmp(line_, "ENC") == 0 || std::strcmp(line_, "STATUS") == 0 ||
            std::strcmp(line_, "DIAG") == 0)
            return true;
        if (std::strcmp(line_, "STOP") == 0)
        {
            abort();
            return true;
        }
        if (std::strcmp(line_, "KEEP") == 0 && closedLoop_)
        {
            lastKeepAliveMs_ = now;
            return true;
        }
        if (std::strncmp(line_, "RPM ", 4) == 0 ||
            (closedLoop_ && std::strncmp(line_, "SET ", 4) == 0))
            return startSpeed(now);
        if (closedLoop_)
            return false;
        if (std::strcmp(line_, "ENC RESET") == 0)
            return true;
        return runManualCommand(now);
    }

    bool runManualCommand(uint32_t now)
    {
        const char *digits = std::strchr(line_, ' ');
        if (digits == nullptr)
            return false;
        ++digits;
        if (*digits == '\0')
            return false;

        unsigned duty = 0;
        const char *end = line_ + std::strlen(line_);
        const auto result = std::from_chars(digits, end, duty);
        if (result.ec != std::errc{} || result.ptr != end || duty > 100)
            return false;

        if (std::strncmp(line_, "LEFT ", 5) == 0)
            return runWheel(0, duty, now);
        if (std::strncmp(line_, "RIGHT ", 6) == 0)
            return runWheel(1, duty, now);
        if (std::strncmp(line_, "FORWARD ", 8) == 0)
            return runWheel(0, duty, now) && runWheel(1, duty, now);
        return false;
    }

    bool runWheel(unsigned wheel, unsigned duty, uint32_t now)
    {
        if (!motors_[wheel]->forward(duty))
            return false;
        running_[wheel] = duty != 0;
        started_[wheel] = now;
        return true;
    }
};
