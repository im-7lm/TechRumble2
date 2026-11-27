#include <Arduino.h>

#include "LineFollower.h"
#include "Car.h"

// =================================================
//                  CONFIGURATION
// =================================================

// IR Sensor Pins (Left to Right)

// * Read 1 when nothing is infront of it and 0 when there is an object infront of it
#define S1_PIN 36
#define S2_PIN 39
#define S3_PIN 34
#define S4_PIN 35
#define S5_PIN 32

// Sensor Logic
#define BLACK HIGH

// Sensor Weights
const int SENSOR_WEIGHTS[5] = {-2, -1, 0, 1, 2};

// PID Constants
float KP = 30.0;
float KI = 20;
float KD = 0.0;

// Motor Configuration
#define BASE_SPEED 100
#define MAX_SPEED 255

// Control Configuration
#define CONTROL_INTERVAL 10

// Integral Limit (Anti-Windup)
#define INTEGRAL_LIMIT 50.0

// =================================================
//                  INTERNAL VARIABLES
// =================================================

static float error = 0.0;
static float previousError = 0.0;
static float integral = 0.0;

static unsigned long previousTime = 0;

// =================================================
//                  HELPER FUNCTIONS
// =================================================

static int ClampSpeed(int speed)
{
    return constrain(speed, -MAX_SPEED, MAX_SPEED);
}

// =================================================
//                  INITIALIZATION
// =================================================

void LineFollower_Init()
{
    pinMode(S1_PIN, INPUT);
    pinMode(S2_PIN, INPUT);
    pinMode(S3_PIN, INPUT);
    pinMode(S4_PIN, INPUT);
    pinMode(S5_PIN, INPUT);

    error = 0;
    previousError = 0;
    integral = 0;

    previousTime = millis();

    Car_Stop();
}

// =================================================
//                  SENSOR READING
// =================================================

static void ReadSensors(bool sensors[])
{
    sensors[0] = (digitalRead(S1_PIN) == BLACK);
    sensors[1] = (digitalRead(S2_PIN) == BLACK);
    sensors[2] = (digitalRead(S3_PIN) == BLACK);
    sensors[3] = (digitalRead(S4_PIN) == BLACK);
    sensors[4] = (digitalRead(S5_PIN) == BLACK);
}

// =================================================
//                  ERROR CALCULATION
// =================================================

static bool CalculateError(bool sensors[])
{
    int weightedSum = 0;
    int activeSensors = 0;

    for (int i = 0; i < 5; i++)
    {
        if (sensors[i])
        {
            weightedSum += SENSOR_WEIGHTS[i];
            activeSensors++;
        }
    }

    if (activeSensors == 0)
    {
        return false;
    }

    error = (float)weightedSum / activeSensors;

    return true;
}

// =================================================
//                  PID CALCULATION
// =================================================

static float CalculatePID(float deltaTime, bool lineDetected)
{
    float P = KP * error;

    if (!lineDetected)
    {
        return P;
    }

    integral += error * deltaTime;

    integral = constrain(
        integral,
        -INTEGRAL_LIMIT,
        INTEGRAL_LIMIT);

    float I = KI * integral;

    float derivative = (error - previousError) / deltaTime;

    float D = KD * derivative;

    return P + I + D;
}

// =================================================
//                  MOTOR CONTROL
// =================================================

static void ApplyMotorSpeed(float correction)
{
    int leftSpeed = BASE_SPEED + correction;
    int rightSpeed = BASE_SPEED - correction;

    leftSpeed = ClampSpeed(leftSpeed);
    rightSpeed = ClampSpeed(rightSpeed);

    Car_Move(leftSpeed, rightSpeed);
}

// =================================================
//                  MAIN UPDATE
// =================================================

void LineFollower_Update()
{
    unsigned long currentTime = millis();

    if (currentTime - previousTime < CONTROL_INTERVAL)
        return;

    float deltaTime = (currentTime - previousTime) / 1000.0;

    previousTime = currentTime;

    bool sensors[5];

    ReadSensors(sensors);

    bool lineDetected = CalculateError(sensors);

    float correction = CalculatePID(deltaTime, lineDetected);

    ApplyMotorSpeed(correction);

    if (lineDetected)
    {
        previousError = error;
    }
}