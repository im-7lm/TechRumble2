# TechRumble 🤖

An ESP32-based robot developed for the **Tech Rumble Robotics Competition**, featuring manual control, a servo-powered robotic arm, and autonomous navigation capabilities.

The project combines embedded systems, motor control, sensor integration, and real-time robot control in a single system.

## Overview

TechRumble is a multifunctional robot controlled by an ESP32. It supports manual operation through a PS4 controller, robotic arm manipulation, and autonomous movement using different navigation modes.

The system follows a modular software structure, making it easier to manage and develop individual robot components.

## Features

- **PS4 Controller Integration:** Wireless robot control using a PS4 controller.
- **Mode Management:** Switching between different operating modes.
- **Manual Control:** Controlling robot movement and the robotic arm.
- **DC Motor Control:** Controlling robot movement through an H-bridge motor driver.
- **Robotic Arm:** Servo-based arm control using the PCA9685 PWM driver.
- **Sensor Integration:** Ultrasonic sensors for distance measurement and IR sensors for line detection.
- **Maze Navigation:** Autonomous navigation logic for maze-solving.
- **Line Following:** IR-based line-following functionality.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| PS4 Controller | Wireless manual control |
| DC Motors | Robot movement |
| H-Bridge Motor Driver | DC motor control |
| Servo Motors | Robotic arm movement |
| PCA9685 | Multi-channel PWM control |
| Ultrasonic Sensors | Distance measurement |
| IR Sensors | Line detection and navigation |

## Software & Technologies

- PlatformIO
- Arduino Framework
- C/C++
- ESP32
- PS4 Controller Library
- Adafruit PCA9685 Library

## Project Structure

```text
TechRumble/
│
├── include/
├── lib/
├── src/
│   ├── main.cpp
│   ├── Arm.cpp
│   ├── Car.cpp
│   ├── Controller.cpp
│   ├── ModeManager.cpp
│   ├── LineFollower.cpp
│   ├── Maze.cpp
│   └── Safety.cpp
│
├── test/
└── platformio.ini
```
