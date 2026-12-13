# PID Line-Following Robot

### Team 56 – Shadow Monarch | University of Peradeniya

A PID-based autonomous line-following robot developed using an **Arduino Nano**, **QTR-8RC Reflectance Sensor Array**, and **TB6612FNG Motor Driver**.

The robot detects a track using infrared reflectance sensors and continuously adjusts its motor speeds using a Proportional–Integral–Derivative (PID) control algorithm to follow the line accurately and smoothly.

---

## 1. Project Overview

A line-following robot is an autonomous mobile robot designed to navigate a predefined path by detecting a contrasting line on a surface.

This project implements a PID-based control system to minimize tracking error and improve the robot's ability to follow a line, particularly through curves and changes in direction.

**Main objectives:**
- Develop an autonomous line-following robot.
- Implement PID control for accurate line tracking.
- Interface an Arduino Nano with a QTR-8RC sensor array.
- Control DC motors using a TB6612FNG motor driver.
- Improve stability and responsiveness through PID tuning.

## 2. Robot Showcase

<!-- Add robot photographs to the media folder -->

![Line Following Robot](media/robot.jpg)

*Figure 1: Completed PID Line-Following Robot.*

Additional photographs and demonstration videos can be added here.

## 3. Hardware Components

| Component | Description |
|---|---|
| Arduino Nano | Main microcontroller |
| QTR-8RC Sensor Array | Infrared reflectance sensing |
| TB6612FNG | Dual DC motor driver |
| DC Motors | Robot locomotion |
| Robot Chassis | Mechanical structure |
| Battery | Power supply |

## 4. System Architecture

The robot operates through a continuous sensing, processing and motor-control cycle.

1. **Line Detection:** The QTR-8RC sensor array detects the reflectance difference between the line and the surrounding surface.
2. **Position Estimation:** The sensor readings are processed to estimate the position of the line relative to the robot.
3. **Error Calculation:** The difference between the desired line position and the measured position is calculated.
4. **PID Processing:** The PID controller calculates the correction required to minimize the tracking error.
5. **Motor Control:** The TB6612FNG motor driver adjusts the motor speeds to steer the robot towards the line.

## 5. PID Control Algorithm

The robot uses a Proportional–Integral–Derivative (PID) controller to calculate the motor speed correction.

The control equation is:

\[
u(t)=K_p e(t)+K_i\int e(t)\,dt+K_d\frac{de(t)}{dt}
\]

Where:

- \(e(t)\) = Line tracking error
- \(K_p\) = Proportional gain
- \(K_i\) = Integral gain
- \(K_d\) = Derivative gain
- \(u(t)\) = PID control output

**PID components:**

- **Proportional (P):** Responds to the current tracking error.
- **Integral (I):** Accounts for accumulated tracking error.
- **Derivative (D):** Responds to the rate of change of error.

The resulting PID output is used to adjust the left and right motor speeds, allowing the robot to correct its direction continuously.

## 6. Software and Development

**Development environment:**
- Arduino IDE
- Arduino Nano
- Embedded C/C++ (Arduino framework)

**Main software functions:**
- Sensor data acquisition
- Line position calculation
- PID error calculation
- Motor speed control
- Continuous autonomous navigation

## 7. Installation and Setup

1. Clone this repository:

   ```bash
   git clone https://github.com/gmdulran/line-follower-robot-NANO-.git
   ```

2. Open the Arduino project in the Arduino IDE.

3. Connect the Arduino Nano to your computer.

4. Select the appropriate board and COM port.

5. Install any required libraries.

6. Upload the program to the Arduino Nano.

7. Place the robot on the line-following track and test its operation.

## 8. PID Tuning

The PID gains determine the response and stability of the robot.

The controller can be tuned by adjusting:

- \(K_p\): Controls the response to tracking error.
- \(K_i\): Reduces persistent tracking error.
- \(K_d\): Helps reduce oscillations and improve response.

The gains should be experimentally adjusted to achieve stable and accurate line following.

## 9. Project Team

**Team 56 – Shadow Monarch**

University of Peradeniya

*Team members:*
– SASANKA H.B.D. 
– SENARATNE S.H. 
– SENEVIRATHNE H.A.K.  
– SILVA D.G.N.S. 
– SRIHARAN K. 
– THANUSH V. 
– UDANTHA K.P.A.

## 10. Acknowledgements

This project was developed as part of an engineering project at the University of Peradeniya.

Special appreciation to everyone who contributed to the design, development, implementation and testing of the robot.

---

**Developed by Team 56 – Shadow Monarch**

*University of Peradeniya*
