# 🔌 Final Integration: LCD & ESP32-Uno Link

Follow these steps to finish the "Brain" of your system.

---

## 1. Connecting the LCD Screen (I2C)
Your 16x2 LCD uses the I2C Protocol (only 4 wires).

| LCD Pin | Arduino Uno Pin | Note |
| :--- | :--- | :--- |
| **VCC** | **5V** | Power |
| **GND** | **GND** | Ground |
| **SDA** | **A4** | Data Line |
| **SCL** | **A5** | Clock Line |

---

## 2. Connecting ESP32 to Arduino Uno
This allows the Uno to tell the ESP32 to "Send a Telegram Alert".

| Arduino Uno Pin | ESP32 Pin (DevKit V1) | Note |
| :--- | :--- | :--- |
| **GND** | **GND** | **MANDATORY**: Common Ground |
| **Pin 10 (TX)** | **GPIO 4 (RX)** | Uno sends data to ESP32 |
| **Pin 9 (RX)** | **GPIO 5 (TX)** | ESP32 sends commands to Uno |

> [!IMPORTANT]
> **COMMON GROUND**: If you don't connect the GND of both boards together, they will not be able to "hear" each other!

> [!WARNING]
> **Voltage Safety**: The ESP32 is a 3.3V device. The Arduino Uno is a 5V device. 
> - Ideally, use a **Level Shifter** or a **Voltage Divider** (1k and 2k resistors) on the Arduino TX → ESP32 RX line to protect the ESP32.
> - For the ESP32 TX → Arduino RX line, it usually works directly (3.3V is "High" enough for Arduino).

---

## 2. ESP32 to NEO-6M GPS
This allows the ESP32 to get the precise fault coordinates.

| NEO-6M Pin | ESP32 Pin (DevKit V1) | Note |
| :--- | :--- | :--- |
| **VCC** | **3V3** | Power for GPS |
| **GND** | **GND** | Ground |
| **TX** | **GPIO 16 (RX2)** | GPS Data to ESP32 |
| **RX** | **GPIO 17 (TX2)** | Usually not used, but connect for sync |

---

## 3. Simplified Connection Diagram

```mermaid
graph TD
    subgraph Arduino Uno
        A_RX[D9 RX]
        A_TX[D10 TX]
        A_GND[GND]
    end

    subgraph ESP32 DevKit V1
        E_TX[GPIO 5 TX]
        E_RX[GPIO 4 RX]
        E_RX2[GPIO 16 RX2]
        E_TX2[GPIO 17 TX2]
        E_GND[GND]
        E_3V3[3V3]
    end

    subgraph NEO-6M GPS
        G_TX[TX]
        G_RX[RX]
        G_VCC[VCC]
        G_GND[GND]
    end

    A_TX ---|Level Shifter| E_RX
    A_RX --- E_TX
    A_GND --- E_GND
    
    G_TX --- E_RX2
    G_RX --- E_TX2
    G_VCC --- E_3V3
    G_GND --- E_GND
```

---

## 4. Full System Summary (Review)
- **Arduino**: Reads current, trips relays, updates LCD.
- **ESP32**: Reads GPS, sends Telegram alerts, replies to `/status`.
- **Power**: Use a shared 5V power supply, but ensure the ESP32 gets its own 3.3V (via its onboard regulator).
