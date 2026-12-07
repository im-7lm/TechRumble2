#include "Maze.h"
#include "Car.h"

/* ================= SENSOR PINS ================= */

#define LEFT_TRIG_PIN 33
#define LEFT_ECHO_PIN 27

#define FRONT_TRIG_PIN 25
#define FRONT_ECHO_PIN 14

#define RIGHT_TRIG_PIN 26
#define RIGHT_ECHO_PIN 13

/* ================= SETTINGS ================= */

#define ECHO_TIMEOUT 25000UL
#define MAX_DISTANCE 200.0

#define CAR_SPEED 100
#define TURN_SPEED 100

#define TURN_90_MS 650
#define EXIT_FORWARD_MS 1000

#define SENSOR_INTERVAL_MS 80

/* ================= STATES ================= */

typedef enum
{
    MAZE_NAVIGATING,
    MAZE_TURNING,
    MAZE_EXIT_FORWARD,
    MAZE_EXIT_TURNING,
    MAZE_WAITING
} MazeState;

/* ================= VARIABLES ================= */

static MazeState currentState = MAZE_WAITING;

static MazeRobot selectedStart = MAZE_START_A;

static unsigned long stateStartTime = 0;
static unsigned long lastSensorRead = 0;

static bool mazeWasActive = false;
static bool resumePending = false;
static bool hasStartedOnce = false;

/* ================= DISTANCES ================= */

typedef struct
{
    float left;
    float front;
    float right;
} MazeDistances;

/* ================= ULTRASONIC ================= */

static float ReadDistance(int trigPin, int echoPin)
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    unsigned long duration = pulseIn(
        echoPin,
        HIGH,
        ECHO_TIMEOUT);

    if (duration == 0)
    {
        return MAX_DISTANCE;
    }

    float distance = duration * 0.0343 / 2.0;

    if (distance > MAX_DISTANCE)
    {
        distance = MAX_DISTANCE;
    }

    return distance;
}

static MazeDistances Maze_ReadDistances()
{
    MazeDistances distances;

    distances.left = ReadDistance(
        LEFT_TRIG_PIN,
        LEFT_ECHO_PIN);

    distances.front = ReadDistance(
        FRONT_TRIG_PIN,
        FRONT_ECHO_PIN);

    distances.right = ReadDistance(
        RIGHT_TRIG_PIN,
        RIGHT_ECHO_PIN);

    return distances;
}

/* ================= MOTOR CONTROL ================= */

static void Maze_MoveForward()
{
    Car_Move(CAR_SPEED, CAR_SPEED);
}

static void Maze_TurnLeft()
{
    Car_Move(-TURN_SPEED, TURN_SPEED);
}

static void Maze_TurnRight()
{
    Car_Move(TURN_SPEED, -TURN_SPEED);
}

/* ================= NAVIGATION ================= */

static void Maze_Navigate()
{
    if (millis() - lastSensorRead < SENSOR_INTERVAL_MS)
    {
        return;
    }

    lastSensorRead = millis();

    MazeDistances distances = Maze_ReadDistances();

    Serial.print("Left: ");
    Serial.print(distances.left);

    Serial.print(" | Front: ");
    Serial.print(distances.front);

    Serial.print(" | Right: ");
    Serial.println(distances.right);

    // Continue forward if front has the greatest distance
    if (
        distances.front >= distances.left &&
        distances.front >= distances.right)
    {
        Maze_MoveForward();
        return;
    }

    // Turn left if left has the greatest distance
    if (
        distances.left > distances.front &&
        distances.left > distances.right)
    {
        Car_Stop();

        Maze_TurnLeft();

        currentState = MAZE_TURNING;
        stateStartTime = millis();

        Serial.println("Turning LEFT");

        return;
    }

    // Turn right if right has the greatest distance
    if (
        distances.right > distances.front &&
        distances.right > distances.left)
    {
        Car_Stop();

        Maze_TurnRight();

        currentState = MAZE_TURNING;
        stateStartTime = millis();

        Serial.println("Turning RIGHT");

        return;
    }

    Maze_MoveForward();
}

/* ================= NORMAL TURN ================= */

static void Maze_HandleTurning()
{
    if (millis() - stateStartTime >= TURN_90_MS)
    {
        Car_Stop();

        currentState = MAZE_NAVIGATING;
        lastSensorRead = millis();

        Serial.println("Turn completed");
    }
}

/* ================= LOADING ZONE EXIT ================= */

static void Maze_StartExitManeuver()
{
    Car_Stop();

    currentState = MAZE_EXIT_FORWARD;
    stateStartTime = millis();

    Maze_MoveForward();

    Serial.println("Starting Loading Zone exit maneuver");
}

static void Maze_HandleExitForward()
{
    if (millis() - stateStartTime >= EXIT_FORWARD_MS)
    {
        Car_Stop();

        stateStartTime = millis();

        currentState = MAZE_EXIT_TURNING;

        if (selectedStart == MAZE_START_A)
        {
            Maze_TurnLeft();

            Serial.println("Exit: Turning LEFT (Route A)");
        }
        else
        {
            Maze_TurnRight();

            Serial.println("Exit: Turning RIGHT (Route B)");
        }
    }
}

static void Maze_HandleExitTurning()
{
    if (millis() - stateStartTime >= TURN_90_MS)
    {
        Car_Stop();

        currentState = MAZE_NAVIGATING;
        lastSensorRead = millis();

        Serial.println("Exit maneuver completed");

        Serial.println("Maze navigation resumed");
    }
}

/* ================= INITIALIZATION ================= */

void Maze_Init()
{
    pinMode(LEFT_TRIG_PIN, OUTPUT);
    pinMode(LEFT_ECHO_PIN, INPUT);

    pinMode(FRONT_TRIG_PIN, OUTPUT);
    pinMode(FRONT_ECHO_PIN, INPUT);

    pinMode(RIGHT_TRIG_PIN, OUTPUT);
    pinMode(RIGHT_ECHO_PIN, INPUT);

    Car_Stop();

    currentState = MAZE_WAITING;

    selectedStart = MAZE_START_A;

    mazeWasActive = false;
    resumePending = false;
    hasStartedOnce = false;

    Serial.println("Maze initialized");
}

/* ================= STOP ================= */

void Maze_Stop()
{
    Car_Stop();

    currentState = MAZE_WAITING;

    mazeWasActive = false;
    resumePending = false;
    hasStartedOnce = false;
}

/* ================= MAIN UPDATE ================= */

void Maze_Update(
    ControllerData controller,
    bool mazeModeActive,
    bool manualModeActive,
    MazeRobot route)
{
    // Keep the selected route updated
    selectedStart = route;

    // Maze mode is inactive
    if (!mazeModeActive)
    {
        // Remember that the robot entered Manual Mode
        // after previously running Maze Mode.
        if (mazeWasActive && manualModeActive)
        {
            resumePending = true;

            Serial.println("Maze paused for Manual Mode");
        }

        mazeWasActive = false;

        Car_Stop();

        return;
    }

    // Detect entering Maze Mode
    if (!mazeWasActive)
    {
        mazeWasActive = true;

        // First Maze run
        if (!hasStartedOnce)
        {
            hasStartedOnce = true;

            currentState = MAZE_NAVIGATING;
            lastSensorRead = millis();

            Serial.println("Maze Started");

            return;
        }

        // Returning from Manual Mode
        if (resumePending)
        {
            resumePending = false;

            Maze_StartExitManeuver();

            return;
        }
    }

    // Execute current state
    switch (currentState)
    {
    case MAZE_NAVIGATING:
        Maze_Navigate();
        break;

    case MAZE_TURNING:
        Maze_HandleTurning();
        break;

    case MAZE_EXIT_FORWARD:
        Maze_HandleExitForward();
        break;

    case MAZE_EXIT_TURNING:
        Maze_HandleExitTurning();
        break;

    case MAZE_WAITING:
        Car_Stop();
        break;
    }
}