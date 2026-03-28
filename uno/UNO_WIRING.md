# 🛠️ Arduino Uno Detailed Wiring Guide

This guide covers the connections for the **Sensing and Protection** part of the system.

---

## 1. Power Rails
Connect the Arduino's power to your breadboard rails:
- **Arduino 5V** → Breadboard **Red (+) Rail**
- **Arduino GND** → Breadboard **Blue (-) Rail**

---

## 2. Current Sensors (ACS712)
You have 4 sensors. Each has: **VCC (5V)**, **GND**, and **OUT**.

| Line Sensor | Arduino Analog Pin |
| :--- | :--- |
| **Neutral (N)** | **A0** |
| **Red (Phase 1)** | **A1** |
| **Yellow (Phase 2)** | **A2** |
| **Blue (Phase 3)** | **A3** |

---

## 3. Relays (Protection)
Connect the **IN** pins of your 4-channel relay module.

| Relay Line | Arduino Digital Pin | Note |
| :--- | :--- | :--- |
| **Neutral Relay** | **D2** | Cuts the Neutral line |
| **Red Relay** | **D3** | Cuts Phase Red |
| **Yellow Relay** | **D5** | Cuts Phase Yellow |
| **Blue Relay** | **D6** | Cuts Phase Blue |

---

## 4. LCD Screen (I2C 16x2)
| LCD Pin | Arduino Pin |
| :--- | :--- |
| **VCC** | 5V Rail |
| **GND** | GND Rail |
| **SDA** | **A4** |
| **SCL** | **A5** |

---

## 4. Protection & Alerts
| Component | Arduino Digital Pin | Note |
| :--- | :--- | :--- |
| **Master Relay** | **D7** | Signal to Trip the line |
| **Reset Button** | **D4** | Connect one side to D4, other to GND |
| **Buzzer** | **D13** | Positive (+) to D13, Negative to GND |

---

## 5. Phase Indication LEDs
Connect these with a **220Ω or 330Ω resistor** to protect the Arduino.

| LED Color | Arduino Pin | Resistor | Note |
| :--- | :--- | :--- | :--- |
| **Red** | **D8** | Yes | Phase R Status |
| **Yellow** | **D11** | Yes | Phase Y (Green) Status |
| **Blue** | **D12** | Yes | Phase B Status |

---

## 6. Communication to ESP32
| Function | Arduino Digital Pin | Connect To |
| :--- | :--- | :--- |
| **TX (Send Data)** | **D10** | ESP32 GPIO 4 (RX) |
| **RX (Receive)** | **D9** | ESP32 GPIO 5 (TX) |

---

## 🏁 Checklist Before Powering On
1. [ ] Double-check that all **GND** pins are connected together (Arduino, ESP32, Sensors).
2. [ ] Ensure the **Red (+)** and **Blue (-)** rails are not touching.
3. [ ] Verify that the **Reset Button** is connected to **D4** (as per the code logic I just uploaded).
