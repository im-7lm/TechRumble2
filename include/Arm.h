#ifndef ARM_H
#define ARM_H

#include <Arduino.h>
#include "Controller.h"

void Arm_Init();
void Arm_Update(ControllerData input);
void Arm_ApplyOutputs();
void Arm_Test();

#endif