#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <Arduino.h>

typedef struct
{
    // Car Joysticks
    int8_t carX;
    int8_t carY;

    int8_t carLeftX;
    int8_t carLeftY;

    // Car D-Pad Controls
    bool carForward;
    bool carBackward;
    bool carTurnLeft;
    bool carTurnRight;

    // Arm Base
    bool baseLeft;
    bool baseRight;

    // Arm Shoulder
    bool shoulderUp;
    bool shoulderDown;

    // Arm Gripper
    bool gripperOpen;
    bool gripperClose;

    // System Controls
    bool modeButton;
    bool startButton;
    bool stopButton;
    bool routeSelectButton;

    bool connected;

} ControllerData;

void Controller_Init();
void Controller_Update();
ControllerData Controller_GetData();

#endif