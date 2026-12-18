# IoT-Based Gas Leakage Detection and Alert System

## Project Description
This project is designed to detect gas leakage using an MQ-2 gas sensor and provide alerts through LEDs, a buzzer, and a 20x4 LCD display.

## Technologies and Components
- Arduino Uno
- MQ-2 Gas Sensor
- 20x4 I2C LCD Display
- Red LED and Green LED
- Buzzer
- Wokwi Simulator
- Arduino C/C++



## Project Screenshot

Here is the simulation of my IoT-Based Gas Leakage Detection and Alert System using Arduino Uno, MQ-2 Gas Sensor, 20x4 LCD Display, LEDs and Buzzer.

![IoT Gas Leakage Detection System](project-screenshot.png)

## Working Principle
The MQ-2 sensor continuously monitors the gas level and sends readings to Arduino Uno.

- **Normal Condition:** Green LED ON, Red LED OFF, Buzzer OFF.
- **Gas Leakage:** Red LED ON, Green LED OFF, Buzzer ON.

The LCD displays the gas sensor reading, threshold value, and system status.

## Features
- Real-time gas level monitoring in simulation.
- Adjustable gas threshold.
- LCD status display.
- Audible gas leakage alert.
- LED-based warning indication.

## Simulation
Developed and tested using Wokwi.

## Author
Raju Shri