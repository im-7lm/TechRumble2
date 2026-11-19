#include "ManualMode.h"
#include "Controller.h"
#include "Car.h"

// Joystick Configuration
#define JOYSTICK_DEADZONE 15

// Speed Configuration
#define MAX_SPEED 255

void ManualMode_Init()
{
    Car_Stop();
}

void ManualMode_Update()
{
    ControllerData input = Controller_GetData();

    // Stop if controller is disconnected
    if (!input.connected)
    {
        Car_Stop();
        return;
    }

    // Convert Joystick values
    int throttle = -input.carY;
    int steering = input.carX;

    // Apply Deadzone
    if (abs(throttle) < JOYSTICK_DEADZONE)
        throttle = 0;

    if (abs(steering) < JOYSTICK_DEADZONE)
        steering = 0;
    // Calculate Motor Speeds
    int leftSpeed = throttle + steering;
    int rightSpeed = throttle - steering;

    // Normalize Motor Speeds
    int maxSpeed = max(abs(leftSpeed), abs(rightSpeed));

    if (maxSpeed > MAX_SPEED)
    {
        leftSpeed = leftSpeed * MAX_SPEED / maxSpeed;
        rightSpeed = rightSpeed * MAX_SPEED / maxSpeed;
    }

    // Move Car
    Car_Move(leftSpeed, rightSpeed);
}