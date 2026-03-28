# 🖼️ Visual Wiring & Flowchart Guide

This guide provides a high-fidelity visual representation of your **Three Phase Fault Detection System**.

## 🔌 System Wiring Diagram
The diagram below illustrates the physical wiring between the sensing unit (Arduino), the communication unit (ESP32), and the power lines.

![Full System Wiring Diagram](file:///home/siddhartha/.gemini/antigravity/brain/c29d2f64-3cd8-4600-ab2a-19373a871594/full_system_wiring_diagram.png)

---

## 🗺️ Official Circuit Schematic
This version provides the professional EDA schematic symbols and net-connections.

![Full Circuit Schematic](file:///home/siddhartha/.gemini/antigravity/brain/c29d2f64-3cd8-4600-ab2a-19373a871594/full_circuit_schematic.png)

---

## ⚡ Power Path Flowchart
This is the sequence for each of the 3 phases as per your requirements:

```mermaid
graph LR
    subgraph "Power Source"
        T[Transformer]
    end

    subgraph "Sensing & Protection"
        S[ACS712 Sensor]
        R[Relay Module]
    end

    subgraph "System Output"
        L[Transmission Line / Load]
    end

    T -- "Output" --> S
    S -- "IP+ Pin" --> S_Logic[Internal Chip]
    S_Logic -- "IP- Pin" --> R_COM[Relay COM]
    R_COM -- "Internal Switch" --> R_NO[Relay NO]
    R_NO -- "Circuit" --> L
```

---

## 📍 Quick Reference Pinout Table

| Component | Function | Connection |
| :--- | :--- | :--- |
| **ACS712 Sensors** | Current Monitoring | **A0, A1, A2, A3** |
| **Relay Module** | Trip / Protection | **D2, D3, D5, D6** |
| **Phase LEDs** | Visual Status | **D8, D11, D12** |
| **LCD Display** | User Interface | **A4 (SDA), A5 (SCL)** |
| **Reset Button** | Manual System Clear | **D4** |
| **ESP32 Link** | Data to Telegram | **D10 (TX) -> GPIO4 (RX)** |

---

## 📜 How it Works (Logic Flow)
1. **Startup**: System performs a 5-second **Zero Calibration** to clear sensor noise.
2. **Monitoring**: Arduino reads the 4 sensors 500 times per second.
3. **Trip**: If any current exceeds the `pickup_value`, all 4 Relays trip instantly.
4. **Alert**: The faulty phase's **LED turns OFF** and an **Emergency Telegram Alert** is sent with GPS coordinates.
5. **Reset**: System remains safely locked until the physical **Reset Button** is pressed.
