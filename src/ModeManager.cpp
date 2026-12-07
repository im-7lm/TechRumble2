#include "ModeManager.h"

#include "Controller.h"
#include "Car.h"
#include "ManualMode.h"
#include "LineFollower.h"
#include "RGBLed.h"
#include "Maze.h"

static RobotMode currentMode = MODE_MANUAL;

static bool modeRunning = false;

static bool previousModeButton = false;
static bool previousStartButton = false;
static bool previousRouteSelectButton = false;

// Default route is A
static bool selectedRouteB = false;

/* ================= MODE NAME ================= */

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

/* ================= STATUS ================= */

static void ModeManager_PrintStatus()
{
    Serial.println("-------------------------");

    Serial.print("Current Mode: ");
    Serial.println(ModeManager_GetModeName());

    if (currentMode == MODE_MAZE_SOLVER)
    {
        Serial.print("Selected Route: ");
        Serial.println(selectedRouteB ? "B" : "A");
    }

    Serial.print("Status: ");

    if (modeRunning)
        Serial.println("RUNNING");
    else
        Serial.println("READY");

    Serial.println("-------------------------");
}

/* ================= NEXT MODE ================= */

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

/* ================= INITIALIZATION ================= */

void ModeManager_Init()
{
    currentMode = MODE_MANUAL;

    modeRunning = false;

    previousModeButton = false;
    previousStartButton = false;
    previousRouteSelectButton = false;

    selectedRouteB = false;

    Car_Stop();

    ManualMode_Init();
    LineFollower_Init();

    RGBLed_Init();
    RGBLed_Update(currentMode, modeRunning);

    ModeManager_PrintStatus();
}

/* ================= ROUTE SELECTION ================= */

bool ModeManager_IsMazeRouteBSelected()
{
    return selectedRouteB;
}

/* ================= UPDATE ================= */

void ModeManager_Update()
{
    ControllerData input = Controller_GetData();

    // Controller disconnected
    if (!input.connected)
    {
        Car_Stop();

        modeRunning = false;

        previousModeButton = false;
        previousStartButton = false;
        previousRouteSelectButton = false;

        Maze_Update(
            input,
            false,
            false,
            selectedRouteB ? MAZE_START_B : MAZE_START_A);

        RGBLed_Update(currentMode, modeRunning);

        return;
    }

    // Detect button presses
    bool modePressed =
        input.modeButton && !previousModeButton;

    bool startPressed =
        input.startButton && !previousStartButton;

    bool routeSelectPressed =
        input.routeSelectButton && !previousRouteSelectButton;

    // Emergency Stop (Share)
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

    // Select Maze route
    else if (
        routeSelectPressed &&
        currentMode == MODE_MAZE_SOLVER &&
        !modeRunning)
    {
        selectedRouteB = !selectedRouteB;

        Car_Stop();

        Serial.print("Selected Maze Route: ");
        Serial.println(selectedRouteB ? "B" : "A");

        ModeManager_PrintStatus();
    }

    // Change Mode (Options)
    else if (modePressed)
    {
        Car_Stop();

        modeRunning = false;

        ModeManager_NextMode();

        ModeManager_PrintStatus();
    }

    // Start selected mode (Cross)
    else if (startPressed && !modeRunning)
    {
        modeRunning = true;

        Serial.println("MODE STARTED!");

        ModeManager_PrintStatus();
    }

    /* ================= MAZE UPDATE ================= */

    bool mazeModeActive =
        (currentMode == MODE_MAZE_SOLVER && modeRunning);

    bool manualModeActive =
        (currentMode == MODE_MANUAL);

    Maze_Update(
        input,
        mazeModeActive,
        manualModeActive,
        selectedRouteB ? MAZE_START_B : MAZE_START_A);

    /* ================= EXECUTE MODE ================= */

    if (modeRunning)
    {
        switch (currentMode)
        {
        case MODE_MANUAL:

            ManualMode_Update();

            break;

        case MODE_LINE_FOLLOWER:

            LineFollower_Update();

            break;

        case MODE_MAZE_SOLVER:

            // Maze_Update() already called above.

            break;
        }
    }
    else
    {
        Car_Stop();
    }

    // Update RGB LED
    RGBLed_Update(currentMode, modeRunning);

    // Save button states
    previousModeButton = input.modeButton;
    previousStartButton = input.startButton;
    previousRouteSelectButton = input.routeSelectButton;
}