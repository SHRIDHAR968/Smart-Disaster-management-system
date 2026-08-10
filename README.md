# Smart Disaster Management System
Description:


An ESP32-based IoT disaster monitoring and alert system developed and tested using the **Wokwi online simulator**. The system monitors conditions such as fire, gas leakage, flooding, heavy rainfall, high temperature, human motion, and emergency SOS. It provides local alerts through an LCD, RGB LED, buzzer, and relay, while **Blynk IoT** enables real-time monitoring and mobile push notifications.

 🧪 **Simulation:** The complete circuit and program are implemented and tested in **Wokwi**, with potentiometers used to simulate rain and water-level sensors.
## ✨ Features

- 🔥 Fire & gas leak detection
- 🌊 Flood monitoring
- 🌧️ Heavy rain detection
- 🌡️ High temperature detection
- 🚶 Motion detection
- 🚨 Emergency SOS button
- 📟 16×2 I2C LCD
- 🔴🟢🔵 RGB LED status indication
- 🔊 Buzzer & relay alert
- ☁️ Blynk IoT dashboard
- 📱 Mobile push notifications

## 🧰 Components

- ESP32 DevKit
- DHT22
- MQ-2 Gas Sensor
- PIR Motion Sensor
- 2 × Potentiometers (rain & water-level simulation)
- RGB LED
- 16×2 I2C LCD
- Piezo Buzzer
- Relay Module
- Push Button

## 🔌 Pin Configuration

| Component | ESP32 |
|---|---:|
| DHT22 | GPIO 4 |
| MQ-2 | GPIO 34 |
| Rain | GPIO 35 |
| Water Level | GPIO 32 |
| PIR | GPIO 14 |
| SOS Button | GPIO 13 |
| Relay | GPIO 18 |
| Buzzer | GPIO 25 |
| RGB Red | GPIO 26 |
| RGB Blue | GPIO 27 |
| RGB Green | GPIO 33 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |

## 🧪 Simulation

Developed and tested using **Wokwi**.

Potentiometers are used to simulate:
- Rain sensor
- Water-level sensor

## ☁️ Blynk

Blynk provides:

- Real-time sensor monitoring
- System status
- Disaster notifications

Virtual Pins:

`V0` Temperature | `V1` Humidity | `V2` Gas | `V3` Rain | `V4` Water | `V5` Motion | `V6` Status

## ▶️ How to Run

1. Open the project in Wokwi.
2. Add your Blynk credentials.
3. Start the simulation.
4. Change sensor values to simulate disaster conditions.
5. Monitor the LCD, RGB LED, buzzer, relay, and Blynk dashboard.
6. Simulator Link:https://wokwi.com/projects/471579363873580033

## 🚀 Future Improvements

- GPS location tracking
- ESP32-CAM
- GSM/SMS alerts
- AI/ML-based prediction
- LoRa communication
- Cloud data storage
