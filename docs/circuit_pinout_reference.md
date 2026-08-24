# Hardware Circuit & Pinout Reference Guide

This document outlines the hardware component connections, pin mappings, and communication protocols for the **RF-Based Automated Speed Limiter & Accident Prevention System**.

---

## System Overview

The system consists of two primary hardware modules:
1. **Transmitter Module (`transmitter/transmitter.ino`)**: Roadside speed zone transmitter broadcasting wireless speed limits over 433MHz RF using a regulated potentiometer.
2. **Receiver Module (`receiver/receiver.ino`)**: Onboard vehicle controller combining RF speed signal reception, L298N dual DC motor PWM speed control, HC-SR04 ultrasonic obstacle collision avoidance, and 16x2 I2C LCD telemetry.

---

## 1. Roadside RF Transmitter Station (`transmitter/transmitter.ino`)

### Components
- 1x Arduino Uno / Nano
- 1x 433MHz / 315MHz RF Transmitter Module (ASK / OOK)
- 1x 10kΩ Potentiometer (Speed Zone Regulator)
- External 5V Power Supply

### Pinout Mapping

| Component | Pin Name | Arduino Pin | Description |
| :--- | :--- | :--- | :--- |
| **RF Transmitter** | DATA | `D12` | VirtualWire TX Data Pin (2000 bps) |
| **RF Transmitter** | VCC | `5V` | System 5V Power Input |
| **RF Transmitter** | GND | `GND` | Common Ground |
| **Potentiometer** | Wiper (Center) | `A0` | Analog Input (0 - 1023) |
| **Potentiometer** | VCC / GND | `5V` / `GND` | Reference Voltage Supply |

---

## 2. Onboard Vehicle Controller & Receiver (`receiver/receiver.ino`)

### Components
- 1x Arduino Uno / Mega 2560
- 1x 433MHz / 315MHz RF Receiver Module
- 1x HC-SR04 Ultrasonic Distance Sensor
- 1x L298N Dual H-Bridge Motor Driver
- 2x / 4x DC Motors with Wheel Chassis
- 1x 16x2 LCD Display with I2C Backpack (PCF8574)
- 1x Status LED Indicator
- External Battery Pack (7.4V - 12V Li-ion/LiPo for L298N)

### Pinout Mapping

| Subsystem | Component Pin | Arduino Pin | Function / Description |
| :--- | :--- | :--- | :--- |
| **RF Receiver** | DATA | `D11` | VirtualWire RX Data Pin (2000 bps) |
| **RF Receiver** | VCC / GND | `5V` / `GND` | System Power & Ground |
| **Ultrasonic Sensor** | Trig | `D8` | Ultrasonic Pulse Trigger Output |
| **Ultrasonic Sensor** | Echo | `D9` | Ultrasonic Pulse Echo Input |
| **Motor Driver (L298N)** | ENA (PWM) | `D3` | Left Motor Speed Control (PWM) |
| **Motor Driver (L298N)** | IN1 | `D2` | Left Motor Direction Input 1 |
| **Motor Driver (L298N)** | IN2 | `D4` | Left Motor Direction Input 2 |
| **Motor Driver (L298N)** | ENB (PWM) | `D6` | Right Motor Speed Control (PWM) |
| **Motor Driver (L298N)** | IN3 | `D5` | Right Motor Direction Input 3 |
| **Motor Driver (L298N)** | IN4 | `D7` | Right Motor Direction Input 4 |
| **I2C LCD Display** | SDA | `A4` (Uno) | I2C Serial Data |
| **I2C LCD Display** | SCL | `A5` (Uno) | I2C Serial Clock |
| **Status Telemetry** | LED | `D13` | RF RX Signal Reception Indicator |

---

## System State & Control Logic Table

| Distance ($d$) | RF Signal | LCD Display Line 1 | LCD Display Line 2 | Vehicle State | Motor PWM (`enA`, `enB`) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| $d < 20 \text{ cm}$ | Any | `Vehicle stopped,` | `Detected obstacle` | Emergency Stop | `0` (Off) |
| $d \ge 20 \text{ cm}$ | Received ($S_{rf}$) | `Speed: [Value]` | Active Speed Zone | Zone Speed Regulated | $S_{rf}$ (PWM) |
| $d \ge 20 \text{ cm}$ | Timeout ($> 1\text{s}$) | `Out of zone` | `Speed: 255` | Max Cruising Speed | `255` (Full Speed) |
