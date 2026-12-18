#include "motor.h"
#include <stddef.h>

MotorStatus motor_set_speed(Motor *motor, int speed)
{
    if (motor == NULL)
    {
        return MOTOR_NULL_ERROR;
    }
    if (speed < 0 || speed > 255)
    {
        return MOTOR_SPEED_ERROR;
    }
    motor->speed = speed;
    return MOTOR_OK;
}

MotorStatus motor_set_direction(Motor *motor, MotorDirection direction)
{
    if (motor == NULL)
    {
        return MOTOR_NULL_ERROR;
    }
    if (direction == STOP)
    {
        motor->speed = 0;
    }
    motor->direction = direction;
    return MOTOR_OK;
}

uint8_t motor_get_speed(const Motor *motor)
{
    return motor->speed;
}