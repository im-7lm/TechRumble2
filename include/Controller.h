#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <Arduino.h>

typedef struct
{
    int8_t carX;
    int8_t carY;

    int8_t carLeftX;
    int8_t carRightY;

    bool baseLeft;
    bool baseRight;

    bool shoulderUp;
    bool shoulderDown;

    bool gripperOpen;
    bool gripperClose;

    bool modeButton;
    bool startButton;
    bool stopButton;
    bool testButton;

    bool connected;

} ControllerData;

void Controller_Init();
void Controller_Update();
ControllerData Controller_GetData();

#endif