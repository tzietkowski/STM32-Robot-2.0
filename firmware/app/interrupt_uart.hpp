#pragma once

#include "stm32f4xx_hal.h"
#include <atomic>
#include <cstdint>

// One writer and one reader per queue. Publish an index only after copying data.
class InterruptUart
{
public:
    explicit InterruptUart(USART_TypeDef *uart) : uart_(uart) {}

    void start()
    {
        // Clear any boot-time noise before accepting the first command.
        (void)uart_->SR;
        (void)uart_->DR;
        uart_->CR3 |= USART_CR3_EIE;
        uart_->CR1 |= USART_CR1_RXNEIE;
    }

    // Only the interrupt handler reads DR and writes DR.
    void interrupt(uint32_t now)
    {
        const uint32_t status = uart_->SR;
        constexpr uint32_t errors = USART_SR_ORE | USART_SR_NE | USART_SR_FE | USART_SR_PE;
        if (status & (USART_SR_RXNE | errors))
        {
            // On STM32F4 the SR read followed by a DR read clears receive errors.
            const char byte = static_cast<char>(uart_->DR);
            const unsigned head = rxHead_.load();
            const unsigned next = (head + 1U) % rxSize;
            if ((status & errors) || next == rxTail_.load())
                fault_.store(true);
            else if (!fault_.load())
            {
                rx_[head] = {now, byte};
                rxHead_.store(next);
            }
        }

        if ((status & USART_SR_TXE) && (uart_->CR1 & USART_CR1_TXEIE))
        {
            unsigned tail = txTail_.load();
            if (tail != txHead_.load())
            {
                uart_->DR = static_cast<uint8_t>(tx_[tail]);
                tail = (tail + 1U) % txSize;
                txTail_.store(tail);
            }
            if (tail == txHead_.load())
                uart_->CR1 &= ~USART_CR1_TXEIE;
        }
    }

    enum class Result { Empty, Byte, Error };

    Result read(char &byte, uint32_t now)
    {
        if (fault_.load())
        {
            discardInput();
            fault_.store(false);
            return Result::Error;
        }
        const unsigned tail = rxTail_.load();
        if (tail == rxHead_.load())
            return Result::Empty;
        const Sample sample = rx_[tail];
        rxTail_.store((tail + 1U) % rxSize);
        // An IRQ can run after the loop sampled the clock. A newer byte is valid.
        if (static_cast<int32_t>(now - sample.time) >= 100)
        {
            discardInput();
            return Result::Error;
        }
        byte = sample.byte;
        return Result::Byte;
    }

    void discardInput() { rxTail_.store(rxHead_.load()); }

    // Publish a complete reply or nothing. The ISR can only free more space.
    bool write(const char *data, unsigned length)
    {
        unsigned head = txHead_.load();
        const unsigned free = (txTail_.load() + txSize - head - 1U) % txSize;
        if (length > free)
            return false;
        for (unsigned i = 0; i < length; ++i)
        {
            tx_[head] = data[i];
            head = (head + 1U) % txSize;
        }
        txHead_.store(head);
        uart_->CR1 |= USART_CR1_TXEIE;
        return true;
    }

private:
    static_assert(std::atomic<unsigned>::is_always_lock_free);
    static_assert(std::atomic<bool>::is_always_lock_free);
    static constexpr unsigned rxSize = 64;
    static constexpr unsigned txSize = 256;
    struct Sample { uint32_t time; char byte; };
    USART_TypeDef *uart_;
    Sample rx_[rxSize]{};
    char tx_[txSize]{};
    std::atomic<unsigned> rxHead_{0}, rxTail_{0}, txHead_{0}, txTail_{0};
    std::atomic<bool> fault_{false};
};
