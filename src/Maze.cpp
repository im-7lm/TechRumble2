#include <Arduino.h>
#include "Maze.h"
#include "Car.h"

// ==========================================
// Ultrasonic Pins
// ==========================================
#define LEFT_TRIG_PIN 33
#define LEFT_ECHO_PIN 27

#define FRONT_TRIG_PIN 25
#define FRONT_ECHO_PIN 14

#define RIGHT_TRIG_PIN 26
#define RIGHT_ECHO_PIN 13

// ==========================================
// Navigation tuning values
// These are initial software values and MUST be calibrated on the real maze.
// ==========================================
#define ECHO_TIMEOUT 25000UL

#define FRONT_WALL_DISTANCE_CM 22.0f
#define FRONT_CLEAR_DISTANCE_CM 32.0f
#define SIDE_OPEN_DISTANCE_CM 45.0f
#define SIDE_TARGET_DISTANCE_CM 12.0f

#define MAZE_FORWARD_SPEED 110
#define MAZE_TURN_SPEED 100
#define MAZE_MAX_CORRECTION 35
#define MAZE_STEERING_KP 2.0f

#define TURN_TIMEOUT_MS 2200UL
#define LOADING_CONFIRMATION_COUNT 3
#define TURN_CLEAR_CONFIRMATION_COUNT 2

// ==========================================
// Internal states
// ==========================================
enum MazeMotionState
{
    MOTION_DRIVING,
    MOTION_TURNING
};

enum MazeTurnDirection
{
    TURN_LEFT,
    TURN_RIGHT
};

static MazeRobot selectedRobot = MAZE_ROBOT_A;
static MazeStatus mazeStatus = MAZE_IDLE;
static MazeMotionState motionState = MOTION_DRIVING;
static MazeTurnDirection turnDirection = TURN_LEFT;

static unsigned long turnStartTime = 0;
static uint8_t loadingOpenCount = 0;
static uint8_t turnClearCount = 0;

// ==========================================
// Ultrasonic low-level reading
// ==========================================
static float Ultrasonic_ReadDistance(uint8_t trigPin, uint8_t echoPin)
{
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    unsigned long duration = pulseIn(echoPin, HIGH, ECHO_TIMEOUT);

    if (duration == 0)
        return -1.0f;

    return (duration * 0.0343f) / 2.0f;
}

// A missing echo is treated as open space for navigation.
// This assumption must be checked with the actual sensor model and test track.
static bool IsOpen(float distance, float openThreshold)
{
    return (distance < 0.0f || distance > openThreshold);
}

static bool IsWall(float distance, float wallThreshold)
{
    return (distance >= 0.0f && distance <= wallThreshold);
}

// ==========================================
// Motor/navigation helpers
// ==========================================
static void Maze_BeginTurn(MazeTurnDirection direction)
{
    turnDirection = direction;
    motionState = MOTION_TURNING;
    turnStartTime = millis();
    turnClearCount = 0;
}

static void Maze_UpdateTurn(const MazeDistances &distances)
{
    if (turnDirection == TURN_RIGHT)
        Car_Move(MAZE_TURN_SPEED, -MAZE_TURN_SPEED);
    else
        Car_Move(-MAZE_TURN_SPEED, MAZE_TURN_SPEED);

    // Stop the turn only after the front sensor repeatedly sees clear space.
    if (IsOpen(distances.front, FRONT_CLEAR_DISTANCE_CM))
        turnClearCount++;
    else
        turnClearCount = 0;

    if (turnClearCount >= TURN_CLEAR_CONFIRMATION_COUNT)
    {
        Car_Stop();
        motionState = MOTION_DRIVING;
        turnClearCount = 0;
        loadingOpenCount = 0;
        return;
    }

    if (millis() - turnStartTime >= TURN_TIMEOUT_MS)
    {
        Car_Stop();
        mazeStatus = MAZE_ERROR;
        Serial.println("MAZE ERROR: Turn timeout");
    }
}

static void Maze_DriveCorridor(const MazeDistances &distances)
{
    float correction = 0.0f;
    bool leftValid = distances.left >= 0.0f;
    bool rightValid = distances.right >= 0.0f;

    // Keep the robot approximately centered when both side walls are visible.
    if (leftValid && rightValid &&
        !IsOpen(distances.left, SIDE_OPEN_DISTANCE_CM) &&
        !IsOpen(distances.right, SIDE_OPEN_DISTANCE_CM))
    {
        correction = (distances.right - distances.left) * MAZE_STEERING_KP;
    }
    // If only the left wall is visible, keep a fixed gap from it.
    else if (leftValid && !IsOpen(distances.left, SIDE_OPEN_DISTANCE_CM))
    {
        correction = (SIDE_TARGET_DISTANCE_CM - distances.left) * MAZE_STEERING_KP;
    }
    // If only the right wall is visible, keep a fixed gap from it.
    else if (rightValid && !IsOpen(distances.right, SIDE_OPEN_DISTANCE_CM))
    {
        correction = (distances.right - SIDE_TARGET_DISTANCE_CM) * MAZE_STEERING_KP;
    }

    correction = constrain(correction,
                           (float)-MAZE_MAX_CORRECTION,
                           (float)MAZE_MAX_CORRECTION);

    int leftSpeed = MAZE_FORWARD_SPEED + (int)correction;
    int rightSpeed = MAZE_FORWARD_SPEED - (int)correction;

    Car_Move(leftSpeed, rightSpeed);
}

// ==========================================
// Public initialization and control
// ==========================================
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

    mazeStatus = MAZE_IDLE;
    motionState = MOTION_DRIVING;
    loadingOpenCount = 0;
    turnClearCount = 0;

    Car_Stop();
}

void Maze_Start(MazeRobot robot)
{
    selectedRobot = robot;
    mazeStatus = MAZE_NAVIGATING_TO_LOADING;
    motionState = MOTION_DRIVING;
    loadingOpenCount = 0;
    turnClearCount = 0;

    Car_Stop();

    Serial.print("Maze started: Robot ");
    Serial.println(selectedRobot == MAZE_ROBOT_A ? "A" : "B");
}

void Maze_Update()
{
    if (mazeStatus != MAZE_NAVIGATING_TO_LOADING &&
        mazeStatus != MAZE_NAVIGATING_TO_EXIT)
    {
        return;
    }

    MazeDistances distances = Maze_ReadDistances();

    if (motionState == MOTION_TURNING)
    {
        Maze_UpdateTurn(distances);
        return;
    }

    bool frontBlocked = IsWall(distances.front, FRONT_WALL_DISTANCE_CM);
    bool leftOpen = IsOpen(distances.left, SIDE_OPEN_DISTANCE_CM);
    bool rightOpen = IsOpen(distances.right, SIDE_OPEN_DISTANCE_CM);

    // The central Loading Zone is the only intentionally widened T-shaped area
    // shown in the supplied track drawing. Confirm it over multiple readings.
    if (leftOpen && rightOpen)
        loadingOpenCount++;
    else
        loadingOpenCount = 0;

    if (mazeStatus == MAZE_NAVIGATING_TO_LOADING &&
        loadingOpenCount >= LOADING_CONFIRMATION_COUNT)
    {
        Car_Stop();
        mazeStatus = MAZE_WAITING_FOR_LOADING;
        loadingOpenCount = 0;
        Serial.println("Loading Zone detected. Waiting for manual loading.");
        return;
    }

    if (frontBlocked)
    {
        // At a normal bend, only one side should open. A/B mirroring is handled
        // automatically because the sensor readings determine the turn direction.
        if (leftOpen && !rightOpen)
            Maze_BeginTurn(TURN_LEFT);
        else if (rightOpen && !leftOpen)
            Maze_BeginTurn(TURN_RIGHT);
        else
        {
            Car_Stop();
            mazeStatus = MAZE_ERROR;
            Serial.println("MAZE ERROR: Cannot determine the next corridor direction");
        }

        return;
    }

    Maze_DriveCorridor(distances);
}

void Maze_ResumeAfterLoading()
{
    if (mazeStatus != MAZE_WAITING_FOR_LOADING)
        return;

    // The robot is expected to be manually positioned facing the outgoing path.
    mazeStatus = MAZE_NAVIGATING_TO_EXIT;
    motionState = MOTION_DRIVING;
    loadingOpenCount = 0;
    turnClearCount = 0;

    Car_Stop();
    Serial.println("Leaving Loading Zone: autonomous navigation resumed.");
}

void Maze_NotifyExitReached()
{
    if (mazeStatus != MAZE_NAVIGATING_TO_EXIT)
        return;

    Car_Stop();
    mazeStatus = MAZE_FINISHED;
    Serial.println("Maze completed: Exit reached.");
}

void Maze_Stop()
{
    Car_Stop();
    mazeStatus = MAZE_IDLE;
    motionState = MOTION_DRIVING;
    loadingOpenCount = 0;
    turnClearCount = 0;
}

MazeStatus Maze_GetStatus()
{
    return mazeStatus;
}

// ==========================================
// Existing ultrasonic public functions
// ==========================================
MazeDistances Maze_ReadDistances()
{
    MazeDistances distances;

    distances.left = Ultrasonic_ReadDistance(LEFT_TRIG_PIN, LEFT_ECHO_PIN);
    delay(60);

    distances.front = Ultrasonic_ReadDistance(FRONT_TRIG_PIN, FRONT_ECHO_PIN);
    delay(60);

    distances.right = Ultrasonic_ReadDistance(RIGHT_TRIG_PIN, RIGHT_ECHO_PIN);

    return distances;
}

void Maze_PrintDistances()
{
    MazeDistances distances = Maze_ReadDistances();

    Serial.print("Left: ");
    if (distances.left < 0.0f)
        Serial.print("No Echo");
    else
        Serial.print(distances.left);

    Serial.print(" cm | Front: ");
    if (distances.front < 0.0f)
        Serial.print("No Echo");
    else
        Serial.print(distances.front);

    Serial.print(" cm | Right: ");
    if (distances.right < 0.0f)
        Serial.print("No Echo");
    else
        Serial.print(distances.right);

    Serial.println(" cm");
}
