#include "Car.h"

// ==========================================
// Pin Configuration
// ==========================================

// Left Channel
#define LEFT_IN1 19
#define LEFT_IN2 18
#define LEFT_PWM 23

// Right Channel
#define RIGHT_IN1 16
#define RIGHT_IN2 4
#define RIGHT_PWM 17

// ==========================================
// PWM Configuration
// ==========================================

#define PWM_FREQUENCY 5000
#define PWM_RESOLUTION 8

#define PWM_MAX 255

#define LEFT_PWM_CHANNEL 0
#define RIGHT_PWM_CHANNEL 1

// ==========================================
// Motor Direction Configuration
// ==========================================

#define LEFT_INVERTED false
#define RIGHT_INVERTED false

// ==========================================
// Motor Control Function
// ==========================================

static void Motor_Write(
    uint8_t in1,
    uint8_t in2,
    uint8_t pwmChannel,
    int speed,
    bool inverted)
{
    // Apply inversion
    if (inverted)
        speed = -speed;

    // Limit speed
    speed = constrain(speed, -PWM_MAX, PWM_MAX);

    // Stop motor
    if (speed == 0)
    {
        digitalWrite(in1, LOW);
        digitalWrite(in2, LOW);

        ledcWrite(pwmChannel, 0);

        return;
    }

    // Forward
    if (speed > 0)
    {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
    }

    // Reverse
    else
    {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
    }

    // Apply PWM
    ledcWrite(pwmChannel, abs(speed));
}

// ==========================================
// Initialize Car
// ==========================================

void Car_Init()
{
    // Direction Pins
    pinMode(LEFT_IN1, OUTPUT);
    pinMode(LEFT_IN2, OUTPUT);

    pinMode(RIGHT_IN1, OUTPUT);
    pinMode(RIGHT_IN2, OUTPUT);

    // Configure PWM
    ledcSetup(LEFT_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);
    ledcSetup(RIGHT_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);

    // Attach PWM Pins
    ledcAttachPin(LEFT_PWM, LEFT_PWM_CHANNEL);
    ledcAttachPin(RIGHT_PWM, RIGHT_PWM_CHANNEL);

    // Stop motors initially
    Car_Stop();
}

// ==========================================
// Move Car
// ==========================================

void Car_Move(int leftSpeed, int rightSpeed)
{
    leftSpeed = constrain(leftSpeed, -PWM_MAX, PWM_MAX);
    rightSpeed = constrain(rightSpeed, -PWM_MAX, PWM_MAX);

    // Left Channel
    Motor_Write(
        LEFT_IN1,
        LEFT_IN2,
        LEFT_PWM_CHANNEL,
        leftSpeed,
        LEFT_INVERTED);

    // Right Channel
    Motor_Write(
        RIGHT_IN1,
        RIGHT_IN2,
        RIGHT_PWM_CHANNEL,
        rightSpeed,
        RIGHT_INVERTED);
}

// ==========================================
// Stop Car
// ==========================================

void Car_Stop()
{
    Car_Move(0, 0);
}