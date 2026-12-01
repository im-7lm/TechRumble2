#include <Arduino.h>
#include <PS4Controller.h>

#define PS4_MAC "90:cd:b6:fa:69:e0"

void setup()
{
  Serial.begin(115200);

  PS4.begin(PS4_MAC);
  Serial.println("Waiting for PS4 Controller...");
}

void loop()
{
  static bool previousState = false;

  bool connected = PS4.isConnected();

  if (connected != previousState)
  {
    previousState = connected;

    if (connected)
    {
      Serial.println("CONNECTED!");
    }
    else
    {
      Serial.println("DISCONNECTED!");
    }
  }

  if (connected)
  {
    Serial.printf("X: %d | Y: %d\n",
                  PS4.RStickX(),
                  PS4.RStickY());
  }

  delay(100);
}