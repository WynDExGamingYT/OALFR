# OALFR™

Created by **WynDEx Official™**

**OALFR™** (**O**bstacle **A**voidance **L**ine **F**ollowing **R**obot) goes beyond a standard line follower by combining obstacle avoidance, passthrough navigation, and flammable gas/smoke detection in a budget-focused build. What started as a simple project grew into a heavily tuned system running on an **Arduino Uno**, with a clear upgrade path to **ESP32** boards for Wi-Fi and Bluetooth capabilities.

## Detailed Features
- **3-Sensor Line Tracking with Turn Memory:** Uses left, middle, and right IR sensors rather than relying solely on simple bang-bang switching, retaining the last turn direction so the robot can recover cleanly when the line is momentarily lost.
- **Obstacle Avoidance & Passthrough:** Scans ahead and to the sides to detect obstacles, select a clear path or passthrough maneuver, and execute step-by-step direction and speed control around or past blockages.
- **Tuned Motor & PWM Control:** Drives DC gear motors via an L298N driver with high-frequency PWM timer tuning (`2 kHz` prescalers) and explicit per-step PWM/direction values during maneuvers for smoother, more predictable motion on a budget setup.
- **Gas, Smoke & Flame Safety Checks:** Monitors for flammable gas/smoke and flame hazards, cutting motor drive and triggering buzzer alerts when triggered.
- **Audio Feedback & Status Tones:** Uses a buzzer for startup chimes and distinct beep patterns to signal states and alerts during operation.
- **ESP32 Expansion Path:** Structured so core behaviors can scale onto **ESP32** boards when adding Wi-Fi and Bluetooth connectivity, telemetry, or remote control.

## Parts List
- **Microcontroller:** Arduino Uno (with optional upgrade path to ESP32 boards)
- **Motor Driver:** L298N dual H-bridge motor driver module
- **Motors & Chassis:** DC gear motors (TT gear motors) with chassis and wheels
- **Power Supply:** 3S 18650 lithium-ion battery pack with an LM2596 buck converter
- **Line Sensors:** 3x IR line-following sensors (Left, Middle, Right)
- **Obstacle Sensing:** Ultrasonic distance sensor (e.g., HC-SR04) mounted on an SG90 micro servo motor
- **Safety Sensors:** Flammable gas/smoke sensor (MQ-2 / MG2) and flame sensor
- **Feedback & Wiring:** Buzzer module, dual 8-pin terminal blocks, jumper wires, and mounting hardware
