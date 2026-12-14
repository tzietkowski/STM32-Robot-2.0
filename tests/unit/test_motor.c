#include "unity.h"
#include "motor/motor.h"

void setUp(void) {}
void tearDown(void) {}

static void test_motor_set_valid_speed(void)
{
    // Arrange
    Motor motor = {0};

    // Act
    MotorStatus r1 = motor_set_speed(&motor, 100);

    // Assert
    TEST_ASSERT_EQUAL_INT(MOTOR_OK, r1);
    TEST_ASSERT_EQUAL_INT(100, motor.speed);
}

static void test_motor_set_speed_above_max(void)
{
    // Arrange
    Motor motor = {0};
    motor.speed = 150;

    // Act

    MotorStatus r1 = motor_set_speed(&motor, 256);

    // Assert
    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_ERROR, r1);
    TEST_ASSERT_EQUAL_INT(150, motor.speed);
}

static void test_motor_set_speed_null(void)
{
    // Act
    MotorStatus r1 = motor_set_speed(NULL, 1);

    // Assert
    TEST_ASSERT_EQUAL_INT(MOTOR_NULL_ERROR, r1);
}

static void test_motor_set_speed_min(void)
{
    // Arrange
    Motor motor = {0};
    motor.speed = 150;

    // Act
    MotorStatus r1 = motor_set_speed(&motor, 0);

    // Assert
    TEST_ASSERT_EQUAL_INT(MOTOR_OK, r1);
    TEST_ASSERT_EQUAL_INT(0, motor.speed);
}

static void test_motor_set_speed_max(void)
{
    // Arrange
    Motor motor = {0};
    motor.speed = 150;

    // Act
    MotorStatus r1 = motor_set_speed(&motor, 255);

    // Assert
    TEST_ASSERT_EQUAL_INT(MOTOR_OK, r1);
    TEST_ASSERT_EQUAL_INT(255, motor.speed);
}

static void test_motor_set_speed_below_min(void)
{
    // Arrange
    Motor motor = {0};
    motor.speed = 150;

    // Act

    MotorStatus r1 = motor_set_speed(&motor, -1);

    // Assert
    TEST_ASSERT_EQUAL_INT(MOTOR_SPEED_ERROR, r1);
    TEST_ASSERT_EQUAL_INT(150, motor.speed);
}

static void test_motor_set_direction_stop(void)
{
    // Arrange
    Motor motor = {0};
    motor.speed = 150;
    motor.direction = FORWARD;
    motor.enabled = 1;

    // Act

    MotorStatus r1 = motor_set_direction(&motor, STOP);

    // Assert
    TEST_ASSERT_EQUAL_INT(0, motor.speed);
    TEST_ASSERT_EQUAL_INT(STOP, motor.direction);
    TEST_ASSERT_EQUAL_INT(1, motor.enabled);
    TEST_ASSERT_EQUAL_INT(MOTOR_OK, r1);
}

static void test_motor_set_direction_backward(void)
{
    // Arrange
    Motor motor = {0};
    motor.speed = 150;
    motor.direction = FORWARD;
    motor.enabled = 1;

    // Act

    MotorStatus r1 = motor_set_direction(&motor, BACKWARD);

    // Assert
    TEST_ASSERT_EQUAL_INT(150, motor.speed);
    TEST_ASSERT_EQUAL_INT(BACKWARD, motor.direction);
    TEST_ASSERT_EQUAL_INT(1, motor.enabled);
    TEST_ASSERT_EQUAL_INT(MOTOR_OK, r1);
}

static void test_motor_set_direction_forward(void)
{
    // Arrange
    Motor motor = {0};
    motor.speed = 150;
    motor.direction = BACKWARD;
    motor.enabled = 1;

    // Act

    MotorStatus r1 = motor_set_direction(&motor, FORWARD);

    // Assert
    TEST_ASSERT_EQUAL_INT(150, motor.speed);
    TEST_ASSERT_EQUAL_INT(FORWARD, motor.direction);
    TEST_ASSERT_EQUAL_INT(1, motor.enabled);
    TEST_ASSERT_EQUAL_INT(MOTOR_OK, r1);
}

static void test_motor_set_direction_null(void)
{

    // Act
    MotorStatus r1 = motor_set_direction(NULL, FORWARD);

    // Assert
    TEST_ASSERT_EQUAL_INT(MOTOR_NULL_ERROR, r1);
}

int main(void)
{
    // Start Unity
    UNITY_BEGIN();
    // Run test speed
    RUN_TEST(test_motor_set_valid_speed);
    RUN_TEST(test_motor_set_speed_above_max);
    RUN_TEST(test_motor_set_speed_null);
    RUN_TEST(test_motor_set_speed_min);
    RUN_TEST(test_motor_set_speed_max);
    RUN_TEST(test_motor_set_speed_below_min);
    // Run test direction
    RUN_TEST(test_motor_set_direction_stop);
    RUN_TEST(test_motor_set_direction_backward);
    RUN_TEST(test_motor_set_direction_forward);
    RUN_TEST(test_motor_set_direction_null);
    // Return test results
    return UNITY_END();
}