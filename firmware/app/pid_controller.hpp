#pragma once

#include <algorithm>
#include <cstdint>

// Forward, wheels raised, 6 V bench. Rates are counts/s and duty is in percent.
class PIDController
{
public:
    enum class Wheel { Left, Right };
    explicit PIDController(Wheel wheel) : map_(wheel == Wheel::Left ? left_ : right_) {}

    static constexpr unsigned minRpm = 48;
    static constexpr unsigned maxRpm = 250;

    static bool validRpm(unsigned rpm)
    {
        // Zero stops this wheel. Reject targets outside the tested range.
        return rpm == 0 || (rpm >= minRpm && rpm <= maxRpm);
    }

    static constexpr float countsPerRpm = 2340.f / 60.f;

    void reset()
    {
        integral_ = 0;
        reference_ = map_.rate[0];
        previousRate_ = 0;
        derivative_ = 0;
        first_ = true;
        motionTime_ = 0;
    }

    // Output is in hundredths of one percent. For example, 5927 means 59.27%.
    int step(unsigned targetRpm, float measuredRate, float seconds)
    {
        if (targetRpm == 0 || !validRpm(targetRpm) || seconds <= 0.0f)
            return 0;

        const float minimumDuty = updateDutyFloor(measuredRate, seconds);
        const bool ramping = rampReference(targetRpm, seconds);
        const float feed = feedForward(reference_);
        const float error = reference_ - measuredRate;

        // Gain pairs were estimated at 62.5%, 67.5%, 72.5%, 77.5% and 82.5%.
        const float kp = gainAtDuty(map_.kp, feed);
        const float ki = gainAtDuty(map_.ki, feed);
        const float kd = kp * derivativeTime;
        const float proportional = kp * error;
        const float derivative = kd * filteredSlope(measuredRate, seconds);
        const float baseDuty = feed + proportional - derivative;

        if (!ramping)
            updateIntegral(baseDuty, minimumDuty, ki, error, seconds);

        const float duty = std::clamp(baseDuty + integral_, minimumDuty, maximumDuty);
        return static_cast<int>(duty * 100.0f + 0.5f);
    }

private:
    static constexpr float maximumDuty = 85.0f;
    static constexpr float rampRpmPerSecond = 500.0f;
    static constexpr float derivativeTime = 0.005f;
    static constexpr float filterTime = 0.060f;

    float updateDutyFloor(float measuredRate, float seconds)
    {
        // Allow a lower holding duty after 200 ms of sustained rotation.
        if (measuredRate >= 20.0f * countsPerRpm)
            motionTime_ = std::min(0.2f, motionTime_ + seconds);
        else
            motionTime_ = 0.0f;

        if (motionTime_ >= 0.2f)
            return 59.0f;
        return 60.0f;
    }

    bool rampReference(unsigned targetRpm, float seconds)
    {
        const float targetRate = targetRpm * countsPerRpm;
        const float maxChange = rampRpmPerSecond * countsPerRpm * seconds;
        const float change = targetRate - reference_;
        if (change > maxChange || change < -maxChange)
        {
            reference_ += std::clamp(change, -maxChange, maxChange);
            return true;
        }

        reference_ = targetRate;
        return false;
    }

    float filteredSlope(float measuredRate, float seconds)
    {
        // Differentiate the measurement so a new target cannot cause a spike.
        float slope = 0.0f;
        if (!first_)
            slope = (measuredRate - previousRate_) / seconds;

        const float weight = seconds / (filterTime + seconds);
        derivative_ += weight * (slope - derivative_);
        previousRate_ = measuredRate;
        first_ = false;
        return derivative_;
    }

    void updateIntegral(float baseDuty, float minimumDuty, float ki, float error, float seconds)
    {
        const float nextIntegral = integral_ + ki * seconds * error;
        const float nextDuty = baseDuty + nextIntegral;
        // Integrate only if the error does not push farther into saturation.
        if (nextDuty > maximumDuty && error > 0.0f)
            return;
        if (nextDuty < minimumDuty && error < 0.0f)
            return;
        integral_ = nextIntegral;
    }

    // Measured counts/s at 60, 65, 70, 75, 80 and 85 percent PWM.
    struct Map { float rate[6], kp[5], ki[5]; };
    inline static constexpr Map left_{
        {1830.1f, 3432.8f, 5097.2f, 6819.4f, 8536.7f, 10286.6f},
        {.001560f, .001397f, .001198f, .001165f, .001157f},
        {.01205f, .01502f, .01452f, .01456f, .01429f}};
    inline static constexpr Map right_{
        {1870.1f, 3633.3f, 5335.2f, 7066.5f, 8762.3f, 10283.4f},
        {.001418f, .001381f, .001256f, .001290f, .001405f},
        {.01172f, .01469f, .01444f, .01474f, .01644f}};
    const Map &map_;
    float integral_ = 0;
    float reference_ = 0;
    float previousRate_ = 0;
    float derivative_ = 0;
    float motionTime_ = 0;
    bool first_ = true;

    static float gainAtDuty(const float *values, float duty)
    {
        const float index = std::clamp((duty - 62.5f) / 5.0f, 0.0f, 4.0f);
        const int i = std::min(static_cast<int>(index), 3);
        const float fraction = index - i;
        return values[i] + fraction * (values[i + 1] - values[i]);
    }

    float feedForward(float rate) const
    {
        int i = 0;
        while (i < 4 && rate > map_.rate[i + 1])
            ++i;
        const float span = map_.rate[i + 1] - map_.rate[i];
        return 60.f + 5.f * (i + (rate - map_.rate[i]) / span);
    }
};
