# MFMCDS1 Ground Robot

PlatformIO/Arduino ground robot project for MFMCDS1 coursework.

## Overview

The robot runs on an Arduino Uno and acts as an I2C slave device (address `8`),
receiving single-character drive commands from a master controller (e.g. another
microcontroller or a Bluetooth/serial bridge). It can drive manually via these
commands or switch into an autonomous obstacle-avoidance mode using an ultrasonic
sensor and a scanning servo.

## Hardware

- Arduino Uno
- L298N (or similar) dual H-bridge motor driver
  - `ENA` / `IN1` / `IN2` — left motor
  - `ENB` / `IN3` / `IN4` — right motor
- HC-SR04 ultrasonic distance sensor (`trigPin`, `echoPin`)
- Servo motor for sweeping the ultrasonic sensor (`servoPin`)
- I2C connection to a master controller

## Behavior

### Manual mode (default)
The robot listens for a single-character command over I2C and drives accordingly:

| Command | Action   |
|---------|----------|
| `F`     | Forward  |
| `B`     | Backward |
| `L`     | Turn left |
| `R`     | Turn right |
| `S`     | Stop     |

### Autonomous mode
Sending the command `A` switches the robot to autonomous mode. While active, the
robot:
1. Drives forward while the distance ahead is greater than 20 cm.
2. When an obstacle is detected, stops, sweeps the servo left and right to
   measure distances on each side, and turns toward whichever side has more
   clearance.

Sending any command other than `A` returns the robot to manual mode.

## Project Structure

```
260314-210055-uno/
├── platformio.ini      # PlatformIO config (Arduino Uno, atmelavr, Servo library)
├── src/
│   └── slaveGroundRobot.cpp   # Main robot firmware
├── include/
├── lib/
└── test/
```

## Building & Uploading

This project uses [PlatformIO](https://platformio.org/).

```bash
cd 260314-210055-uno
pio run            # build
pio run -t upload  # flash to the Arduino Uno
```
