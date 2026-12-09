#include <Arduino.h>

#include "Controller.h"
#include "Car.h"
#include "ModeManager.h"
#include "Maze.h"

void setup()
{
  Serial.begin(115200);

  Controller_Init();
  Car_Init();

  Maze_Init();
  ModeManager_Init();

  Serial.println("TechRumble Controller Ready!");
}

void loop()
{
  Controller_Update();

  ModeManager_Update();
}
