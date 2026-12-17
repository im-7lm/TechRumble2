#include "Arm.h"
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

static Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// servo Channels
#define BASE_CHANNEL 0
#define SHOULDER_CHANNEL 1
#define GRIPPER_CHANNEL 2

#define SERVO_MIN 700
#define SERVO_MAX 2300

// movement settings
#define ARM_STEP 2
#define ARM_UPDATE_INTERVAL 20

// default servo angles
static int baseAngle = 120;
static int shoulderAngle = 180;
static int gripperAngle = 132;

// last written angles
static int lastBaseAngle = -1;
static int lastShoulderAngle = -1;
static int lastGripperAngle = -1;

static bool hardwareReady = false;

// Last update time
static unsigned long lastUpdate = 0;

static void Servo_Write(uint8_t channel, int angle)
{
    angle = constrain(angle, 0, 180);

    int pulse = map(angle, 0, 180, SERVO_MIN, SERVO_MAX);

    pwm.writeMicroseconds(channel, pulse);
}

void Arm_Init()
{
    Wire.begin();

    pwm.begin();
    pwm.setPWMFreq(50);

    hardwareReady = true;

    Arm_ApplyOutputs();
}

void Arm_Update(ControllerData input)
{
    if (!input.connected)
        return;

    if (millis() - lastUpdate < ARM_UPDATE_INTERVAL)
        return;

    lastUpdate = millis();

    int previousBase = baseAngle;
    int previousShoulder = shoulderAngle;
    int previousGripper = gripperAngle;

    // Base: Square / Circle
    if (input.baseRight && !input.baseLeft)
        baseAngle += ARM_STEP;

    else if (input.baseLeft && !input.baseRight)
        baseAngle -= ARM_STEP;

    // Shoulder: L1 / L2
    if (input.shoulderUp && !input.shoulderDown)
        shoulderAngle += ARM_STEP;

    else if (input.shoulderDown && !input.shoulderUp)
        shoulderAngle -= ARM_STEP;

    // Gripper: R2 / R1
    if (input.gripperOpen && !input.gripperClose)
        gripperAngle += ARM_STEP;

    else if (input.gripperClose && !input.gripperOpen)
        gripperAngle -= ARM_STEP;

    baseAngle = constrain(baseAngle, 0, 180);
    shoulderAngle = constrain(shoulderAngle, 0, 180);
    gripperAngle = constrain(gripperAngle, 0, 180);

    // debugging
    if (baseAngle != previousBase ||
        shoulderAngle != previousShoulder ||
        gripperAngle != previousGripper)
    {
        Serial.print("Base: ");
        Serial.print(baseAngle);

        Serial.print(" | Shoulder: ");
        Serial.print(shoulderAngle);

        Serial.print(" | Gripper: ");
        Serial.println(gripperAngle);
    }
}

void Arm_ApplyOutputs()
{
    if (!hardwareReady)
        return;

    // Base
    if (baseAngle != lastBaseAngle)
    {
        Servo_Write(BASE_CHANNEL, baseAngle);
        lastBaseAngle = baseAngle;
    }

    // Shoulder
    if (shoulderAngle != lastShoulderAngle)
    {
        Servo_Write(SHOULDER_CHANNEL, shoulderAngle);
        lastShoulderAngle = shoulderAngle;
    }

    // Gripper
    if (gripperAngle != lastGripperAngle)
    {
        Servo_Write(GRIPPER_CHANNEL, gripperAngle);
        lastGripperAngle = gripperAngle;
    }
}