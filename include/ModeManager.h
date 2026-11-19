#ifndef MODE_MANAGER_H
#define MODE_MANAGER_H

#include <Arduino.h>

enum RobotMode
{
    MODE_MANUAL,
    MODE_LINE_FOLLOWER,
    MODE_MAZE_SOLVER
};

void ModeManager_Init();
void ModeManager_Update();

#endif