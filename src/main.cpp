#include <Arduino.h>
// #include "Controller.h"
// #include "Arm.h"
// #include "Car.h"
// #include "ModeManager.h"

#include "Maze.h"

void setup()
{
  Serial.begin(115200);

  // Controller_Init();
  // Car_Init();
  // Arm_Init();

  // ModeManager_Init();

  Serial.println("TechRumble System Started!");
}

void loop()
{
  // Controller_Update();
  // ModeManager_Update();

  // ControllerData input = Controller_GetData();

  // Arm_Update(input);

  // Arm_ApplyOutputs();

  // Car_Move(input.carrX, input.carrY);
}