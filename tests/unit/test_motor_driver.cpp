#include <gtest/gtest.h>
#include "motor_driver.hpp"
#include "drive_cycle.hpp"

class MotorDriverTest : public testing::Test
{
protected:
    TIM_HandleTypeDef timer;
    GPIO_TypeDef port;
    MotorDriver left{timer, 0, &port, 1, 2};
    MotorDriver right{timer, 1, &port, 4, 8};
    DriveCycle cycle{left, right, 100};
};

TEST_F(MotorDriverTest, HeldButtonRunsOneCycleAcrossTickWrap)
{
    ASSERT_TRUE(left.init());
    ASSERT_TRUE(right.init());
    const uint32_t t = 0xffffff00U;
    EXPECT_FALSE(cycle.update(t - 100, true));
    cycle.update(t - 60, false);
    cycle.update(t - 40, false);
    EXPECT_FALSE(cycle.update(t - 20, true));
    EXPECT_TRUE(cycle.update(t, true));
    EXPECT_EQ(port.levels, 5);
    EXPECT_TRUE(cycle.update(t + 1999, true));
    EXPECT_FALSE(cycle.update(t + 2000, true));
    EXPECT_EQ(port.levels, 0);
    EXPECT_EQ(timer.compare[0], 0U);
    EXPECT_EQ(timer.compare[1], 0U);
    EXPECT_FALSE(cycle.update(t + 3999, true));
    EXPECT_TRUE(cycle.update(t + 4000, true));
    EXPECT_EQ(port.levels, 10);
    EXPECT_EQ(timer.compare[0], 4200U);
    EXPECT_EQ(timer.compare[1], 4200U);
    EXPECT_TRUE(cycle.update(t + 5999, true));
    EXPECT_FALSE(cycle.update(t + 6000, true));
    EXPECT_FALSE(cycle.update(t + 9000, true));
    EXPECT_EQ(port.levels, 0);
}

TEST_F(MotorDriverTest, SecondClickCancelsDuringAnyPhase)
{
    ASSERT_TRUE(left.init());
    ASSERT_TRUE(right.init());
    for (uint32_t t : {100U, 2100U, 4100U})
    {
        DriveCycle run{left, right, 100};
        run.update(0, false);
        run.update(20, false);
        run.update(30, true);
        ASSERT_TRUE(run.update(50, true));
        run.update(60, false);
        EXPECT_TRUE(run.update(80, false));
        if (t >= 2100) run.update(2050, false);
        if (t >= 4100) run.update(4050, false);
        run.update(t, true);
        EXPECT_FALSE(run.update(t + 20, true));
        EXPECT_FALSE(run.update(t + 2020, true));
        EXPECT_EQ(port.levels, 0);
    }
}

TEST_F(MotorDriverTest, FailedStartLeavesOutputsOff)
{
    timer.startStatus = 1;
    EXPECT_FALSE(left.init());
    EXPECT_FALSE(left.forward(50));
    EXPECT_EQ(timer.compare[0], 0U);
    EXPECT_EQ(port.levels, 0);
}

TEST_F(MotorDriverTest, ChannelsAreIndependent)
{
    ASSERT_TRUE(left.init());
    ASSERT_TRUE(right.init());
    ASSERT_TRUE(left.forward(100));
    ASSERT_TRUE(right.backward(25));
    EXPECT_EQ(timer.compare[0], 4200U);
    EXPECT_EQ(timer.compare[1], 1050U);
    EXPECT_EQ(port.levels, 9);
    left.stop();
    EXPECT_EQ(port.levels, 8);
    EXPECT_EQ(timer.compare[0], 0U);
    EXPECT_EQ(timer.compare[1], 1050U);
}

TEST_F(MotorDriverTest, DirectReversalStopsInstead)
{
    ASSERT_TRUE(left.init());
    ASSERT_TRUE(left.forward(50));
    EXPECT_FALSE(left.backward(50));
    EXPECT_EQ(port.levels, 0);
    EXPECT_EQ(timer.compare[0], 0U);
}

TEST_F(MotorDriverTest, ZeroAndInvalidDutyStop)
{
    ASSERT_TRUE(left.init());
    for (int duty : {0, -1, 101})
    {
        ASSERT_TRUE(left.forward(50));
        EXPECT_EQ(left.forward(duty), duty == 0);
        EXPECT_EQ(timer.compare[0], 0U);
        EXPECT_EQ(port.levels, 0);
    }
}

#include "motor_terminal.hpp"

class TerminalTest : public MotorDriverTest
{
protected:
    TIM_HandleTypeDef counters[2];
    Encoder encL{counters[0]}, encR{counters[1]};
    MotorTerminal terminal{left, right, encL, encR};

    void SetUp() override
    {
        for (auto &counter : counters)
            counter.arr = 65535;
        ASSERT_TRUE(encL.init());
        ASSERT_TRUE(encR.init());
        ASSERT_TRUE(left.init());
        ASSERT_TRUE(right.init());
    }

    const char *radio(const char *text, uint32_t now)
    {
        while (*text)
            terminal.feed(*text++, now, false, MotorTerminal::Link::Bluetooth);
        return terminal.feed('\n', now, false, MotorTerminal::Link::Bluetooth);
    }

    const char *send(const char *text, uint32_t now, bool pressed = false)
    {
        while (*text)
            terminal.feed(*text++, now, pressed);
        return terminal.feed('\n', now, pressed);
    }
};

TEST_F(TerminalTest, IndependentTimeoutsAcrossWrap)
{
    const uint32_t t = 0xffffff00U;
    EXPECT_STREQ(send("LEFT 25", t), "LEFT 25");
    EXPECT_STREQ(send("RIGHT 50", t + 500), "RIGHT 50");
    EXPECT_TRUE(terminal.update(t + 1999, false));
    EXPECT_EQ(timer.compare[0], 1050U);
    EXPECT_TRUE(terminal.update(t + 2000, false));
    EXPECT_EQ(timer.compare[0], 0U);
    EXPECT_EQ(timer.compare[1], 2100U);
    EXPECT_FALSE(terminal.update(t + 2500, false));
    EXPECT_EQ(port.levels, 0);
}

TEST_F(TerminalTest, StopAndButtonOverrideBothChannels)
{
    send("FORWARD 100", 0);
    EXPECT_EQ(port.levels, 5);
    EXPECT_STREQ(send("STOP", 10), "STOP");
    EXPECT_EQ(port.levels, 0);
    send("FORWARD 50", 20);
    EXPECT_FALSE(terminal.update(30, true));
    EXPECT_STREQ(send("LEFT 50", 40, true), "ERR STOPPED");
    EXPECT_EQ(port.levels, 0);
}

TEST_F(TerminalTest, RejectMalformedOrStaleFrames)
{
    for (auto line : {"LEFT -1", "RIGHT 101", "LEFT ", "X 10", "LEFT 4x",
                      "LEFT 000000000000000000000000001"})
    {
        send("FORWARD 50", 0);
        EXPECT_STREQ(send(line, 10), "ERR STOPPED");
        EXPECT_EQ(port.levels, 0);
    }
    terminal.feed('L', 100, false);
    terminal.update(600, false);
    EXPECT_STREQ(send("EFT 50", 610), "ERR STOPPED");
    EXPECT_EQ(port.levels, 0);
}

#include "encoder.hpp"

TEST(EncoderTest, WrapAndResetBothWidths)
{
    for (uint32_t top : {65535U, 0xffffffffU})
    {
        TIM_HandleTypeDef timer;
        timer.arr = top;
        timer.counter = top - 1;
        Encoder encoder(timer);
        ASSERT_TRUE(encoder.init());
        timer.counter = 2;
        encoder.update();
        EXPECT_EQ(encoder.getPosition(), 4);
        timer.counter = top - 2;
        encoder.update();
        EXPECT_EQ(encoder.getPosition(), -1);
        encoder.reset();
        EXPECT_EQ(timer.counter, top - 2);
        encoder.update();
        EXPECT_EQ(encoder.getPosition(), 0);
    }
}

TEST(EncoderTest, RightWheelForwardIsPositiveAcrossZero)
{
    TIM_HandleTypeDef timer;
    timer.arr = 0xffffffffU;
    Encoder encoder(timer, Encoder::Polarity::Inverted);
    ASSERT_TRUE(encoder.init());
    timer.counter = 0U - 1216U;
    encoder.update();
    EXPECT_EQ(encoder.getPosition(), 1216);
    timer.counter = 30;
    encoder.update();
    EXPECT_EQ(encoder.getPosition(), -30);
}

TEST(EncoderTest, PropagatesStartFailure)
{
    TIM_HandleTypeDef timer;
    timer.startStatus = 1;
    Encoder encoder(timer);
    EXPECT_FALSE(encoder.init());
}

TEST_F(TerminalTest, EncoderQueriesDoNotExtendDriveTimeout)
{
    send("FORWARD 60", 0);
    EXPECT_STREQ(send("ENC", 900), "ENC");
    EXPECT_STREQ(send("ENC RESET", 1800), "ENC RESET");
    EXPECT_TRUE(terminal.update(1999, false));
    EXPECT_FALSE(terminal.update(2000, false));
}

TEST_F(TerminalTest, SpeedLoopTracksBothWheelsAndTimesOut)
{
    const uint32_t start = 0xffffff00U;
    ASSERT_STREQ(send("RPM 100 150", start), "RPM 100 150");
    double pos[2]{}, speed[2]{};
    bool fractional = false;
    for (unsigned k = 1; k < 100; ++k)
    {
        for (int i = 0; i < 2; ++i)
        {
            const unsigned compare = timer.compare[i];
            ASSERT_GE(compare, 2520U);
            ASSERT_LE(compare, 3570U);
            fractional |= compare % 42 != 0;
            // Approximate first-order plant with slightly mismatched slopes.
            const double steady = 1850 + (compare / 42.0 - 60) * (i ? 340 : 325);
            speed[i] += .16 * (steady - speed[i]);
            pos[i] += .02 * speed[i];
            counters[i].counter = static_cast<uint32_t>(pos[i]);
        }
        encL.update();
        encR.update();
        ASSERT_TRUE(terminal.update(start + k * 20, false));
    }
    EXPECT_TRUE(fractional);
    EXPECT_NEAR(terminal.measuredRpm(0), 100, 3);
    EXPECT_NEAR(terminal.measuredRpm(1), 150, 3);
    EXPECT_STREQ(send("STATUS", start + 1990), "STATUS");
    EXPECT_FALSE(terminal.update(start + 2000, false));
    EXPECT_EQ(port.levels, 0);
}

TEST_F(TerminalTest, SpeedModeStopsOnInvalidInputOrModeConflict)
{
    for (auto line : {"RPM 47 100", "RPM 100 251", "RPM 263 0", "RPM 60", "RPM 60 60x", "RPM -1 60"})
        EXPECT_STREQ(send(line, 0), "ERR STOPPED");
    for (auto line : {"LEFT 70", "ENC RESET", "RPM 60 47", "SET 251 48", "SET 48 251", "STOP"})
    {
        ASSERT_STREQ(send("RPM 48 250", 0), "RPM 48 250");
        send(line, 5);
        EXPECT_FALSE(terminal.regulating());
        EXPECT_EQ(port.levels, 0);
    }
}

TEST_F(TerminalTest, SpeedLoopStopsOnButtonMissingOrNegativeFeedbackAndLateSample)
{
    send("RPM 100 100", 0);
    EXPECT_FALSE(terminal.update(1, true));
    send("RPM 100 100", 10);
    EXPECT_FALSE(terminal.update(51, false));
    send("RPM 100 100", 60);
    counters[1].counter = 65535;
    encR.update();
    EXPECT_FALSE(terminal.update(80, false));
    send("RPM 100 100", 100);
    for (unsigned i = 1; i < 8; ++i)
    {
        counters[0].counter += 50;
        encL.update();
        EXPECT_TRUE(terminal.update(100 + i*20, false));
        EXPECT_EQ(timer.compare[1], i < 3 ? 2940U : 2520U);
    }
    EXPECT_FALSE(terminal.update(260, false));
    EXPECT_EQ(timer.compare[0], 0U);
    EXPECT_EQ(timer.compare[1], 0U);
}

TEST(SpeedPI, SaturationDoesNotWindUp)
{
    PIDController control(PIDController::Wheel::Left);
    control.reset();
    for (unsigned k = 0; k < 100; ++k)
        control.step(250, 0, .02f);
    EXPECT_LT(control.step(250, 12000, .02f), 8500);
    control.reset();
    EXPECT_EQ(control.step(48, 12000, .02f), 6000);
}


TEST_F(TerminalTest, ContinuousSpeedTracksLoadAndSetpointChanges)
{
    ASSERT_STREQ(send("RPM 110 0", 0), "RPM 110 0");
    double speed = 0, pos = 0;
    for (unsigned k = 1; k <= 500; ++k)
    {
        unsigned now = k * 20;
        ASSERT_EQ(timer.compare[1], 0U);
        const double load = (k > 100 && k <= 350) ? 550 : 0;
        const double steady = 1830 + (timer.compare[0] / 42.0 - 60) * 336 - load;
        speed += .16 * (steady - speed);
        pos += .02 * speed;
        counters[0].counter = static_cast<uint32_t>(pos);
        encL.update();
        ASSERT_TRUE(terminal.update(now, false));
        if (k % 20 == 0)
            ASSERT_STREQ(send("KEEP", now), "KEEP");
        if (k == 200)
        {
            EXPECT_NEAR(terminal.measuredRpm(0), 110, 3);
            ASSERT_STREQ(send("SET 180 0", now), "SET 180 0");
        }
        if (k == 350)
        {
            EXPECT_NEAR(terminal.measuredRpm(0), 180, 3);
            ASSERT_STREQ(send("SET 75 0", now), "SET 75 0");
        }
    }
    EXPECT_NEAR(terminal.measuredRpm(0), 75, 3);
    EXPECT_FALSE(terminal.update(10001, true));
    EXPECT_STREQ(send("KEEP", 10002), "ERR STOPPED");
    EXPECT_STREQ(send("SET 100 100", 10003), "ERR STOPPED");
    EXPECT_EQ(port.levels, 0);
}

TEST_F(TerminalTest, RightOnlyAndZeroSetpoints)
{
    ASSERT_STREQ(send("RPM 0 120", 0), "RPM 0 120");
    EXPECT_EQ(timer.compare[0], 0U);
    EXPECT_EQ(timer.compare[1], 2940U);
    EXPECT_STREQ(send("SET 0 0", 10), "SET 0 0");
    EXPECT_FALSE(terminal.regulating());
    EXPECT_EQ(port.levels, 0);
}

TEST_F(TerminalTest, SubMillisecondTimingAndDiagnosticQuery)
{
    terminal.update(0, false, 800);
    ASSERT_STREQ(send("RPM 48 0", 0), "RPM 48 0");
    counters[0].counter = 39;
    encL.update();
    ASSERT_TRUE(terminal.update(20, false, 700));
    EXPECT_EQ(terminal.sampleUs(), 0U);
    ASSERT_TRUE(terminal.update(21, false, 600));
    EXPECT_EQ(terminal.sampleUs(), 20800U);
    EXPECT_EQ(terminal.measuredRpm(0), 48);
    EXPECT_STREQ(send("DIAG", 21), "DIAG");
    EXPECT_EQ(terminal.targetRpm(0), 48U);
    EXPECT_TRUE(terminal.regulating());
}

TEST_F(TerminalTest, LowSpeedCanSettleBelowStartDuty)
{
    ASSERT_STREQ(send("RPM 48 0", 0), "RPM 48 0");
    double pos = 0, speed = 0;
    for (unsigned k = 1; k <= 95; ++k)
    {
        const double duty = timer.compare[0] / 42.;
        if (k <= 10)
            EXPECT_GE(duty, 60.);
        EXPECT_GE(duty, 59.);
        speed += .13 * (54 * 39 + (duty - 60) * 320 - speed);
        pos += speed * .02;
        counters[0].counter = static_cast<uint32_t>(pos);
        encL.update();
        ASSERT_TRUE(terminal.update(k * 20, false));
    }
    EXPECT_LT(timer.compare[0], 2520U);
    EXPECT_NEAR(speed / 39, 48, 1);
    send("STOP", 1910);
    send("RPM 48 0", 1920);
    EXPECT_EQ(timer.compare[0], 2940U);
}

TEST_F(TerminalTest, KickEndsIndependentlyAndSetDoesNotRestartIt)
{
    send("RPM 48 48", 0);
    EXPECT_EQ(timer.compare[0], 2940U);
    counters[0].counter = 39;
    encL.update();
    ASSERT_TRUE(terminal.update(20, false));
    EXPECT_LT(timer.compare[0], 2940U);
    EXPECT_EQ(timer.compare[1], 2940U);
    send("SET 60 60", 25);
    EXPECT_LT(timer.compare[0], 2940U);
    ASSERT_TRUE(terminal.update(40, false));
    ASSERT_TRUE(terminal.update(60, false));
    EXPECT_EQ(timer.compare[1], 2520U);
}

TEST_F(TerminalTest, BluetoothAndUsbNeverMixBytes)
{
    terminal.feed('P', 0, false, MotorTerminal::Link::Bluetooth);
    EXPECT_STREQ(send("STATUS", 1), "STATUS");
    EXPECT_STREQ(radio("ING", 2), "PING");
    EXPECT_STREQ(radio("FORWARD 60", 3), "FORWARD 60");
    EXPECT_STREQ(send("STOP", 4), "STOP");
    EXPECT_EQ(port.levels, 0);
}

TEST_F(TerminalTest, BluetoothManualTimeoutAndReadOnlyDiagnostics)
{
    const uint32_t t = 0xffffff00U;
    radio("FORWARD 60", t);
    EXPECT_STREQ(send("ENC", t + 300), "ENC");
    EXPECT_STREQ(radio("PING", t + 400), "PING");
    EXPECT_TRUE(terminal.update(t + 499, false));
    EXPECT_FALSE(terminal.update(t + 500, false));
    EXPECT_EQ(port.levels, 0);
}

TEST_F(TerminalTest, BluetoothSpeedTimeoutRequiresNewStart)
{
    ASSERT_STREQ(radio("RPM 48 0", 0), "RPM 48 0");
    for (unsigned t = 20; t <= 700; t += 20)
    {
        counters[0].counter += 38;
        encL.update();
        if (t == 200)
            EXPECT_STREQ(radio("KEEP", t), "KEEP");
        EXPECT_EQ(terminal.update(t, false), t < 700);
    }
    EXPECT_STREQ(radio("KEEP", 701), "ERR STOPPED");
    EXPECT_STREQ(radio("SET 48 48", 702), "ERR STOPPED");
    EXPECT_EQ(port.levels, 0);
}

TEST_F(TerminalTest, ConflictingWriterAndUartErrorsDisarm)
{
    radio("RPM 60 60", 0);
    EXPECT_STREQ(send("KEEP", 1), "ERR STOPPED");
    EXPECT_FALSE(terminal.regulating());
    send("LEFT 70", 3);
    EXPECT_STREQ(radio("RIGHT 70", 4), "ERR STOPPED");
    EXPECT_EQ(port.levels, 0);
    radio("FORWARD 60", 5);
    terminal.receiveError(MotorTerminal::Link::Bluetooth);
    EXPECT_STREQ(radio("RPM 48 48", 6), "ERR STOPPED");
    EXPECT_EQ(port.levels, 0);
}
