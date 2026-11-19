#ifndef CAR_H
#define CAR_H

#include <Arduino.h>

void Car_Init();

void Car_Move(int leftSpeed, int rightSpeed);

void Car_Stop();

#endif