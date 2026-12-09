#include "Controller.h"
#include <PS4Controller.h>

#define PS4_MAC "90:cd:b6:fa:69:e0"

static ControllerData controllerData;

void Controller_Init()
{
    PS4.begin(PS4_MAC);
}

void Controller_Update()
{
    controllerData.connected = PS4.isConnected();

    if (!controllerData.connected)
    {
        controllerData = {};
        return;
    }

    // Car Joysticks
    controllerData.carX = PS4.RStickX();
    controllerData.carY = PS4.RStickY();

    controllerData.carLeftX = PS4.LStickX();
    controllerData.carLeftY = PS4.LStickY();

    // Car - D-Pad
    controllerData.carForward = PS4.Up();
    controllerData.carBackward = PS4.Down();
    controllerData.carTurnLeft = PS4.Left();
    controllerData.carTurnRight = PS4.Right();

    // Arm - Shoulder
    controllerData.shoulderUp = PS4.L1();
    controllerData.shoulderDown = PS4.L2();

    // Arm - Base
    controllerData.baseLeft = PS4.Square();
    controllerData.baseRight = PS4.Circle();

    // Arm - Gripper
    controllerData.gripperOpen = PS4.R2();  // R2
    controllerData.gripperClose = PS4.R1(); // R1

    // System Controls
    controllerData.modeButton = PS4.Options();
    controllerData.startButton = PS4.Cross();
    controllerData.stopButton = PS4.Share();
    controllerData.routeSelectButton = PS4.Triangle();
}

ControllerData Controller_GetData()
{
    return controllerData;
}