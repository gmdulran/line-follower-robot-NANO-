# PID Line-Following Robot

### Team 56 – Shadow Monarch
**University of Peradeniya**

An autonomous PID-based line-following robot developed using an Arduino Nano, QTR sensor array and TB6612FNG dual motor driver.

The robot uses an eight-channel sensing arrangement and a PID control algorithm to estimate line position, calculate tracking error and adjust motor speeds for autonomous navigation.

---

## 1. Project Overview

A line-following robot is an autonomous mobile robot designed to follow a predefined path using sensors that detect the contrast between a line and its surrounding surface.

This project implements a PID-based control system to continuously correct the robot's movement according to the detected line position.

### Project Objectives

- Design and develop an autonomous line-following robot.
- Implement PID control for line tracking.
- Interface an eight-channel sensor array with an Arduino Nano.
- Control two DC motors using the TB6612FNG motor driver.
- Implement special turning behaviour for sharp curves.
- Improve tracking stability through PID parameter tuning.

## 2. Robot Showcase

![PID Line Following Robot](media/robot.jpg)

*Figure 1: Team 56 PID Line-Following Robot.*

Additional photographs can be added to the `media/` directory.

## 3. Hardware Components

| Component | Function |
|---|---|
| Arduino Nano | Main processing and control unit |
| QTR-8RC Sensor Array | Line detection |
| TB6612FNG Motor Driver | Dual motor control |
| DC Motors | Robot movement |
| Robot Chassis | Mechanical structure |
| Battery | Power supply |

## 4. System Architecture

The robot follows a continuous sensing and control process.

1. **Sensor Acquisition:** The sensor array provides readings corresponding to the surface beneath the robot.
2. **Position Estimation:** Sensor readings are processed using a weighted-average calculation.
3. **Error Calculation:** The estimated line position is compared with the desired centre position.
4. **PID Processing:** The controller calculates a correction using proportional, integral and derivative terms.
5. **Motor Control:** The correction is used to adjust the left and right motor commands.
6. **Sharp-Turn Detection:** A separate turning routine is activated when the absolute tracking error exceeds a predefined limit.

## 5. PID Control Algorithm

The robot uses a Proportional–Integral–Derivative (PID) controller to minimize line-tracking error.

The general PID equation is:

\[
u(t)=K_p e(t)+K_i\int e(t)\,dt+
K_d\frac{de(t)}{dt}
\]

Where:

- \(e(t)\) = Tracking error
- \(K_p\) = Proportional gain
- \(K_i\) = Integral gain
- \(K_d\) = Derivative gain
- \(u(t)\) = Control correction

### PID Implementation

The controller calculates the three terms:

**Proportional term**

Responds to the current tracking error.

**Integral term**

Accumulates previous tracking errors.

**Derivative term**

Responds to the change in tracking error.

The calculated correction is applied to the motor speeds:

\[
V_L=V_B-u
\]

\[
V_R=V_B+u
\]

Where:

- \(V_L\) = Left motor command
- \(V_R\) = Right motor command
- \(V_B\) = Base motor speed
- \(u\) = PID correction

The motor commands are constrained to the range of 0–255 during normal tracking.

### PID Parameters

The following values are defined in the current Arduino implementation.

| Parameter | Value |
|---|---:|
| Base Speed | 190 |
| \(K_p\) | 75 |
| \(K_i\) | 0.001 |
| \(K_d\) | 30 |
| Sensor Threshold | 800 |
| Sharp-Turn Error Limit | 4 |

These parameters can be adjusted experimentally to improve tracking performance.

## 6. Sensor Position Calculation

The program processes eight sensor readings and calculates a weighted-average position.

The general calculation is:

\[
P=\frac{\sum_{i=0}^{7}iS_i}
{\sum_{i=0}^{7}S_i}
\]

Where:

- \(P\) = Estimated line position
- \(i\) = Sensor index
- \(S_i\) = Sensor reading used in the weighted calculation

The desired centre position is:

\[
P_{\text{centre}}=\frac{8-1}{2}=3.5
\]

Therefore, the tracking error is:

\[
e=P-3.5
\]

A positive or negative error indicates that the detected position is displaced from the centre.

The implementation uses a threshold of 800 to determine which sensor readings contribute to the weighted calculation.

## 7. Sharp-Turn Detection

In addition to normal PID tracking, the program includes a separate sharp-turn routine.

The condition is:

\[
|e|>4
\]

When this condition is satisfied, the program enters the `sharpTurn()` function.

The function generates different motor commands depending on the direction of the tracking error.

This is intended to provide a stronger turning response when the robot moves significantly away from the centre of the track.

## 8. Software and Development

**Development environment:**

- Arduino IDE 2.3.4
- Arduino Nano
- Arduino C/C++

**Main software functions:**

| Function | Purpose |
|---|---|
| `setup()` | Initializes motor pins and serial communication |
| `loop()` | Main sensing and control cycle |
| `readSensors()` | Reads sensor inputs and calculates position |
| `moveMotors()` | Sends motor commands |
| `sharpTurn()` | Handles sharp-turn conditions |

## 9. Pin Configuration

The following pin assignments are defined in the Arduino program.

| Arduino Pin | Function |
|---|---|
| D5 | Motor A PWM |
| D9 | Motor B PWM |
| D6 | Motor A direction 1 |
| D7 | Motor A direction 2 |
| D10 | Motor B direction 1 |
| D11 | Motor B direction 2 |
| A0–A7 | Sensor input channels |

## 10. Installation and Setup

1. Clone the repository:

   ```bash
   git clone https://github.com/gmdulran/line-follower-robot-NANO-.git
   ```

2. Open the Arduino source file using Arduino IDE 2.3.4.

3. Connect the Arduino Nano to the computer.

4. Select the appropriate board and communication port.

5. Verify the sensor and motor-driver connections.

6. Compile and upload the program.

7. Place the robot on the track and test its operation.

## 11. PID Tuning and Calibration

PID tuning is important for achieving stable and accurate line following.

- Adjust \(K_p\) to control the response to tracking error.
- Adjust \(K_i\) to reduce accumulated tracking error.
- Adjust \(K_d\) to improve damping and reduce oscillations.
- Adjust the base speed to balance operating speed and tracking stability.
- Calibrate the sensor threshold according to the track surface.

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
