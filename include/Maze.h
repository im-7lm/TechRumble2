#ifndef MAZE_H
#define MAZE_H

struct MazeDistances
{
    float left;
    float front;
    float right;
};

void Maze_Init();

MazeDistances Maze_ReadDistances();

void Maze_PrintDistances();

#endif