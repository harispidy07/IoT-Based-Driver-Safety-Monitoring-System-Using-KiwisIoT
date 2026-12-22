# 🚗 IoT-Based Driver Safety Monitoring System Using KiwisIoT

## 📌 About the Project

The **IoT-Based Driver Safety Monitoring System** is an IoT-based safety monitoring prototype designed to observe driver eye-blink activity and provide alerts when prolonged eye closure is detected.

The system uses an ESP8266 NodeMCU, an IR eye-blink sensor, a NEO-6M GPS module, and an active buzzer. It monitors eye activity, detects possible drowsiness conditions, and provides an audible alert. GPS information can also be collected and sent to the KiwisIoT cloud platform for remote monitoring.

## ✨ Features

- Driver eye-blink activity monitoring.
- Detection of prolonged eye closure.
- Audible alert using an active buzzer.
- GPS location monitoring.
- Real-time safety status updates.
- Cloud-based monitoring using KiwisIoT.
- Remote access to monitoring information.

## 🧰 Hardware Components

| Component                        |    Quantity |
| -------------------------------- | ----------: |
| ESP8266 NodeMCU                  |           1 |
| IR Eye-Blink Sensor              |           1 |
| NEO-6M GPS Module                |           1 |
| Active Buzzer                    |           1 |
| NPN Transistor and Base Resistor |       1 set |
| Jumper Wires                     | As required |
| Breadboard                       |           1 |
| USB Cable / Power Supply         |           1 |

## 🔌 Circuit Connections

### IR Eye-Blink Sensor

| Sensor Pin | ESP8266 Pin                       |
| ---------- | --------------------------------- |
| VCC        | According to module specification |
| GND        | GND                               |
| OUT        | D7                                |

### NEO-6M GPS Module

| GPS Pin | ESP8266 Pin                       |
| ------- | --------------------------------- |
| TX      | D5 (GPS data to ESP8266)          |
| RX      | D6 (ESP8266 data to GPS)          |
| GND     | GND                               |
| VCC     | According to module specification |

### Active Buzzer

| Buzzer Connection | ESP8266 / Circuit                       |
| ----------------- | --------------------------------------- |
| Control signal    | D2 through a suitable transistor driver |
| Positive supply   | According to buzzer specification       |
| GND               | Common GND                              |

**Note:** ESP8266 GPIO pins operate at 3.3V and are not 5V tolerant. Verify the voltage levels of the IR sensor and GPS module before connecting them. Use a suitable driver for the buzzer rather than drawing excessive current directly from a GPIO pin.

## ☁️ KiwisIoT Dashboard Configuration

The KiwisIoT platform receives driver monitoring and GPS information.

Configure the following channels:

| Channel ID | Parameter           | Data Type |
| ---------- | ------------------- | --------- |
| 0          | Eye Status          | String    |
| 1          | Driver Safety Alert | String    |
| 2          | GPS Location        | String    |
| 3          | GPS Fix Status      | String    |

The dashboard can display the driver's eye status, safety alert condition, GPS coordinates, and GPS fix availability.

## ⚙️ How It Works

1. The ESP8266 initializes the IR eye-blink sensor, GPS module, and buzzer.
2. The IR sensor monitors the driver's eye activity.
3. The system identifies eye closure based on the sensor output.
4. If the eye remains closed beyond the configured threshold (2 seconds in the prototype), a possible drowsiness alert is generated.
5. The active buzzer is activated to provide an audible warning.
6. The NEO-6M GPS module receives satellite information and provides location coordinates when a GPS fix is available.
7. The ESP8266 sends driver safety status and GPS information to the KiwisIoT platform.
8. Users can monitor the available information through the KiwisIoT dashboard.

## 💻 Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Library
- TinyGPSPlus Library
- SoftwareSerial Library, if used by the implementation
- Wi-Fi connection
- KiwisIoT account and Topic ID

## 📊 Monitoring Information

The system provides the following information:

- Eye activity status.
- Possible prolonged eye-closure alert.
- Buzzer alert status.
- GPS location coordinates.
- GPS fix availability.
- Driver safety monitoring status.

GPS location updates depend on satellite reception. Indoor environments and obstructed locations may prevent the GPS module from obtaining a reliable fix.

## 🌍 Applications

- Driver safety monitoring demonstrations.
- Fleet monitoring prototypes.
- Transportation safety projects.
- IoT-based vehicle monitoring.
- Driver awareness and alert systems.

## 🚀 Future Improvements

- Integrate a camera-based eye monitoring system.
- Add steering and vehicle movement monitoring.
- Integrate additional driver behavior sensors.
- Develop a centralized fleet monitoring dashboard.
- Add emergency notification functionality.
- Improve detection using multiple sensor inputs.

## ⚠️ Disclaimer

This project is an educational prototype and is not a certified driver drowsiness detection or vehicle safety system. A single IR eye-blink sensor can be affected by sensor positioning, ambient lighting, glasses, and driver movement. It may not reliably identify drowsiness.

The system must not replace proper driver attention, rest, or certified vehicle safety equipment. Test the prototype while the vehicle is stationary. Do not mount sensors where they obstruct the driver's vision.

## 📖 Project Tutorial

For the complete project tutorial, hardware setup, implementation, and demonstration, visit:

[IoT-Based Driver Safety Monitoring System Using KiwisIoT – Hackster.io](https://www.hackster.io/harispidy07/iot-based-driver-safety-monitoring-system-using-kiwisiot-2f7b1f)

## 🔗 Useful Links

- **KiwisIoT Platform:** https://kiwisiot.in
- **KiwisIoT GitHub Projects:** https://github.com/Kiwistron/KiwisIoT-Projects

The KiwisIoT library is included in the GitHub repository.

## ❤️ Recommendation

I use the KiwisIoT platform for developing and managing IoT monitoring projects. I also find the KiwisIoT Pro account useful when working on multiple projects and expanding dashboard-based monitoring requirements.

If you plan to develop multiple IoT applications, you can explore the Pro account based on your needs.

---

**Developed by Hariprasath S**

_Building smarter IoT solutions with ESP8266 and KiwisIoT._
