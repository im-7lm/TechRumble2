#include "ModeManager.h"
#include "Controller.h"
#include "Car.h"
#include "ManualMode.h"

// Current Robot Mode
static RobotMode currentMode = MODE_MANUAL;

// Button States
static bool previousModeButton = false;
static bool previousStartButton = false;

// Autonomous Mode State
static bool autonomousRunning = false;

void ModeManager_Init()
{
    currentMode = MODE_MANUAL;

    autonomousRunning = false;

    previousModeButton = false;
    previousStartButton = false;

    Car_Stop();

    ManualMode_Init();
}

void ModeManager_Update()
{
    ControllerData input = Controller_GetData();

    // Stop everything if controller is disconnected
    if (!input.connected)
    {
        Car_Stop();

        autonomousRunning = false;

        previousModeButton = false;
        previousStartButton = false;

        return;
    }

    // Detect OPTIONS button press
    bool modePressed = input.modeButton && !previousModeButton;

    if (modePressed)
    {
        Car_Stop();

        autonomousRunning = false;

        switch (currentMode)
        {
        case MODE_MANUAL:
            currentMode = MODE_LINE_FOLLOWER;
            break;

        case MODE_LINE_FOLLOWER:
            currentMode = MODE_MAZE_SOLVER;
            break;

        case MODE_MAZE_SOLVER:
            currentMode = MODE_MANUAL;
            ManualMode_Init();
            break;
        }
    }

    // Detect CROSS button press
    bool startPressed = input.startButton && !previousStartButton;

    if (startPressed && currentMode != MODE_MANUAL)
    {
        autonomousRunning = true;
    }

    // Stop current mode
    if (input.stopButton)
    {
        autonomousRunning = false;
        Car_Stop();
    }

    // Update current mode
    switch (currentMode)
    {
    case MODE_MANUAL:

        if (!input.stopButton)
            ManualMode_Update();

        break;

    case MODE_LINE_FOLLOWER:

        // LineFollower_Update() will be added later.

        break;

    case MODE_MAZE_SOLVER:

        // MazeSolver_Update() will be added later.

        break;
    }

    // Save current button states
    previousModeButton = input.modeButton;
    previousStartButton = input.startButton;
}