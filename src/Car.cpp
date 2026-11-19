#include "Car.h"

// ==========================================
// Pin Configuration
// Temporary pins - can be changed later
// ==========================================

// Shared Standby Pin
#define STBY_PIN 4

// Driver 1 - Left Side
#define LEFT_FRONT_IN1 13
#define LEFT_FRONT_IN2 14
#define LEFT_FRONT_PWM 16

#define LEFT_REAR_IN1 17
#define LEFT_REAR_IN2 18
#define LEFT_REAR_PWM 19

// Driver 2 - Right Side
#define RIGHT_FRONT_IN1 23
#define RIGHT_FRONT_IN2 25
#define RIGHT_FRONT_PWM 26

#define RIGHT_REAR_IN1 27
#define RIGHT_REAR_IN2 32
#define RIGHT_REAR_PWM 33

// ==========================================
// PWM Configuration
// ==========================================

#define PWM_FREQUENCY 20000
#define PWM_RESOLUTION 8

#define PWM_MAX 255

#define LEFT_FRONT_PWM_CHANNEL 0
#define LEFT_REAR_PWM_CHANNEL 1
#define RIGHT_FRONT_PWM_CHANNEL 2
#define RIGHT_REAR_PWM_CHANNEL 3

// ==========================================
// Motor Direction Configuration
// Change after physical testing
// ==========================================

#define LEFT_FRONT_INVERTED false
#define LEFT_REAR_INVERTED false

#define RIGHT_FRONT_INVERTED false
#define RIGHT_REAR_INVERTED false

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
    // Apply motor inversion if needed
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

    // Forward direction
    if (speed > 0)
    {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
    }

    // Reverse direction
    else
    {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
    }

    // Set motor speed
    int pwmValue = abs(speed);

    ledcWrite(pwmChannel, pwmValue);
}

// ==========================================
// Initialize Car
// ==========================================

void Car_Init()
{
    // Configure Standby
    pinMode(STBY_PIN, OUTPUT);

    digitalWrite(STBY_PIN, LOW);

    // Configure Direction Pins
    pinMode(LEFT_FRONT_IN1, OUTPUT);
    pinMode(LEFT_FRONT_IN2, OUTPUT);

    pinMode(LEFT_REAR_IN1, OUTPUT);
    pinMode(LEFT_REAR_IN2, OUTPUT);

    pinMode(RIGHT_FRONT_IN1, OUTPUT);
    pinMode(RIGHT_FRONT_IN2, OUTPUT);

    pinMode(RIGHT_REAR_IN1, OUTPUT);
    pinMode(RIGHT_REAR_IN2, OUTPUT);

    // Configure PWM Channels
    ledcSetup(LEFT_FRONT_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);
    ledcSetup(LEFT_REAR_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);

    ledcSetup(RIGHT_FRONT_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);
    ledcSetup(RIGHT_REAR_PWM_CHANNEL, PWM_FREQUENCY, PWM_RESOLUTION);

    // Attach PWM Channels to Pins
    ledcAttachPin(LEFT_FRONT_PWM, LEFT_FRONT_PWM_CHANNEL);
    ledcAttachPin(LEFT_REAR_PWM, LEFT_REAR_PWM_CHANNEL);

    ledcAttachPin(RIGHT_FRONT_PWM, RIGHT_FRONT_PWM_CHANNEL);
    ledcAttachPin(RIGHT_REAR_PWM, RIGHT_REAR_PWM_CHANNEL);

    // Enable Motor Drivers
    digitalWrite(STBY_PIN, HIGH);

    // Stop all motors initially
    Car_Stop();
}

// ==========================================
// Move Car
// ==========================================

void Car_Move(int leftSpeed, int rightSpeed)
{
    leftSpeed = constrain(leftSpeed, -PWM_MAX, PWM_MAX);
    rightSpeed = constrain(rightSpeed, -PWM_MAX, PWM_MAX);

    // Left Motors
    Motor_Write(
        LEFT_FRONT_IN1,
        LEFT_FRONT_IN2,
        LEFT_FRONT_PWM_CHANNEL,
        leftSpeed,
        LEFT_FRONT_INVERTED);

    Motor_Write(
        LEFT_REAR_IN1,
        LEFT_REAR_IN2,
        LEFT_REAR_PWM_CHANNEL,
        leftSpeed,
        LEFT_REAR_INVERTED);

    // Right Motors
    Motor_Write(
        RIGHT_FRONT_IN1,
        RIGHT_FRONT_IN2,
        RIGHT_FRONT_PWM_CHANNEL,
        rightSpeed,
        RIGHT_FRONT_INVERTED);

    Motor_Write(
        RIGHT_REAR_IN1,
        RIGHT_REAR_IN2,
        RIGHT_REAR_PWM_CHANNEL,
        rightSpeed,
        RIGHT_REAR_INVERTED);
}

// ==========================================
// Stop Car
// ==========================================

void Car_Stop()
{
    Car_Move(0, 0);
}