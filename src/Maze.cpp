#include <Arduino.h>
#include "Maze.h"

// ==========================================
// Ultrasonic Pins
// ==========================================

// Left Ultrasonic
#define LEFT_TRIG_PIN 17
#define LEFT_ECHO_PIN 27

// Front Ultrasonic
#define FRONT_TRIG_PIN 18
#define FRONT_ECHO_PIN 4

// Right Ultrasonic
#define RIGHT_TRIG_PIN 19
#define RIGHT_ECHO_PIN 15

// ==========================================
// Configuration
// ==========================================

#define ECHO_TIMEOUT 25000UL

// ==========================================
// Read One Ultrasonic Sensor
// ==========================================

static float Ultrasonic_ReadDistance(
    uint8_t trigPin,
    uint8_t echoPin)
{
    // Send trigger pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigPin, LOW);

    // Read Echo pulse duration
    unsigned long duration = pulseIn(
        echoPin,
        HIGH,
        ECHO_TIMEOUT);

    // No Echo received
    if (duration == 0)
    {
        return -1.0;
    }

    // Convert duration to distance in cm
    float distance = duration * 0.0343 / 2.0;

    return distance;
}

// ==========================================
// Initialize Maze Sensors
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
}

// ==========================================
// Read All Distances
// ==========================================

MazeDistances Maze_ReadDistances()
{
    MazeDistances distances;

    distances.left = Ultrasonic_ReadDistance(
        LEFT_TRIG_PIN,
        LEFT_ECHO_PIN);

    delay(60);

    distances.front = Ultrasonic_ReadDistance(
        FRONT_TRIG_PIN,
        FRONT_ECHO_PIN);

    delay(60);

    distances.right = Ultrasonic_ReadDistance(
        RIGHT_TRIG_PIN,
        RIGHT_ECHO_PIN);

    return distances;
}

// ==========================================
// Print Distances
// ==========================================

void Maze_PrintDistances()
{
    MazeDistances distances = Maze_ReadDistances();

    Serial.print("Left: ");

    if (distances.left < 0)
        Serial.print("No Echo");
    else
        Serial.print(distances.left);

    Serial.print(" cm | Front: ");

    if (distances.front < 0)
        Serial.print("No Echo");
    else
        Serial.print(distances.front);

    Serial.print(" cm | Right: ");

    if (distances.right < 0)
        Serial.print("No Echo");
    else
        Serial.print(distances.right);

    Serial.println(" cm");
}