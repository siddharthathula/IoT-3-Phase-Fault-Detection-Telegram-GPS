# 📟 Master System Wiring Guide (3-Phase Fault Detection)

This is the definitive wiring guide for the entire system involving the **Arduino Uno** and **ESP32 DevKit V1**.

---

## 🏗️ 1. Phase Sensing & Protection (Arduino Uno)
The Arduino handles all high-speed sensing and relay protection.

### A. Current Sensors (ACS712)
| Sensor | Pin | Purpose |
| :--- | :--- | :--- |
| **Neutral (N)** | **A0** | Sensing Neutral/Ground current |
| **Red (R)** | **A1** | Sensing Phase Red current |
| **Yellow (Y)** | **A2** | Sensing Phase Yellow current |
| **Blue (B)** | **A3** | Sensing Phase Blue current |

### B. Relays (Protection)
*These cut the power to the lines when a fault is found.*
| Relay Line | Pin | Direction |
| :--- | :--- | :--- |
| **Phase Red Relay** | **D3** | Trip Phase Red |
| **Phase Yellow Relay** | **D5** | Trip Phase Yellow |
| **Phase Blue Relay** | **D6** | Trip Phase Blue |
| **Neutral Relay** | **D2** | Trip Neutral Line |

### C. Visuals & Audio (Alerts)
| Component | Pin | Note |
| :--- | :--- | :--- |
| **Red LED** | **D8** | Glows when Phase Red is healthy |
| **Yellow LED** | **D11** | Glows when Phase Yellow is healthy |
| **Blue LED** | **D12** | Glows when Phase Blue is healthy |
| **Buzzer** | **D13** | Sounds on any fault |
| **Reset Button** | **D4** | Connect one side to D4, other to GND |
| **LCD 16x2 (I2C)** | **A4 (SDA), A5 (SCL)** | Powered by 5V |

---

## 📡 2. Telegram IoT Gateway (ESP32)
The ESP32 handles the GPS location and Telegram bot alerts.

### A. NEO-6M GPS Module
| GPS Pin | ESP32 Pin | Purpose |
| :--- | :--- | :--- |
| **VCC** | **3V3** | Power (use 3.3V) |
| **GND** | **GND** | Ground |
| **TX** | **GPIO 16 (RX2)** | Receive location data |
| **RX** | **GPIO 17 (TX2)** | Usually not used but connected to GPIO 17 |

### B. Controller Link (Uno <-> ESP32)
*This link sends data from Uno to ESP32 for the Telegram Bot.*
| Arduino Pin | ESP32 Pin | Purpose |
| :--- | :--- | :--- |
| **D10 (TX)** | **GPIO 4 (RX)** | Sending Data packet |
| **D9 (RX)** | **GPIO 5 (TX)** | Receiving (Future use) |
| **GND** | **GND** | **MANDATORY**: Common Ground |

---

---

## ⚡ 3. Power Side Wiring (The 12V DC Test Setup)
This is how the system is currently configured for simulation using 12V DC.

### A. The Path of Power
For each of the 3 Phases (**Red, Yellow, Blue**), follow this sequence:
1.  **12V DC Source (+)**: Connect the **Positive (+)** terminal of your 12V DC power supply to the **Screw Terminal IP+** of the ACS712 Current Sensor for **all three phases**.
2.  **Current Sensor**: The power passes through the sensor. Connect the **Screw Terminal IP-** to the **COM (Common)** pin of the Relay.
3.  **Relay (Protection Switch)**:
    *   Connect the **NO (Normally Open)** pin of the relay to your **Transmission Line (Load)**.
    *   *Note: In the code, the relays are active-HIGH (default), so the NO contact closes when the system is healthy.*
4.  **Load Resistors**: Connect your **100Ω 5W** resistors in series on the lines.
5.  **12V DC Source (-)**: Connect the **Negative (-)** terminal of your 12V DC supply to the **Neutral Line**.

### B. The "Middle Tower" Addition
*   **1k Resistor**: Connect a **1kΩ resistor** at the "Middle Tower" node (the central observation point) to ground/neutral to provide a stable reference or indicator load for the DC simulation.

### C. Fault Simulation Logic
- **LG (Line to Ground) fault**: Use a jumper wire to connect a Phase line (after a resistor) to the **Neutral/Ground Line**. This will spike the current above the `PICKUP_AMPS` threshold (1.0A) and trip the relay.

---

## 🚦 4. Visual & Audio Indicators (User Notes)
Based on your project requirements:
- **No Fault**: All Phase LEDs (**Red, Yellow, Blue**) are **ON**.
- **Fault Occurs**: The LED corresponding to the faulty line will **"Blow" (Turn OFF)** to indicate that the line is dead/tripped.
- **Buzzer**: Sounds continuously until the **Reset Button** is pressed.

---

## 📝 4. Final Connection Steps
1. [ ] Connect all **GND** wires together for a unified ground.
2. [ ] Connect Arduino and ESP32 to their respective power supplies (e.g., USB or 5V source).
3. [ ] **ZERO CALIBRATION**: When you power on the system, keep the transformers/load **DISCONNECTED** for the first 5 seconds. The LCD will show "ZERO CALIBRATION". This ensures the sensors read exactly 0 Amps when starting.
4. [ ] Use 220-330Ω resistors for the LEDs.
5. [ ] Ensure the LCD contrast is adjusted using the potentiometer on the back.
