#ifndef MAZE_H
#define MAZE_H

#include <Arduino.h>

// The two competition lanes are mirrored.
enum MazeRobot
{
    MAZE_ROBOT_A,
    MAZE_ROBOT_B
};

// Public state of the maze navigation module.
enum MazeStatus
{
    MAZE_IDLE,
    MAZE_NAVIGATING_TO_LOADING,
    MAZE_WAITING_FOR_LOADING,
    MAZE_NAVIGATING_TO_EXIT,
    MAZE_FINISHED,
    MAZE_ERROR
};

struct MazeDistances
{
    float left;
    float front;
    float right;
};

void Maze_Init();

// Starts navigation for the selected competition lane.
void Maze_Start(MazeRobot robot);

// Must be called repeatedly while the maze mode is running.
void Maze_Update();

// Call after the robot has been manually positioned/loaded in the Loading Zone.
void Maze_ResumeAfterLoading();

// Call when the exit is positively detected (for example, by the line follower).
void Maze_NotifyExitReached();

void Maze_Stop();
MazeStatus Maze_GetStatus();

// Existing ultrasonic helper functions are kept available.
MazeDistances Maze_ReadDistances();
void Maze_PrintDistances();

#endif
