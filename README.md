Line-Following Robot - Arduino Project
======================================

This is an Arduino-based line-following robot that uses three IR sensors to detect and follow a black line on a white surface. The robot adjusts its movement depending on which sensor(s) detect the line, and has basic handling for curves and situations where the line is lost.

Overview
--------

The robot has three IR sensors positioned on the front — left, center, and right — and two DC motors for movement. Based on the readings from the sensors, the robot can go straight, turn left or right, or perform recovery maneuvers when it loses track of the line.

Hardware
--------

- Arduino Uno (or compatible board)
- 3 IR line sensors
- Motor driver (L298N, L293D, or similar)
- 2 DC motors
- 2 wheels + chassis
- 1 caster wheel (optional)
- Power source (battery pack)
- Jumper wires
- LED (optional)

Pin Configuration
-----------------

| Arduino Pin | Connected To        | Purpose                      |
|-------------|---------------------|------------------------------|
| A0          | Right IR Sensor     | Digital input                |
| A1          | Center IR Sensor    | Digital input                |
| A2          | Left IR Sensor      | Digital input                |
| 3           | Speed Control Pin   | Enables motor driver (PWM)   |
| 5           | Right Motor Power   | Controls motor speed (PWM)   |
| 6           | Left Motor Power    | Controls motor speed (PWM)   |
| 7           | Right Motor Turn    | Direction control            |
| 8           | Left Motor Turn     | Direction control            |
| 13          | LED                 | Status indicator (optional)  |

How It Works
------------

The robot constantly checks the state of the IR sensors and acts based on these rules:

- Center sensor ON (line detected), sides OFF → go forward
- Left sensor ON → turn left
- Right sensor ON → turn right
- Left and Right sensors ON (center OFF) → attempt to zigzag and find line
- All sensors OFF → reverse and scan around

The robot uses PWM to control motor speed and digital pins to manage direction.

Functions
---------

- `Forward()` – Moves forward as long as the center sensor sees the line.
- `MoveLeft()` / `MoveRight()` – Turns in place to re-align with the line.
- `HandleZigZag()` – Tries left and right alternately until it finds the line again.
- `CheckAround()` – Scans in a pattern to relocate the line when it’s lost.

const int Variation = 160;     // How much to slow down during turning
```cpp
const int SpeedValue = 255;    // Max speed (0-255)

You can adjust the movement behavior by changing the following constants:
- `Reverse()` – Moves backward briefly, then checks surroundings.
- `UpdateSensors()` – Reads all three sensor values.

Tuning
------

You can adjust the movement behavior by changing the following constants:

```cpp
const int SpeedValue = 255;    // Max speed (0-255)
const int Variation = 160;     // How much to slow down during turning
