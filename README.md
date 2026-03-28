# ⚡ Smart 3-Phase Transmission Fault Detection with Telegram & GPS

**An IoT-enabled protective relaying system for real-time monitoring and fault localization.**

![Project Status](https://img.shields.io/badge/Status-Industrial%20Grade-success)
![Hardware](https://img.shields.io/badge/Hardware-Arduino%20Uno%20%2B%20ESP32-blue)
![IoT](https://img.shields.io/badge/IoT-Telegram%20Bot%20%2B%20GPS-orange)

The **IoT 3-Phase Fault Detection System** is designed to protect electrical transmission lines from short-circuits and grounding faults. It identifies the type of fault (SLG, LLG, L-L, or 3-Phase), trips the corresponding protection relays, and instantly broadcasts the GPS location of the fault to a Telegram Bot for emergency maintenance.

## 🚀 "Click-Worthy" Features
- **🚨 Instant Telegram Alerts**: Get detailed fault reports (Current values, Fault type) directly on your smartphone.
- **📍 GPS Fault Mapping**: Integrated **NEO-6M GPS** module provides clickable Google Maps links to the exact location of the tripped line.
- **🛡️ 4-Channel Relay Protection**: High-speed protection logic that isolates the line within milliseconds of a surge detection.
- **📊 Live System Status**: Use the `/status` command in Telegram to query live current levels (Red, Yellow, Blue, Neutral) from anywhere in the world.
- **📟 LCD Dashboard**: Local real-time monitoring with auto-calibration and distance estimation.

## 🛠️ System Architecture
- **Arduino Uno (The Guard)**: Performs high-speed analog sampling of current via ACS712 sensors and manages relay trips.
- **ESP32 (The Gateway)**: Handles WiFi connectivity, GPS data processing, and secure communication with the Telegram API.
- **Sensor Fusion**: Aggregates data from 4x ACS712 current sensors to perform sequence parsing for fault classification.

## 📂 Project Structure
- `uno/`: Contains the high-speed sensing and protection firmware (Arduino Uno).
- `esp32/`: Contains the IoT gateway and Telegram Bot firmware (ESP32).
- `docs/`: Comprehensive master wiring guides and testing procedures.

## ⚙️ Setup & Calibration
1. **Flash Uno**: Upload the code in `uno/` to your Arduino.
2. **Flash ESP32**: Configure your WiFi SSID/Password in `esp32/` and upload to your ESP32.
3. **Zero Calibration**: Ensure no load is connected for the first 5 seconds of boot-up for precise current sensor offsets.
4. **Link Up**: Connect Arduino `D10 (TX)` to ESP32 `GPIO 4 (RX)` for data sync.

## 📄 License
MIT License - Open for industrial and research use.
