# Smart Vehicle Parking Assistant Using ESP8266 and KiwisIoT 🚗

## About the Project

The **Smart Vehicle Parking Assistant Using KiwisIoT** is an IoT-based project designed to help drivers monitor the distance between their vehicle and nearby obstacles.

This project uses an ESP8266 NodeMCU, an HC-SR04 ultrasonic sensor, and an active buzzer to measure obstacle distance and provide audible parking warnings.

The ultrasonic sensor continuously measures the distance to nearby objects. Based on the measured distance, the ESP8266 determines the parking condition and controls the buzzer.

The collected information is also transmitted to the KiwisIoT cloud platform through Wi-Fi, allowing users to monitor parking distance and warning status through an online dashboard.

## Features

- Real-time obstacle distance measurement.
- Ultrasonic-based parking assistance.
- Audible warning using an active buzzer.
- Three parking conditions: SAFE DISTANCE, APPROACHING, and STOP.
- Automatic buzzer control based on obstacle distance.
- Cloud-based monitoring using KiwisIoT.
- Remote parking status visualization.

## Hardware Components

- ESP8266 NodeMCU
- HC-SR04 Ultrasonic Sensor
- Active Buzzer
- Resistors for the ECHO voltage divider
- Connecting wires
- Regulated power supply

## Circuit Connections

| HC-SR04 / Component | ESP8266 NodeMCU |
|---|---|
| TRIG | D5 |
| ECHO | D6 through voltage divider |
| VCC | Suitable 5V supply |
| GND | GND |
| Buzzer control | D7 through suitable driver |

**Important:** The HC-SR04 ECHO output is commonly 5V. Use a voltage divider or suitable level shifter before connecting it to the ESP8266 GPIO. The ESP8266 operates with 3.3V GPIO logic.

## Parking Distance Conditions

The system uses three distance conditions.

| Distance | Parking Condition | Buzzer |
|---|---|---|
| Above 100 cm | SAFE DISTANCE | OFF |
| 50–100 cm | APPROACHING | Intermittent |
| 50 cm or below | STOP | Continuous |

These are demonstration thresholds and can be adjusted according to the installation requirements.

## KiwisIoT Dashboard

The KiwisIoT platform is used to receive and visualize the parking information.

The project sends three data values:

| Channel | Data | Description |
|---|---|---|
| Channel 0 | Float | Obstacle distance in cm |
| Channel 1 | String | Parking condition |
| Channel 2 | Integer | Buzzer status (0 or 1) |

Users can monitor the measured distance, current parking condition, and buzzer status through the KiwisIoT dashboard.

## How It Works

The HC-SR04 ultrasonic sensor generates ultrasonic waves and measures the time taken for the reflected signal to return.

The ESP8266 receives the echo duration and calculates the distance between the sensor and the obstacle.

Based on the calculated distance, the controller identifies the parking condition and operates the active buzzer.

When an obstacle is far away, the buzzer remains OFF. When the vehicle approaches an obstacle, the buzzer produces intermittent warnings. When the obstacle reaches the configured stopping threshold, the buzzer produces a continuous warning.

The ESP8266 also sends the measured distance, parking condition, and buzzer status to KiwisIoT through Wi-Fi.

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Arduino Library
- PubSubClient dependency

**KiwisIoT Library:** The KiwisIoT library is included in the KiwisIoT GitHub repository. You can use the repository's included library files when setting up the project in Arduino IDE.

## Applications

- Garage parking assistance.
- Vehicle obstacle-distance monitoring.
- Indoor parking assistance prototypes.
- Smart parking experiments.
- Educational IoT projects.
- Ultrasonic-based obstacle detection.

## Future Improvements

- Add multiple ultrasonic sensors for front and rear obstacle detection.
- Introduce different buzzer warning intervals based on distance.
- Add mobile notifications.
- Include parking history and distance analysis.
- Develop a visual parking assistance interface.

## Disclaimer

This project is developed as an educational IoT parking assistance prototype. The HC-SR04 sensor may produce inaccurate readings depending on obstacle shape, surface, angle, and environmental conditions.

This system is not a certified vehicle safety device and should not replace driver observation or certified parking assistance systems.

## Project Tutorial

Explore the complete project tutorial on Hackster.io:

**[Smart Vehicle Parking Assistant Using KiwisIoT](https://www.hackster.io/kirusokumar/smart-vehicle-parking-assistant-using-kiwisiot-2490ea)**

## Useful KiwisIoT Links

🌐 **KiwisIoT Website:**  
https://kiwisiot.in/

🚀 **KiwisIoT Example Projects:**  
https://github.com/Kiwistron/KiwisIoT-Projects

---

## Happy Building! 🚀

Thanks for visiting this project! I hope it helps you explore how ultrasonic sensors and IoT technology can make vehicle parking assistance smarter.

Keep experimenting, keep building, and keep exploring IoT with **KiwisIoT!**