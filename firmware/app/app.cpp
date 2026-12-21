#include "app.h"
#include "interrupt_uart.hpp"
#include "encoder.hpp"
#include <charconv>
#include "led.hpp"
#include "motor_terminal.hpp"
#include "usart.h"
#include "tim.h"

static Led greenLed(GPIOA, 5);
static MotorDriver leftMotor(htim3, TIM_CHANNEL_1, MOTOR_LEFT_IN1_GPIO_Port,
                             MOTOR_LEFT_IN1_Pin, MOTOR_LEFT_IN2_Pin);
static MotorDriver rightMotor(htim3, TIM_CHANNEL_2, MOTOR_RIGHT_IN1_GPIO_Port,
                              MOTOR_RIGHT_IN1_Pin, MOTOR_RIGHT_IN2_Pin);
static Encoder leftEncoder(htim4);
static Encoder rightEncoder(htim5, Encoder::Polarity::Inverted);
static MotorTerminal terminal(leftMotor, rightMotor, leftEncoder, rightEncoder);

struct SerialPort
{
    InterruptUart io;
    MotorTerminal::Link link;
    char response[128]{};
    unsigned length = 0;

    bool sendText(const char *text)
    {
        const auto count = std::strlen(text);
        if (count > sizeof(response) - length)
            return false;
        std::memcpy(response + length, text, count);
        length += count;
        return true;
    }

    void process(uint32_t now, bool pressed);
    bool sendDiagnostics();
    bool sendReply(const char *reply);
};

static SerialPort usb{InterruptUart(USART2), MotorTerminal::Link::Usb};
static SerialPort bluetooth{InterruptUart(USART6), MotorTerminal::Link::Bluetooth};

extern "C" void USART2_IRQHandler(void)
{
    usb.io.interrupt(HAL_GetTick());
}

extern "C" void USART6_IRQHandler(void)
{
    bluetooth.io.interrupt(HAL_GetTick());
}

void App_Init(void)
{
    greenLed.off();
    // Keep the RX line idle high when the module is unplugged.
    MODIFY_REG(GPIOA->PUPDR, 3U << 24U, 1U << 24U);
    if (!leftMotor.init() || !rightMotor.init() ||
        !leftEncoder.init() || !rightEncoder.init())
    {
        Error_Handler();
    }
    usb.io.start();
    bluetooth.io.start();
    HAL_NVIC_SetPriority(USART2_IRQn, 5, 0);
    HAL_NVIC_SetPriority(USART6_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);
    HAL_NVIC_EnableIRQ(USART6_IRQn);
}

bool SerialPort::sendDiagnostics()
{
    // Timestamp, interval, ARR+1, then target, measured RPM and CCR per wheel.
    const int32_t values[] = {
        static_cast<int32_t>(HAL_GetTick()), static_cast<int32_t>(terminal.sampleUs()),
        static_cast<int32_t>(TIM3->ARR + 1U),
        static_cast<int32_t>(terminal.targetRpm(0)), terminal.measuredRpm(0),
        static_cast<int32_t>(TIM3->CCR1),
        static_cast<int32_t>(terminal.targetRpm(1)), terminal.measuredRpm(1),
        static_cast<int32_t>(TIM3->CCR2)};
    char buffer[128] = "OK DIAG";
    char *out = buffer + 7;
    for (auto value : values)
    {
        *out++ = ' ';
        out = std::to_chars(out, buffer + sizeof(buffer) - 3, value).ptr;
    }
    *out++ = '\r';
    *out = '\n';
    return sendText(buffer);
}

bool SerialPort::sendReply(const char *reply)
{
    if (std::strcmp(reply, "DIAG") == 0)
        return sendDiagnostics();

    if (std::strcmp(reply, "STATUS") == 0)
    {
        if (!terminal.regulating())
            return sendText("OK STATUS PI_OFF\r\n");
        char left[12]{}, right[12]{};
        std::to_chars(left, left + 11, terminal.measuredRpm(0));
        std::to_chars(right, right + 11, terminal.measuredRpm(1));
        return sendText("OK STATUS RPM LEFT=") && sendText(left) &&
               sendText(" RIGHT=") && sendText(right) && sendText("\r\n");
    }
    if (std::strcmp(reply, "ENC RESET") == 0)
    {
        leftEncoder.reset();
        rightEncoder.reset();
    }
    if (std::strcmp(reply, "ENC") == 0 || std::strcmp(reply, "ENC RESET") == 0)
    {
        char left[22]{}, right[22]{};
        std::to_chars(left, left + 21, leftEncoder.getPosition());
        std::to_chars(right, right + 21, rightEncoder.getPosition());
        return sendText("OK ENC LEFT=") && sendText(left) &&
               sendText(" RIGHT=") && sendText(right) && sendText("\r\n");
    }
    return (std::strcmp(reply, "ERR STOPPED") == 0 || sendText("OK ")) &&
           sendText(reply) && sendText("\r\n");
}

static uint32_t readSubTickUs(uint32_t &now)
{
    // HAL uses a 1 ms SysTick down-counter. Retry if it rolled over during the read.
    uint32_t cycles;
    do
    {
        now = HAL_GetTick();
        cycles = SysTick->VAL;
    } while (now != HAL_GetTick());
    const uint32_t period = SysTick->LOAD + 1U;
    return (period - 1U - cycles) * 1000U / period;
}

static void discardQueuedInput()
{
    usb.io.discardInput();
    bluetooth.io.discardInput();
}

void SerialPort::process(uint32_t now, bool pressed)
{
    char byte;
    const auto result = io.read(byte, now);
    if (result == InterruptUart::Result::Empty)
        return;
    if (result == InterruptUart::Result::Error)
    {
        terminal.receiveError(link);
        discardQueuedInput();
        return;
    }

    const bool wasMoving = terminal.active();
    const char *reply = terminal.feed(byte, now, pressed, link);
    if (wasMoving && !terminal.active())
        discardQueuedInput();
    if (!reply)
        return;

    length = 0;
    if (!sendReply(reply) || !io.write(response, length))
    {
        terminal.abort();
        discardQueuedInput();
    }
}

void App_Loop(void)
{
    leftEncoder.update();
    rightEncoder.update();
    const bool pressed = HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_RESET;
    uint32_t now;
    const uint32_t subTickUs = readSubTickUs(now);
    const bool wasMoving = terminal.active();
    if (terminal.update(now, pressed, subTickUs))
        greenLed.on();
    else
        greenLed.off();

    if (pressed || (wasMoving && !terminal.active()))
    {
        discardQueuedInput();
        return;
    }
    usb.process(now, pressed);
    bluetooth.process(now, pressed);
}
