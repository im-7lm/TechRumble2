#include "ManualMode.h"
#include "Controller.h"
#include "Car.h"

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

    // D-Pad Control
    int throttle = 0;
    int steering = 0;

    if (input.carForward)
        throttle = MAX_SPEED;

    else if (input.carBackward)
        throttle = -MAX_SPEED;

    if (input.carTurnRight)
        steering = MAX_SPEED;

    else if (input.carTurnLeft)
        steering = -MAX_SPEED;

    // Calculate Motor Speeds
    int leftSpeed = throttle - steering;
    int rightSpeed = throttle + steering;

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