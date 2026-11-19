#include "Arm.h"
#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// PCA9685
static Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// Servo Channels
#define BASE_CHANNEL 0
#define SHOULDER_CHANNEL 1
#define GRIPPER_CHANNEL 2

// Servo pulse limits (temporary values)
#define SERVO_MIN 500
#define SERVO_MAX 2500

#define BASE_MIN_ANGLE 0
#define BASE_MAX_ANGLE 180

#define SHOULDER_MIN_ANGLE 0
#define SHOULDER_MAX_ANGLE 180

#define GRIPPER_MIN_ANGLE 0
#define GRIPPER_MAX_ANGLE 180

// Movement settings
#define ARM_STEP 1
#define ARM_UPDATE_INTERVAL 20

// Current servo angles
static int baseAngle = 90;
static int shoulderAngle = 90;
static int gripperAngle = 90;

// Last written angles
static int lastBaseAngle = -1;
static int lastShoulderAngle = -1;
static int lastGripperAngle = -1;

// Hardware status
static bool hardwareReady = false;

// Last update time
static unsigned long lastUpdate = 0;

// Convert angle to PCA9685 pulse
static void Servo_Write(uint8_t channel, int angle)
{
    angle = constrain(angle, 0, 180);

    int pulse = map(angle, 0, 180, SERVO_MIN, SERVO_MAX);

    pwm.writeMicroseconds(channel, pulse);
}

// Initialize Arm Hardware
void Arm_Init()
{
    Wire.begin();

    pwm.begin();
    pwm.setPWMFreq(50);

    hardwareReady = true;

    Arm_ApplyOutputs();
}

// Update Arm Logic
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

    // Base
    if (input.baseRight && !input.baseLeft)
        baseAngle += ARM_STEP;

    else if (input.baseLeft && !input.baseRight)
        baseAngle -= ARM_STEP;

    // Shoulder
    if (input.shoulderUp && !input.shoulderDown)
        shoulderAngle += ARM_STEP;

    else if (input.shoulderDown && !input.shoulderUp)
        shoulderAngle -= ARM_STEP;

    // Gripper
    if (input.gripperOpen && !input.gripperClose)
        gripperAngle += ARM_STEP;

    else if (input.gripperClose && !input.gripperOpen)
        gripperAngle -= ARM_STEP;

    // Limit angles
    baseAngle = constrain(baseAngle, 0, 180);
    shoulderAngle = constrain(shoulderAngle, 0, 180);
    gripperAngle = constrain(gripperAngle, 0, 180);

    // Debugging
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

// Apply Updated Positions to Hardware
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