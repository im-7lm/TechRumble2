#ifndef RGB_LED_H
#define RGB_LED_H

#include <Arduino.h>
#include "ModeManager.h"

void RGBLed_Init();

void RGBLed_Update(RobotMode mode, bool isRunning);

#endif