# PID Line-Following Robot

### Team 56 – Shadow Monarch
**University of Peradeniya**

An autonomous line-following robot project built around an Arduino Nano, a Pololu QTR-8RC reflectance sensor array and a TB6612FNG dual motor driver.

> **Implementation status:** The hardware is identified as a QTR-8RC array, but the Arduino code reviewed for this README uses `analogRead()`. That is not the correct reading method for a QTR-8RC sensor. The current sketch therefore needs a sensor-interface update and the other corrections listed in [Code Review and Known Limitations](#8-code-review-and-known-limitations) before it can be described as a working QTR-8RC implementation.

---

## 1. Project Overview

A line-following robot is an autonomous mobile robot that detects a path using reflectance sensors and adjusts its wheel speeds to remain on that path.

This project is designed around a feedback-control approach:

1. Acquire readings from the sensor array.
2. Estimate the line position relative to the robot.
3. Calculate the tracking error.
4. Calculate a control correction using a PID controller.
5. Adjust the left and right motor commands through the motor driver.

### Project Objectives

- Develop an autonomous line-following robot.
- Interface an eight-channel reflectance sensor array with a microcontroller.
- Apply PID control to line tracking.
- Control two DC motors using a TB6612FNG motor driver.
- Investigate turning behaviour and improve tracking through calibration and PID tuning.

## 2. Robot Showcase

![PID Line Following Robot](media/robot.jpg)

*Figure 1: Team 56 PID Line-Following Robot.*

Additional photographs and project media can be placed in the `media/` directory.

## 3. Hardware Components

| Component | Function |
|---|---|
| Arduino Nano | Main processing and control unit |
| QTR-8RC Sensor Array | Eight-channel reflectance sensing using RC timing |
| TB6612FNG Motor Driver | Controls the two DC motors |
| DC Motors | Robot movement |
| Robot Chassis | Mechanical structure |
| Battery | Power supply |

## 4. System Architecture

The intended control process is a closed-loop system:

1. **Sensor acquisition:** Read the reflectance of the surface beneath each sensor.
2. **Position estimation:** Combine the sensor readings to estimate the line position.
3. **Error calculation:** Compare the estimated position with the desired centre position.
4. **PID processing:** Calculate a correction from the tracking error.
5. **Motor control:** Apply the correction to the left and right motor commands.
6. **Feedback:** Repeat the process continuously to correct the robot's path.

For a QTR-8RC array, sensor acquisition must measure the RC discharge time (or use a compatible sensor library). It is not an ordinary analogue-voltage measurement.

## 5. PID Control

A Proportional–Integral–Derivative (PID) controller calculates a correction from the tracking error.

The continuous-time PID equation is:

\[
u(t)=K_p e(t)+K_i\int e(t)\,dt+
K_d\frac{de(t)}{dt}
\]

Where:

- \(e(t)\) is the line-tracking error.
- \(K_p\) is the proportional gain.
- \(K_i\) is the integral gain.
- \(K_d\) is the derivative gain.
- \(u(t)\) is the control correction.

The reviewed sketch uses a discrete approximation:

\[
I_k=I_{k-1}+e_k
\]

\[
D_k=e_k-e_{k-1}
\]

\[
u_k=K_p e_k+K_i I_k+K_d D_k
\]

The normal-tracking motor commands are calculated as:

\[
V_L=V_B-u_k
\]

\[
V_R=V_B+u_k
\]

where \(V_B\) is the base speed, and \(V_L\) and \(V_R\) are the left and right motor commands. In the reviewed code, these normal-tracking commands are constrained to the range 0–255.

**Important:** The sketch does not use a fixed sampling interval or divide the integral and derivative terms by elapsed time. Its integral and derivative calculations are therefore per-loop discrete approximations, not time-normalised PID terms.

### Parameters in the Reviewed Sketch

| Parameter | Value in source | Actual effect |
|---|---:|---|
| Base speed | 190 | Used as the normal motor-speed reference |
| \(K_p\) | 75 | Active |
| \(K_i\) | 0.0 | Integral action is disabled initially; tune only if required |
| \(K_d\) | 30 | Active |
| RC timing threshold | 1000 µs | Starting threshold; calibrate on the actual track |
| Loop period | 10 ms nominal | 100 Hz target control-loop period |

These are values found in the reviewed sketch, not validated or recommended tuning values.

## 6. Sensor Position and Tracking Error

The reviewed code attempts to estimate the line position using a weighted average:

\[
P=\frac{\sum_{i=0}^{7}iS_i}
{\sum_{i=0}^{7}S_i}
\]

where:

- \(P\) is the estimated sensor position.
- \(i\) is the sensor index, from 0 to 7.
- \(S_i\) is the reading included in the weighted sum.

The current sketch in `src/line_follower.ino` uses an RC discharge-time threshold (`LINE_THRESHOLD_US`, initially 1000 microseconds) and computes a weighted position using floating-point arithmetic. This threshold is a starting value and must be calibrated on the actual line and background.

The code sets the reference position using:

\[
P_{\mathrm{centre}}=\frac{8-1}{2}=3
\]

In C/C++ integer arithmetic, `(8 - 1) / 2` evaluates to 3 because the fractional part is discarded. The code therefore calculates:

\[
e=P-3
\]

This describes the current source code. It should not be treated as a verified QTR-8RC position calculation until the sensor-reading method and sensor polarity have been correctly implemented and tested.

## 7. Current Pin Assignments in the Reviewed Sketch

The current sketch defines these connections:

| Arduino Nano pin | Function in source |
|---|---|
| D5 | Motor A PWM |
| D9 | Motor B PWM |
| D6 | Motor A direction input 1 |
| D7 | Motor A direction input 2 |
| D10 | Motor B direction input 1 |
| D11 | Motor B direction input 2 |
| D2, D3, D4, D8, D12, D13, A0, A1 | QTR-8RC sensor channels (digital RC timing) |\n| A2 | TB6612FNG STBY (must be connected to enable the driver) |

> **QTR-8RC wiring warning:** The A0–A7 mapping above reflects the code as written; it is not a valid confirmed QTR-8RC wiring configuration. A QTR-8RC array requires digital I/O timing measurements. On the classic Arduino Nano, A6 and A7 are analogue-input-only and cannot be used as digital timing pins. Reassign the eight sensor channels to suitable digital-capable pins and update the sketch before wiring or operating the robot.

Check the exact Arduino Nano board variant and the TB6612FNG module's pin labels before finalising the wiring diagram.

## 8. Code Review and Known Limitations

The earlier sketch had several issues. The implementation in `src/line_follower.ino` addresses the sensor interface, integer PID gain, centre-position calculation and signed motor commands. The following commissioning checks still apply:

| Issue | What the current code does | Required correction |
|---|---|---|
| QTR-8RC sensor reading | Calls `analogRead()` on A0–A7 | Use RC discharge-time measurement or a compatible QTR sensor library, with suitable digital-capable pins |
| Nano pin capability | Assigns A6 and A7 as sensor channels | Do not use A6/A7 for digital RC timing on a classic Nano |
| Integral gain type | Declares `ki` as an `int`, so 0.001 becomes 0 | Use a floating-point gain and suitable numeric types for the PID calculation |
| Centre calculation | Integer division gives a centre index of 3 | Use a consistent position scale and centre reference |
| Sharp-turn condition | Tests whether `abs(error) > 4` | Recalculate the threshold; with the current position range, the condition cannot be reached |
| Reverse motor command | Passes negative speed values directly to `analogWrite()` | Handle the sign separately to set motor direction, and pass a non-negative PWM magnitude |
| PID timing | Accumulates error and calculates a difference once per loop | Use a controlled sample interval or account for elapsed time in the integral and derivative terms |

The sharp-turn function intends to reverse one motor while driving the other forward. However, the current `moveMotors()` function does not correctly implement signed motor speeds. The intended reverse-turn behaviour is therefore not reliably implemented by the reviewed code.

These are code-review findings, not claims that the robot has been physically tested. The sensor interface, motor direction handling, PID data types and turn condition should be corrected and tested before treating the control system as complete.

## 9. Software and Development

- **Development environment:** Arduino IDE 2.3.4
- **Microcontroller:** Arduino Nano
- **Language:** Arduino C/C++ 
- **Sensor hardware:** QTR-8RC reflectance sensor array
- **Motor driver:** TB6612FNG

The current sketch contains these functions:

| Function | Purpose in the current source |
|---|---|
| `setup()` | Configures motor pins and serial communication |
| `loop()` | Runs the sensing and control cycle |
| `readSensors()` | Currently uses `analogRead()` and calculates a weighted position |
| `moveMotors()` | Sends PWM and direction signals to the motor driver |
| `sharpTurn()` | Attempts a stronger turning response for large errors |

**Source code:** [Open `src/line_follower.ino`](src/line_follower.ino).

## 10. Installation and Setup

1. Clone the repository:

   ```bash
   git clone https://github.com/gmdulran/line-follower-robot-NANO-.git
   ```

2. Open `src/line_follower.ino` in Arduino IDE 2.3.4.
3. Select the correct Arduino Nano board and processor option for the board in use.
4. Confirm the QTR-8RC sensor wiring uses suitable digital-capable pins and an RC timing-based reading method.
5. Verify the TB6612FNG motor connections and motor supply.
6. Compile and upload the sketch.
7. Calibrate the sensors on the actual track surface.
8. Test motor direction and turning behaviour with the wheels safely raised before running the robot on the track.

The source sketch is included in the `src/` directory. Before uploading, confirm the board selection, pin wiring, sensor order and motor directions.

## 11. Calibration and PID Tuning

After correcting the sensor interface and motor-control logic:

- Calibrate the sensor array over both the line and the background surface.
- Confirm which sensor readings correspond to the line and which correspond to the background.
- Verify the centre position and error sign.
- Tune \(K_p\) to obtain an adequate response to tracking error.
- Introduce \(K_d\) to help reduce oscillation.
- Add \(K_i\) only when needed to correct persistent offset, while monitoring integral wind-up.
- Adjust base speed after obtaining stable tracking at a lower speed.
- Test sharp turns and line-loss behaviour separately.

The initial `LINE_THRESHOLD_US` value of 1000 microseconds is only a starting point. Adjust it after observing sensor readings over the actual line and background; the correct threshold depends on the surface, sensor height and ambient conditions.

## 12. Project Team

**Team 56 – Shadow Monarch**  
University of Peradeniya

### Team Members

- SASANKA H.B.D.
- SENARATNE S.H.
- SENEVIRATHNE H.A.K.
- SILVA D.G.N.S.
- SRIHARAN K.
- THANUSH V.
- UDANTHA K.P.A.

## 13. Acknowledgements

This project was developed as part of an engineering project at the University of Peradeniya.

We acknowledge the contributions of all team members involved in the design, development, programming, implementation and testing of the robot.

---

**Team 56 – Shadow Monarch**  
*University of Peradeniya*
\n\n## Source Code\n\nThe QTR-8RC RC-timing PID implementation is available in [`src/line_follower.ino`](src/line_follower.ino).\n