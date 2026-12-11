#include <Arduino.h>

#include "LineFollower.h"
#include "Car.h"

// =================================================
//                  CONFIGURATION
// =================================================

// IR Sensors (Left to Right)
#define S1_PIN 36
#define S2_PIN 39
#define S3_PIN 34
#define S4_PIN 35
#define S5_PIN 32

// Sensor Logic
#define BLACK HIGH

// Motor Speeds
#define BASE_SPEED 200
#define TURN_SPEED 170
#define SHARP_TURN_SPEED 210

static int lastDirection = 0;
// -1 = Left
//  1 = Right
//  0 = Straight

void LineFollower_Init()
{
    pinMode(S1_PIN, INPUT);
    pinMode(S2_PIN, INPUT);
    pinMode(S3_PIN, INPUT);
    pinMode(S4_PIN, INPUT);
    pinMode(S5_PIN, INPUT);

    lastDirection = 0;

    Serial.println("Line Follower Initialized");
}

void LineFollower_Update()
{
    bool s1 = (digitalRead(S1_PIN) == BLACK);
    bool s2 = (digitalRead(S2_PIN) == BLACK);
    bool s3 = (digitalRead(S3_PIN) == BLACK);
    bool s4 = (digitalRead(S4_PIN) == BLACK);
    bool s5 = (digitalRead(S5_PIN) == BLACK);

    if (s3)
    {
        Car_Move(-BASE_SPEED, -BASE_SPEED);
        lastDirection = 0;
    }

    else if (s2)
    {
        Car_Move(-TURN_SPEED, -BASE_SPEED);
        lastDirection = -1;
    }

    else if (s4)
    {
        Car_Move(-BASE_SPEED, -TURN_SPEED);
        lastDirection = 1;
    }

    else if (s1)
    {
        Car_Move(SHARP_TURN_SPEED, -SHARP_TURN_SPEED);
        lastDirection = -1;
    }

    else if (s5)
    {
        Car_Move(-SHARP_TURN_SPEED, SHARP_TURN_SPEED);
        lastDirection = 1;
    }

    else
    {
        if (lastDirection == -1)
        {
            Car_Move(SHARP_TURN_SPEED, -SHARP_TURN_SPEED);
        }
        else if (lastDirection == 1)
        {
            Car_Move(-SHARP_TURN_SPEED, SHARP_TURN_SPEED);
        }
        else
        {
            Car_Move(-BASE_SPEED, -BASE_SPEED);
        }
    }
}