# Line Follower Robot (ESP32, 12-Sensor Array)

A differential-drive robot that follows a black line on a white surface, using a custom 12-sensor TCRT5000 array and weighted PD control on an ESP32.

## Demo

<!-- Drag the demo video here in GitHub's web editor -->

## Features

- Custom-soldered array of 12 IR sensors, with the outer sensors offset from the central row to help on turns
- Weighted-average line position, with extra gain on the central sensors
- PD control for steering correction
- Low-pass filter to smooth the error, plus a small dead zone for straight lines
- Reduced speed on sharp turns

## Hardware

| Component | Details |
|---|---|
| Controller | ESP32 DevKit |
| Sensors | 12 × TCRT5000 (analog) |
| Motor driver | TB6612FNG |
| Motors | 2 × N20, 500 RPM |
| Power | Li-ion battery with buck converter (5 V to ESP32) |
| Chassis | Two driven wheels and one passive caster |

## Pin Connections

| TB6612FNG | ESP32 GPIO |
|---|---|
| PWMA (left motor) | 4 |
| AIN1 | 17 |
| AIN2 | 16 |
| PWMB (right motor) | 21 |
| BIN1 | 19 |
| BIN2 | 18 |
| STBY | 5 |

| Sensor | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| GPIO | 13 | 12 | 14 | 27 | 26 | 25 | 33 | 32 | 35 | 34 | 36 | 39 |

## How It Works

1. **Read:** all 12 sensors are read as analog values (0–4095) and scaled to 0–1000. Readings below 200 are treated as noise.
2. **Locate the line:** each reading is multiplied by a gain, and a weighted average (weights −8 to +8) gives the line's offset from the centre.
3. **Filter:** `smoothError = 0.7 × previous + 0.3 × new`. Values below 0.2 are set to zero.
4. **Correct:** `correction = Kp × error + Kd × (change in error)`
5. **Drive:** left speed = base + correction, right speed = base − correction.

If no sensor sees the line, the robot keeps using the last error, so it continues steering in the same direction.

## Tuning Parameters

| Parameter | Value |
|---|---|
| Kp | 15 |
| Kd | 28 |
| Ki | 0 (not used) |
| Base speed (PWM) | 120 |
| Sharp-turn speed (error > 4) | 90 |
| Maximum PWM | 150 |

## Getting Started

1. Install the Arduino IDE and the ESP32 board package.
2. Wire the robot as per the tables above, with a common ground.
3. Open the `.ino` file, select your ESP32 board and port, and upload.
4. Place the robot on the line and power it on. Use the Serial Monitor (115200 baud) to view the error value.

## Possible Improvements

- Automatic sensor calibration at startup
- More gradual speed control based on the size of the error
- Wireless PID tuning

## Team

- Shah Dhriti Bhavin
- Trivedi Kavy Bhavesh
