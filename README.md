# RF-Based Automated Speed Limiter & Accident Prevention System

An embedded IoT robotics system for automated vehicle speed enforcement in restricted zones (school zones, hospital areas, accident-prone curves) and real-time obstacle collision avoidance.

The system is structured into **two core Arduino programs**:
1. **Transmitter (`transmitter/transmitter.ino`)**: Roadside station broadcasting RF speed limits.
2. **Receiver (`receiver/receiver.ino`)**: Onboard vehicle controller combining RF signal reception, L298N DC motor drive, HC-SR04 ultrasonic distance sensing, and 16x2 I2C LCD telemetry display.

---

## Key Features & Capabilities

1. **Wireless RF Speed Limit Enforcement (`VirtualWire`)**
   - Roadside transmitter broadcasts speed limit parameters using Amplitude Shift Keying (ASK/OOK) at 2000 bps.
   - Variable speed regulation via potentiometer calibration (maps analog inputs `0–1023` to PWM speed bounds `77–153`).

2. **Integrated Onboard Vehicle Controller**
   - Single unified receiver sketch handles RF signal parsing, motor control, obstacle collision checks, and LCD screen updates simultaneously.

3. **Automatic Zone Exit & Cruising Speed Recovery**
   - Implements a non-blocking heartbeat timer (`millis()`) with a 1-second timeout (`maxSpeedDelay = 1000ms`).
   - Automatically detects when a vehicle exits an RF speed-restricted zone and restores full cruising speed (`PWM = 255`).

4. **Active Ultrasonic Obstacle & Collision Avoidance**
   - Integrated HC-SR04 ultrasonic sensor continuously monitors forward clearance distance.
   - If an obstacle is detected within **20 cm**, the vehicle instantly executes an emergency stop (`stopVehicle()`), overriding any RF speed zone instruction.

5. **Dual-Channel Motor Driver Control (L298N)**
   - Controls twin DC motors via PWM enable pins (`enA`, `enB`) and digital directional pins (`in1`–`in4`).

6. **Real-Time Visual Telemetry & Diagnostics**
   - Displays live vehicle state, current speed PWM values, and obstacle alerts on a 16x2 I2C Liquid Crystal Display (Address `0x27`).
   - Status LED indicator flashes on valid RF data packet reception.

---

## Hardware Architecture & Flow

### System Architecture Block Diagram

```mermaid
graph TD
    subgraph Roadside Speed Station
        A[10k Potentiometer Zone Control] --> B[Transmitter Arduino]
        B --> C[433MHz RF Transmitter Module]
    end

    subgraph Onboard Vehicle Unit
        C -->|Wireless RF Broadcast| D[433MHz RF Receiver Module]
        E[HC-SR04 Ultrasonic Distance Sensor] --> F[Vehicle Arduino Controller]
        D --> F
        F --> G[I2C 16x2 LCD Telemetry Display]
        F --> H[L298N Dual H-Bridge Motor Driver]
        F --> I[Status LED Indicator]
        H --> J[Left & Right DC Drive Motors]
    end
```

### System Control Flowchart

```mermaid
flowchart TD
    Start([System Loop]) --> ReadSensor[Measure Ultrasonic Distance]
    ReadSensor --> CheckDistance{Distance < 20 cm?}
    CheckDistance -- Yes --> StopVehicle[Emergency Stop Motors<br/>PWM = 0]
    StopVehicle --> AlertLCD[LCD: Vehicle Stopped / Obstacle Detected]
    CheckDistance -- No --> ReadRF[Check RF VirtualWire Buffer]
    ReadRF --> CheckRF{RF Packet Received?}
    CheckRF -- Yes --> SetLimit[Apply Zone Speed Limit<br/>Set Motor PWM]
    SetLimit --> DisplaySpeed[LCD: Zone Speed Limit]
    CheckRF -- No --> CheckTimeout{Time Since Last RF > 1000ms?}
    CheckTimeout -- Yes --> MaxSpeed[Out of Zone<br/>Set Motor PWM = 255]
    MaxSpeed --> DisplayOut[LCD: Out of Zone / Speed 255]
    CheckTimeout -- No --> MaintainSpeed[Maintain Current Speed]
    AlertLCD --> LoopEnd([Next Iteration])
    DisplaySpeed --> LoopEnd
    DisplayOut --> LoopEnd
    MaintainSpeed --> LoopEnd
```

---

## Repository Directory Structure

```
RF-Speed-Limiter-And-Accident-Prevention/
├── transmitter/
│   └── transmitter.ino        # Roadside speed limit broadcast sketch (RF TX + Potentiometer)
├── receiver/
│   └── receiver.ino           # Complete vehicle controller (RF RX + L298N Motor + HC-SR04 + I2C LCD)
├── docs/
│   └── circuit_pinout_reference.md  # Detailed hardware pinout reference
├── .gitignore                 # Embedded C++ ignore rules
└── README.md                  # Comprehensive project documentation
```

---

## Hardware Pinout Summary

For detailed wiring schematics and circuit diagrams, see [`docs/circuit_pinout_reference.md`](docs/circuit_pinout_reference.md).

### Onboard Vehicle Controller (`receiver/receiver.ino`)

| Component | Pin Function | Arduino Pin |
| :--- | :--- | :--- |
| **RF Receiver** | DATA | `D11` |
| **HC-SR04 Ultrasonic** | Trigger / Echo | `D8` (Trig) / `D9` (Echo) |
| **L298N Motor Driver** | Motor A Enable (PWM) / Dir | `D3` (enA) / `D2` (in1), `D4` (in2) |
| **L298N Motor Driver** | Motor B Enable (PWM) / Dir | `D6` (enB) / `D5` (in3), `D7` (in4) |
| **I2C LCD Display** | SDA / SCL | `A4` (SDA) / `A5` (SCL) |
| **Status Telemetry** | RX LED | `D13` |

### Roadside Transmitter Station (`transmitter/transmitter.ino`)

| Component | Pin Function | Arduino Pin |
| :--- | :--- | :--- |
| **RF Transmitter** | DATA | `D12` |
| **Potentiometer** | Speed Adjustment Wiper | `A0` |

---

## Required Arduino Libraries

To compile and upload these sketches using the Arduino IDE or PlatformIO, install the following libraries:

1. **VirtualWire** (v1.27 or higher)
   - Used for 433MHz/315MHz RF ASK modulation and packet transmission.
2. **LiquidCrystal_I2C**
   - Used to drive 16x2 LCD displays via PCF8574 I2C adapter backpack.
3. **Wire** (Built-in)
   - Handles I2C hardware bus communications.

---

## Setup & Flashing Instructions

### 1. Roadside Transmitter Setup
1. Connect the RF Transmitter DATA pin to `D12` and a 10k potentiometer to `A0`.
2. Open `transmitter/transmitter.ino` in the Arduino IDE.
3. Select your board (Arduino Uno / Nano) and target serial port.
4. Compile and upload the sketch.

### 2. Vehicle Controller Setup
1. Connect the RF Receiver DATA pin to `D11`, HC-SR04 to `D8`/`D9`, L298N inputs to `D2`–`D7`, and I2C LCD to `A4`/`A5`.
2. Connect external power (7.4V–12V battery pack) to the L298N motor driver power input terminals and common ground with the Arduino.
3. Open `receiver/receiver.ino` in the Arduino IDE.
4. Compile and upload the sketch to the vehicle Arduino.

### 3. Verification & Operation
- Power on the vehicle controller. The LCD will display **"Out of zone"** and **"Speed: 255"**.
- Power on the RF transmitter. As the vehicle enters range, the LCD will update to show **"Speed: [Zone Limit]"** and motor speeds will automatically adjust.
- Place an obstacle within 20 cm. The vehicle will instantly stop and display **"Vehicle stopped, Detected obstacle"**.