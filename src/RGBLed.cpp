#include "RGBLed.h"

// RGB LED Pins
#define RED_PIN 5
#define GREEN_PIN 18
#define BLUE_PIN 19

// LED Configuration
#define COMMON_ANODE false

#define BLINK_INTERVAL 500

static unsigned long previousBlinkTime = 0;
static bool ledState = false;

static void RGBLed_Write(bool red, bool green, bool blue)
{
    if (COMMON_ANODE)
    {
        red = !red;
        green = !green;
        blue = !blue;
    }

    digitalWrite(RED_PIN, red);
    digitalWrite(GREEN_PIN, green);
    digitalWrite(BLUE_PIN, blue);
}

void RGBLed_Init()
{
    pinMode(RED_PIN, OUTPUT);
    pinMode(GREEN_PIN, OUTPUT);
    pinMode(BLUE_PIN, OUTPUT);

    RGBLed_Write(false, false, false);
}

void RGBLed_Update(RobotMode mode, bool isRunning)
{
    bool red = false;
    bool green = false;
    bool blue = false;

    // Select LED Color
    switch (mode)
    {
    case MODE_MANUAL:
        blue = true;
        break;

    case MODE_LINE_FOLLOWER:
        green = true;
        break;

    case MODE_MAZE_SOLVER:
        red = true;
        blue = true;
        break;
    }

    // Running: Static Color
    if (isRunning)
    {
        ledState = true;
        RGBLed_Write(red, green, blue);
        return;
    }

    // Ready: Blinking Color
    if (millis() - previousBlinkTime >= BLINK_INTERVAL)
    {
        previousBlinkTime = millis();
        ledState = !ledState;
    }

    if (ledState)
        RGBLed_Write(red, green, blue);
    else
        RGBLed_Write(false, false, false);
}