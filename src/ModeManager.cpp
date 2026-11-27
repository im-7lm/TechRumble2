#include "ModeManager.h"

#include "Controller.h"
#include "Car.h"
#include "ManualMode.h"
#include "RGBLed.h"

static RobotMode currentMode = MODE_MANUAL;

static bool modeRunning = false;

static bool previousModeButton = false;
static bool previousStartButton = false;

static const char *ModeManager_GetModeName()
{
    switch (currentMode)
    {
    case MODE_MANUAL:
        return "MANUAL";

    case MODE_LINE_FOLLOWER:
        return "LINE FOLLOWER";

    case MODE_MAZE_SOLVER:
        return "MAZE SOLVER";

    default:
        return "UNKNOWN";
    }
}

static void ModeManager_PrintStatus()
{
    Serial.println("-------------------------");

    Serial.print("Current Mode: ");
    Serial.println(ModeManager_GetModeName());

    Serial.print("Status: ");

    if (modeRunning)
        Serial.println("RUNNING");
    else
        Serial.println("READY");

    Serial.println("-------------------------");
}

static void ModeManager_NextMode()
{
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
        break;
    }
}

void ModeManager_Init()
{
    currentMode = MODE_MANUAL;
    modeRunning = false;

    previousModeButton = false;
    previousStartButton = false;

    Car_Stop();

    ManualMode_Init();

    RGBLed_Init();
    RGBLed_Update(currentMode, modeRunning);

    ModeManager_PrintStatus();
}

void ModeManager_Update()
{
    ControllerData input = Controller_GetData();

    // Controller Disconnected
    if (!input.connected)
    {
        Car_Stop();
        modeRunning = false;

        previousModeButton = false;
        previousStartButton = false;

        RGBLed_Update(currentMode, modeRunning);

        return;
    }

    // Detect Button Presses
    bool modePressed =
        input.modeButton && !previousModeButton;

    bool startPressed =
        input.startButton && !previousStartButton;

    // Emergency Stop
    if (input.stopButton)
    {
        if (modeRunning)
        {
            Car_Stop();
            modeRunning = false;

            Serial.println("MODE STOPPED!");

            ModeManager_PrintStatus();
        }
    }

    // Change Mode
    else if (modePressed)
    {
        Car_Stop();
        modeRunning = false;

        ModeManager_NextMode();

        ModeManager_PrintStatus();
    }

    // Start Selected Mode
    else if (startPressed && !modeRunning)
    {
        modeRunning = true;

        Serial.println("MODE STARTED!");

        ModeManager_PrintStatus();
    }

    // Execute Selected Mode
    if (modeRunning)
    {
        switch (currentMode)
        {
        case MODE_MANUAL:
            ManualMode_Update();
            break;

        case MODE_LINE_FOLLOWER:
            // LineFollower_Update() will be added later.
            break;

        case MODE_MAZE_SOLVER:
            // MazeSolver_Update() will be added later.
            break;
        }
    }
    else
    {
        Car_Stop();
    }

    // Update RGB LED
    RGBLed_Update(currentMode, modeRunning);

    // Save Button States
    previousModeButton = input.modeButton;
    previousStartButton = input.startButton;
}