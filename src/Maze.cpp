#include "Maze.h"
#include "Car.h"

/* ================= SENSOR PINS ================= */

#define LEFT_TRIG_PIN 25
#define LEFT_ECHO_PIN 14

#define FRONT_TRIG_PIN 33
#define FRONT_ECHO_PIN 27

#define RIGHT_TRIG_PIN 26
#define RIGHT_ECHO_PIN 13

/* ================= SETTINGS ================= */

#define ECHO_TIMEOUT 25000UL

#define LEFT_SPEED 230
#define RIGHT_SPEED 230

#define LEFT_TURN_SPEED 200
#define RIGHT_TURN_SPEED 200

#define FRONT_STOP_CM 20

#define TURN_90_MS 1300
#define EXIT_FORWARD_MS 1000

#define SENSOR_INTERVAL_MS 100

/* ================= STATES ================= */

typedef enum
{
    MAZE_NAVIGATING,
    MAZE_TURNING,
    MAZE_EXIT_FORWARD,
    MAZE_EXIT_TURNING,
    MAZE_WAITING
} MazeState;

static MazeState currentState = MAZE_WAITING;

static MazeRobot selectedStart = MAZE_START_A;

static unsigned long stateStartTime = 0;
static unsigned long lastSensorRead = 0;

static bool mazeWasActive = false;
static bool resumePending = false;
static bool hasStartedOnce = false;

static bool turnLeft = false;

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
        return -1.0;

    return duration * 0.0343 / 2.0;
}

static MazeDistances Maze_ReadDistances()
{
    MazeDistances d;

    d.left = ReadDistance(LEFT_TRIG_PIN, LEFT_ECHO_PIN);
    delay(25);

    d.front = ReadDistance(FRONT_TRIG_PIN, FRONT_ECHO_PIN);
    delay(25);

    d.right = ReadDistance(RIGHT_TRIG_PIN, RIGHT_ECHO_PIN);

    Serial.print("LEFT: ");
    Serial.print(d.left);
    Serial.print(" | FRONT: ");
    Serial.print(d.front);
    Serial.print(" | RIGHT: ");
    Serial.println(d.right);

    return d;
}

/* ================= MOTOR CONTROL ================= */

// Forward direction
static void Maze_MoveForward()
{
    Car_Move(-LEFT_SPEED, -RIGHT_SPEED);
}

static void Maze_TurnLeft()
{
    Car_Move(LEFT_TURN_SPEED, -RIGHT_TURN_SPEED);
}

static void Maze_TurnRight()
{
    Car_Move(-LEFT_TURN_SPEED, RIGHT_TURN_SPEED);
}

/* ================= NAVIGATION ================= */

static void Maze_Navigate()
{
    if (millis() - lastSensorRead < SENSOR_INTERVAL_MS)
        return;

    lastSensorRead = millis();

    MazeDistances d = Maze_ReadDistances();

    // Stop if front sensor has no valid reading
    if (d.front < 0)
    {
        Car_Stop();
        Serial.println("Front sensor error!");
        return;
    }

    // Front is blocked
    if (d.front < FRONT_STOP_CM)
    {
        Car_Stop();

        if (d.left < 0 && d.right < 0)
        {
            Serial.println("Side sensors error!");
            return;
        }

        if (d.left > d.right)
        {
            turnLeft = true;
            Maze_TurnLeft();
            Serial.println("TURN LEFT");
        }
        else
        {
            turnLeft = false;
            Maze_TurnRight();
            Serial.println("TURN RIGHT");
        }

        currentState = MAZE_TURNING;
        stateStartTime = millis();

        return;
    }

    // Front is clear
    Serial.println("MOVE FORWARD");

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

        Serial.println("TURN COMPLETED");
    }
}

/* ================= LOADING ZONE ================= */

static void Maze_StartExitManeuver()
{
    Car_Stop();

    stateStartTime = millis();
    currentState = MAZE_EXIT_TURNING;

    if (selectedStart == MAZE_START_A)
    {
        Maze_TurnLeft();
        Serial.println("RETURN FROM MANUAL: TURN LEFT (Route A)");
    }
    else
    {
        Maze_TurnRight();
        Serial.println("RETURN FROM MANUAL: TURN RIGHT (Route B)");
    }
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
            Serial.println("EXIT: LEFT - ROUTE A");
        }
        else
        {
            Maze_TurnRight();
            Serial.println("EXIT: RIGHT - ROUTE B");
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

        Serial.println("EXIT COMPLETED");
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

    digitalWrite(LEFT_TRIG_PIN, LOW);
    digitalWrite(FRONT_TRIG_PIN, LOW);
    digitalWrite(RIGHT_TRIG_PIN, LOW);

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
    selectedStart = route;

    if (!mazeModeActive)
    {
        if (mazeWasActive && manualModeActive)
        {
            resumePending = true;
            mazeWasActive = false;

            Serial.println("Maze paused for Manual Mode");
        }

        return;
    }

    if (!mazeWasActive)
    {
        mazeWasActive = true;

        if (!hasStartedOnce)
        {
            hasStartedOnce = true;

            currentState = MAZE_NAVIGATING;
            lastSensorRead = millis();

            Serial.println("MAZE STARTED");
            return;
        }

        if (resumePending)
        {
            resumePending = false;
            Maze_StartExitManeuver();
            return;
        }
    }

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