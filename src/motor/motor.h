#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

typedef enum
{
    STOP = 0,
    FORWARD = 1,
    BACKWARD = 2
} MotorDirection;

typedef enum
{
    MOTOR_SPEED_ERROR = -2,
    MOTOR_NULL_ERROR = -1,
    MOTOR_OK = 0
} MotorStatus;

typedef struct
{
    uint8_t speed;
    MotorDirection direction;
    uint8_t enabled;
} Motor;

MotorStatus motor_set_speed(Motor *motor, int speed);

MotorStatus motor_set_direction(Motor *motor, MotorDirection direction);

uint8_t motor_get_speed(const Motor *motor);

#endif