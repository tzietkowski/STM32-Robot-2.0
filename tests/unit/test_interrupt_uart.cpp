#include <gtest/gtest.h>
#include "interrupt_uart.hpp"

using Result = InterruptUart::Result;

class UartTest : public testing::Test
{
protected:
    USART_TypeDef regs{};
    InterruptUart port{&regs};
    char byte = 0;

    void receive(char c, uint32_t time = 0)
    {
        regs.SR = USART_SR_RXNE;
        regs.DR = c;
        port.interrupt(time);
    }
};

TEST_F(UartTest, OnlyReceiveAndErrorsEnabledAtStartup)
{
    port.start();
    EXPECT_EQ(regs.CR1, USART_CR1_RXNEIE);
    EXPECT_EQ(regs.CR3, USART_CR3_EIE);
    EXPECT_EQ(port.read(byte, 0), Result::Empty);
}

TEST_F(UartTest, ReceiveFifoWrapsWithoutMixingPorts)
{
    USART_TypeDef other{};
    InterruptUart second(&other);
    for (int i = 0; i < 100; ++i)
    {
        receive('P');
        receive('I');
        ASSERT_EQ(port.read(byte, 0), Result::Byte);
        EXPECT_EQ(byte, 'P');
        ASSERT_EQ(port.read(byte, 0), Result::Byte);
        EXPECT_EQ(byte, 'I');
        EXPECT_EQ(second.read(byte, 0), Result::Empty);
    }
}

TEST_F(UartTest, OverflowDropsTheEntireBacklog)
{
    for (int i = 0; i < 64; ++i)
        receive('X');
    EXPECT_EQ(port.read(byte, 0), Result::Error);
    EXPECT_EQ(port.read(byte, 0), Result::Empty);
    receive('P');
    EXPECT_EQ(port.read(byte, 0), Result::Byte);
    EXPECT_EQ(byte, 'P');
}

TEST_F(UartTest, ErrorBeatsDataAndCancelsPartialCommand)
{
    for (auto error : {USART_SR_ORE, USART_SR_FE, USART_SR_NE, USART_SR_PE})
    {
        receive('R');
        regs.SR = USART_SR_RXNE | error;
        port.interrupt(1);
        EXPECT_EQ(port.read(byte, 1), Result::Error);
        EXPECT_EQ(port.read(byte, 1), Result::Empty);
    }
}

TEST_F(UartTest, StaleBytesExpireAcrossTickWrap)
{
    receive('A', 0xfffffff0U);
    EXPECT_EQ(port.read(byte, 83), Result::Byte);
    receive('B', 0xfffffff0U);
    EXPECT_EQ(port.read(byte, 84), Result::Error);
    receive('C', 101);
    EXPECT_EQ(port.read(byte, 100), Result::Byte);
}

TEST_F(UartTest, FullDuplexAndTxInterruptStopsOnLastByte)
{
    port.start();
    ASSERT_TRUE(port.write("OK", 2));
    EXPECT_NE(regs.CR1 & USART_CR1_TXEIE, 0U);
    regs.SR = USART_SR_RXNE | USART_SR_TXE;
    regs.DR = 'P';
    port.interrupt(0);
    EXPECT_EQ(regs.DR, 'O');
    EXPECT_EQ(port.read(byte, 0), Result::Byte);
    EXPECT_EQ(byte, 'P');
    regs.SR = USART_SR_TXE;
    port.interrupt(1);
    EXPECT_EQ(regs.DR, 'K');
    EXPECT_EQ(regs.CR1, USART_CR1_RXNEIE);
}

TEST_F(UartTest, TxBackpressureNeverQueuesHalfAReply)
{
    const std::string full(255, 'x');
    for (int i = 0; i < 3; ++i)
    {
        ASSERT_TRUE(port.write(full.data(), full.size()));
        regs.SR = USART_SR_TXE;
        port.interrupt(0);
        ASSERT_FALSE(port.write("OK", 2));
        for (int j = 0; j < 254; ++j)
        {
            port.interrupt(0);
            ASSERT_EQ(regs.DR, 'x');
        }
        EXPECT_EQ(regs.CR1 & USART_CR1_TXEIE, 0U);
    }
}
