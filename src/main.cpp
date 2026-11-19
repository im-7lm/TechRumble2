#include <Arduino.h>
#include "Controller.h"
#include "Arm.h"

void setup()
{
  Serial.begin(115200);

  Controller_Init();

  Serial.println("TechRumble System Started!");
}

void loop()
{
  Controller_Update();

  ControllerData input = Controller_GetData();

  Arm_Update(input);
}