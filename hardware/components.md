# Hardware Components

This document lists the mechanical and electronic components specified for the line-following robot. Confirm the exact ratings and quantities against the assembled robot before treating this list as the final bill of materials.

## Apparatus and Materials

### 1. Microcontroller

| Component | Description |
|---|---|
| Arduino Nano | Main controller for reading the reflectance sensors, calculating the control response, and driving the motors. |

### 2. Sensors

| Component | Description |
|---|---|
| Pololu QTR-8RC Reflectance Sensor Array | Eight-channel infrared reflectance sensor array used to detect the line and estimate its position. The QTR-8RC uses an RC charge/discharge timing measurement; it is not the analogue-output QTR-8A model. |

### 3. Motors and Motor Driver

| Component | Description |
|---|---|
| High-speed DC geared motors | Motor speed and voltage rating must be confirmed from the motors fitted to the robot. The project parts list specifies 600+ RPM and either 6 V or 12 V; confirm the actual motor model and its rated voltage. |
| TB6612FNG dual motor driver | Drives the two DC motors using the Arduino's direction and PWM control signals. |

### 4. Wheels and Chassis

| Component | Description |
|---|---|
| 65 mm rubber wheels | Provide traction between the drive motors and the track. Confirm the actual wheel diameter. |
| Lightweight dot-board chassis | Supports the controller, sensor array, motor driver, motors, and power system. |

### 5. Power Supply

| Component | Description |
|---|---|
| 2S LiPo battery pack(s) | The supplied parts list states three packs, each described as 5000 mAh. A 2S LiPo pack has a nominal voltage of 7.4 V (3.7 V per cell) and a fully charged voltage of 8.4 V. Confirm whether the robot uses three separate packs and how they are connected before documenting the final arrangement. |

> **Battery safety and verification:** Do not connect multiple LiPo packs in series or parallel unless their compatibility, protection, charging arrangement, and wiring have been checked. Record the actual pack configuration and voltage measured at the robot's power input.

### 6. Additional Components

| Component | Purpose |
|---|---|
| Ball caster (metal or plastic) | Provides a passive support point and allows the chassis to turn. |
| Jumper wires (male-to-male and male-to-female) | Make electrical connections between modules and the controller. |
| L7809CV voltage regulator | A fixed 9 V linear regulator, specified in the supplied parts list for reducing a 12 V supply to 9 V. Verify the input voltage, output current, heat dissipation, and the voltage required by each connected module before use. |

## Details to Confirm

The following information should be checked against the actual hardware before this document is considered a final bill of materials:

- Exact DC motor model, rated voltage, and no-load speed.
- Whether the robot uses one or three 2S LiPo packs, and whether they are connected independently, in series, or in parallel.
- Actual battery capacity and discharge rating (C-rating).
- Whether the L7809CV is installed and which circuit it supplies.
- Actual wheel diameter and chassis material.
- Quantity of each component.

## Sensor Interface Note

The installed sensor is identified as the **Pololu QTR-8RC Reflectance Sensor Array**. Its outputs are normally read by timing the RC discharge of each sensor channel. The current reference Arduino sketch in `src/line_follower.ino` uses `analogRead()`; this difference is documented for review and should not be silently changed without testing the actual robot and its wiring.


## Wiring Reference

The repository's wiring diagrams are based on the pin definitions in src/line_follower.ino:

- [Figure 2 – Arduino Nano to TB6612FNG motor-driver wiring](../docs/figures/figure-2-motor-driver-wiring.svg)
- [Figure 4 – Complete Arduino Nano line-follower wiring](../docs/figures/figure-4-system-wiring.svg)

### Motor-driver signal connections

| TB6612FNG pin | Arduino Nano pin |
|---|---:|
| PWMA | D5 |
| AIN1 | D6 |
| AIN2 | D7 |
| PWMB | D9 |
| BIN1 | D10 |
| BIN2 | D11 |

### Sensor signal connections

| QTR-8RC channel | Arduino Nano pin |
|---|---:|
| OUT0 to OUT7 | A0 to A7, respectively |

**Additional driver connections:** STBY must be held HIGH for the TB6612FNG to operate. The sketch does not configure STBY, so this must be provided by the hardware wiring. Connect VCC to the regulated logic supply, VM to a suitable motor supply, and connect the grounds together. Verify the actual supply voltages and motor polarity against the assembled robot before applying power.

**Sensor-interface note:** The diagram reflects the actual pin assignments in the preserved sketch. The sketch reads A0–A7 with analogRead(), while standard QTR-8RC operation normally measures RC discharge time. Do not change the working sketch or sensor interface without testing the physical robot.
