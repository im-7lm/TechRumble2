#include <Arduino.h>
#include "Controller.h"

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

  if (input.connected)
  {
    Serial.print("Car X: ");
    Serial.print(input.carX);

    Serial.print(" | Car Y: ");
    Serial.println(input.carY);
  }

  delay(50);
}