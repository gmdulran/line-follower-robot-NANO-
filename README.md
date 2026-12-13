# PID Line-Following Robot

### Team 56 – Shadow Monarch
**University of Peradeniya**

An Arduino Nano-based line-following robot using an eight-channel Pololu QTR reflectance sensor array and a TB6612FNG dual motor driver.

> **Implementation note:** This repository preserves the team's original Arduino sketch, which the team reports has been tested successfully on its robot. The sketch reads A0–A7 using `analogRead()`. Although the sensor array has been identified as QTR-8RC, this sketch does not implement the usual QTR-RC charge-and-discharge timing procedure. The working hardware and wiring should therefore be treated as the reference; do not replace the sensor-reading method or pin assignments without testing the actual assembly.

---

## 1. Project Overview

A line-following robot is an autonomous mobile robot that detects a path using reflectance sensors and adjusts its wheel speeds to remain on that path.

The control loop in this project follows these steps:

1. Read the eight sensor channels.
2. Estimate the line position using a weighted average.
3. Calculate the position error relative to the centre sensor position.
4. Calculate a PID-style correction.
5. Adjust the left and right motor speeds through the TB6612FNG driver.
6. Repeat the process continuously.

### Project Objectives

- Develop an autonomous line-following robot.
- Interface an eight-channel reflectance sensor array with an Arduino Nano.
- Apply feedback control for line tracking.
- Control two DC motors using a TB6612FNG motor driver.
- Tune the controller for stable tracking on the project track.

## 2. Robot Showcase

![PID Line Following Robot](media/robot.jpg)

*Figure 1: Team 56 PID Line-Following Robot.*

Additional photographs and project media can be placed in the `media/` directory.

## 3. Hardware Components

| Component | Function |
|---|---|
| Arduino Nano | Main processing and control unit |
| QTR-8RC sensor array | Eight-channel surface-reflectance sensing (identified project hardware) |
| TB6612FNG motor driver | Controls the two DC motors |
| DC motors | Robot movement |
| Robot chassis | Mechanical structure |
| Battery | Power supply |

## 4. System Architecture

The robot uses a closed-loop line-following approach:

1. **Sensing:** The Arduino reads the sensor channels.
2. **Position estimation:** The sensor values are combined into a weighted position.
3. **Error calculation:** The estimated position is compared with the centre reference.
4. **Control calculation:** Proportional, integral and derivative terms are combined to calculate a correction.
5. **Motor actuation:** The correction modifies the left and right motor PWM commands.
6. **Feedback:** The process repeats as the robot moves along the track.

## 5. PID Control

A PID controller calculates a correction based on the tracking error.

The continuous-time PID equation is:

\[
u(t)=K_p e(t)+K_i\int e(t)\,dt+
K_d\frac{de(t)}{dt}
\]

where:

- \(e(t)\) is the line-tracking error.
- \(K_p\) is the proportional gain.
- \(K_i\) is the integral gain.
- \(K_d\) is the derivative gain.
- \(u(t)\) is the control correction.

The sketch implements a discrete, per-loop calculation:

\[
I_k=I_{k-1}+e_k
\]

\[
D_k=e_k-e_{k-1}
\]

\[
u_k=K_p e_k+K_i I_k+K_d D_k
\]

The motor commands in normal tracking are:

\[
V_L=V_B-u_k
\]

\[
V_R=V_B+u_k
\]

where \(V_B\) is the base speed, and \(V_L\) and \(V_R\) are the left and right motor PWM commands.

### Controller parameters in the original sketch

| Parameter | Value written in source |
|---|---:|
| Base speed | 190 |
| \(K_p\) | 75 |
| \(K_i\) | 0.001 (declared as an integer; actual stored value is 0) |
| \(K_d\) | 30 |
| Sensor threshold | 800 |
| Sharp-turn condition | \(|e|>4\) |

**Implementation detail:** The variables `kp`, `ki` and `kd` are all declared as `int`. Therefore, the assignment `ki = 0.001` is truncated to zero. The integral term does not contribute to the correction in the compiled sketch. The effective controller is consequently proportional-plus-derivative for the current declarations.

The integral and derivative calculations are also performed once per loop without explicit elapsed-time scaling. These are discrete per-loop terms; the gains are specific to the loop execution rate and should not be assumed to be time-normalised PID gains.

## 6. Sensor Position and Tracking Error

The sketch estimates the line position using a weighted average of the sensor readings that exceed the threshold:

\[
P=\frac{\sum_{i=0}^{7}iS_i}
{\sum_{i=0}^{7}S_i}
\]

where:

- \(P\) is the estimated line position.
- \(i\) is the sensor index, from 0 to 7.
- \(S_i\) is the sensor reading, included only when it exceeds the threshold.

The threshold in the source code is:

\[
S_i>800
\]

The centre reference is calculated in the code as:

\[
P_{\mathrm{centre}}=\frac{8-1}{2}=3
\]

Because the calculation uses integer arithmetic, the result is 3 rather than 3.5. The tracking error is:

\[
e=P-3
\]

If no sensor reading exceeds the threshold, the function returns the centre value (3), resulting in zero error for that loop.

## 7. Pin Assignments in the Original Sketch

### Motor driver

| Arduino Nano pin | Function |
|---|---|
| D5 | Motor A PWM |
| D9 | Motor B PWM |
| D6 | Motor A direction input 1 |
| D7 | Motor A direction input 2 |
| D10 | Motor B direction input 1 |
| D11 | Motor B direction input 2 |

### Sensor array

| Arduino Nano pin | Function |
|---|---|
| A0 | Sensor channel 0 |
| A1 | Sensor channel 1 |
| A2 | Sensor channel 2 |
| A3 | Sensor channel 3 |
| A4 | Sensor channel 4 |
| A5 | Sensor channel 5 |
| A6 | Sensor channel 6 |
| A7 | Sensor channel 7 |

The source reads all eight channels using `analogRead()`. On a classic ATmega328P Arduino Nano, A6 and A7 are analogue-input-only pins, which is compatible with `analogRead()`.

**Sensor-interface clarification:** A QTR-8RC is normally operated by charging each sensor's RC circuit and measuring its discharge time using digital I/O. The committed original sketch instead samples A0–A7 with `analogRead()`. Since the team reports that this exact sketch worked on its robot, the code is preserved as the tested project implementation. The precise sensor board variant, wiring, and any interface details should be checked before changing this working arrangement. This README does not claim that the sketch implements standard QTR-8RC timing.

## 8. Wiring Diagrams

The wiring diagrams below use the pin assignments in the preserved Arduino sketch. They are the repository's reference diagrams; the sketch itself has not been modified.

- [Figure 2 – Arduino Nano to TB6612FNG motor-driver wiring](docs/figures/figure-2-motor-driver-wiring.svg)
- [Figure 4 – Complete Arduino Nano line-follower wiring](docs/figures/figure-4-system-wiring.svg)

The motor-driver signal mapping is D5 → PWMA, D6 → AIN1, D7 → AIN2, D9 → PWMB, D10 → BIN1 and D11 → BIN2. The QTR-8RC channels are assigned to A0–A7 in order.

**Important hardware requirements:** TB6612FNG STBY must be held HIGH for normal operation; the sketch does not configure this pin. Connect the driver logic supply (VCC) to the appropriate regulated logic rail, connect VM to a motor supply suitable for the fitted motors, and use a common ground. Confirm the actual battery/regulator arrangement and motor polarity before powering the robot. The QTR-8RC outputs are shown on A0–A7 to match the sketch, although standard QTR-8RC operation normally uses RC discharge-time measurement rather than analogRead().

## 9. Source Code

The original team sketch is available here:

[Open `src/line_follower.ino`](src/line_follower.ino)

The sketch includes:

| Function | Purpose |
|---|---|
| `setup()` | Configures motor pins and serial communication |
| `loop()` | Runs the sensing, error calculation, PID calculation and motor-control cycle |
| `readSensors()` | Reads A0–A7 and estimates the weighted line position |
| `moveMotors()` | Sends PWM and direction signals to the motor driver |
| `sharpTurn()` | Contains the special turning response for large errors |

## 10. Code Behaviour and Review Notes

The original source is preserved because the team reports that it operated successfully on the robot. The following points describe the code as written and are useful when maintaining or extending it:

1. **Integral gain:** `ki` is an integer, so `0.001` becomes zero. The integral contribution is inactive.
2. **Centre reference:** Integer division sets the centre position to 3.
3. **Sharp-turn condition:** With the calculated position range from 0 to 7 and centre reference 3, the error range is -3 to +4. Therefore, `abs(error) > 4` is not reached under the current weighted-position calculation.
4. **Reverse commands:** The sharp-turn function assigns negative motor speeds, but `moveMotors()` does not explicitly convert negative speeds into reverse direction plus positive PWM. Since the sharp-turn condition is not reached for the stated position range, this code path is not normally entered with the current calculation.
5. **Sensor interface:** The source uses `analogRead()`, not RC discharge-time measurement. Preserve the team's known wiring and test any sensor-interface change separately.

These observations are code-level analysis; they do not invalidate the team's report that the robot worked on its tested track. They identify areas to investigate if the project is modified or if the robot behaves differently under new conditions.

## 11. Software and Development

- **Development environment:** Arduino IDE
- **Microcontroller:** Arduino Nano
- **Language:** Arduino C/C++
- **Sensor hardware identified by the team:** QTR-8RC
- **Motor driver:** TB6612FNG

## 12. Installation and Setup

1. Clone the repository:

   ```bash
   git clone https://github.com/gmdulran/line-follower-robot-NANO-.git
   ```

2. Open `src/line_follower.ino` in the Arduino IDE.
3. Select the correct Arduino Nano board and processor option.
4. Reproduce the team's original sensor and motor wiring.
5. Check the motor supply and common ground.
6. Compile and upload the sketch.
7. Test the robot on the same type of track used for the original tuning.

Do not change the sensor-reading method, sensor pin mapping, motor direction wiring or PID constants unless the modified configuration is tested on the physical robot.

## 13. Calibration and PID Tuning

For repeatable operation:

- Keep the sensor height and alignment consistent.
- Confirm that the sensor order in the array matches the physical left-to-right arrangement.
- Check the sensor readings over both the line and the background.
- Confirm the threshold of 800 is appropriate for the actual readings.
- Change one PID parameter at a time and record the effect.
- Test at a low speed before increasing the base speed.
- Re-test after any change to wiring, sensor mounting, motor driver or track surface.

## 14. Project Team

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

## 15. Acknowledgements

This project was developed as part of an engineering project at the University of Peradeniya.

We acknowledge the contributions of all team members involved in the design, development, programming, implementation and testing of the robot.

---

**Team 56 – Shadow Monarch**  
*University of Peradeniya*
