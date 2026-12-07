#ifndef MAZE_H
#define MAZE_H

#include <Arduino.h>
#include "Controller.h"

typedef enum
{
    MAZE_START_A,
    MAZE_START_B
} MazeRobot;

void Maze_Init();

void Maze_Update(
    ControllerData controller,
    bool mazeModeActive,
    bool manualModeActive,
    MazeRobot selectedStart);

void Maze_Stop();

#endif