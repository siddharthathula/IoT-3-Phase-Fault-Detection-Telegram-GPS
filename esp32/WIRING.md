# 🔌 Three Phase Fault Detection — Wiring Guide

## 1. Arduino Uno Connections

### Current Sensors (ACS712)
- **VCC** → 5V
- **GND** → GND
- **OUT (Phase A)** → **A0**
- **OUT (Phase B)** → **A1**
- **OUT (Phase C)** → **A2**
- **OUT (Neutral/Gnd)** → **A3**

### Relays (Active Low/High)
- **Relay 1 (Phase A)** → **Pin 2**
- **Relay 2 (Phase B)** → **Pin 3**
- **Relay 3 (Phase C)** → **Pin 4**
- **Relay 4 (Alarm)** → **Pin 5**

### 16x2 LCD (I2C)
- **SDA** → **A4**
- **SCL** → **A5**
- **VCC** → 5V
- **GND** → GND

---

## 2. ESP32 Connections

### GPS Module (NEO-6M)
- **VCC** → 3.3V (Check your module, some take 5V)
- **GND** → GND
- **TX** → **GPIO 16** (RX2)
- **RX** → **GPIO 17** (TX2)

### Arduino Communication
- **ESP32 RX (GPIO 4)** ← **Arduino TX (Pin 1)**
- **ESP32 TX (GPIO 5)** → **Arduino RX (Pin 0)**
- **GND** → Common GND

---

## 3. Power Schematic (Conceptual)

```mermaid
graph TD
    AC[3 Phase AC Line] -->|Through| CT[Current Transformers/Sensors]
    CT -->|Signal| Uno[Arduino Uno]
    Uno -->|Trip| R[Relays]
    Uno -->|Status| LCD[I2C LCD 16x2]
    Uno -->|UART| ESP[ESP32]
    GPS[NEO-6M GPS] -->|Location| ESP
    ESP -->|IoT/Alert| Web[WiFi / Phone]
```

## 4. Fault Detection Table

| Fault Type | Sensor State | Action |
| :--- | :--- | :--- |
| **Healthy** | All 3 Phases Balanced | None |
| **LG (Phase A)** | Phase A > Limit AND Gnd/Neutral > Limit | Trip Relay 1 |
| **LL (A-B)** | Phase A & B > Limit | Trip Relay 1 & 2 |
| **LLL** | All Phases > Limit | Trip All Relays |
