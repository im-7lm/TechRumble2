#include "Controller.h"
#include <PS4Controller.h>

// #define PS4_MAC "ec:64:c9:7b:78:42"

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

    controllerData.carX = PS4.RStickX();
    controllerData.carY = PS4.RStickY();

    controllerData.carLeftX = PS4.LStickX();
    controllerData.carLeftY = PS4.LStickY();

    controllerData.baseLeft = PS4.Left();
    controllerData.baseRight = PS4.Right();

    controllerData.shoulderUp = PS4.Up();
    controllerData.shoulderDown = PS4.Down();

    controllerData.gripperOpen = PS4.R2();
    controllerData.gripperClose = PS4.R1();

    controllerData.modeButton = PS4.Options();
    controllerData.startButton = PS4.Cross();
    controllerData.stopButton = PS4.Circle();
    controllerData.testButton = PS4.Triangle();
}

ControllerData Controller_GetData()
{
    return controllerData;
}