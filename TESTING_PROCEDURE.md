# 🧪 System Testing & Verification Guide

Follow these steps to safely test your **Three Phase Fault Detection System** after hardware assembly.

---

## ⚠️ Safety Precautions
- **Heat Output**: The **100Ω 5W** resistors will get **VERY HOT** during fault simulation. Handle them with pliers or wait for them to cool. Do not touch them while the power is ON.
- **Low Voltage First**: If possible, carry out initial tests with a low-voltage transformer (e.g., 12V AC) before moving to higher voltages.

---

## 🟢 Test 1: Power-Up & Calibration
1. **Setup**: Disconnect all loads/transformers from the current sensors.
2. **Action**: Plug in the Arduino Uno and ESP32 USB cables.
3. **Check**:
   - The LCD should display **"ZERO CALIBRATION"** for 5 seconds.
   - All 3 Phase LEDs (**Red, Yellow, Blue**) should turn **ON**.
   - The LCD should display **"Healthy"** or show nearly **0.0A** for each phase.

---

## 🔴 Test 2: LG (Line-to-Ground) Fault Simulation
1. **Setup**: Connect your transformers to the lines so current flows.
2. **Action**: Use a **100Ω 10W resistor** to bridge the **Red Phase Line** and the **Neutral Line**.
3. **Expectation**:
   - **Buzzer**: Alarm sounds immediately.
   - **Relays**: All 4 relays should click (Trip).
   - **LEDs**: The **Red LED** turns **OFF** (others stay on).
   - **LCD**: Displays **"SL TO GROUND"** and Distance (e.g., 8KM).
   - **Telegram**: You receive a notification: "🚨 EMERGENCY: FAULT DETECTED! Type: SL to Ground".

---

## 🟡 Test 3: LL (Line-to-Line) Fault Simulation
1. **Action**: Reset the system. Now bridge the **Yellow Phase** and **Blue Phase** using the 100Ω resistor.
2. **Expectation**:
   - **LCD**: Displays **"LINE TO LINE"**.
   - **LEDs**: Both **Yellow** and **Blue** LEDs turn **OFF**.
   - **Telegram**: Alert shows "Type: Line to Line".

---

## 🔄 Test 4: System Reset
1. **Action**: While the buzzer is sounding, press the **Reset Button** connected to Pin 4.
2. **Expectation**:
   - The Buzzer stops immediately.
   - The Relays click back to the CLOSED position.
   - All LEDs turn back **ON**.
   - The LCD returns to showing current readings.

---

## 📡 Test 5: Telegram Status Check
1. **Action**: Open your Telegram bot and click the **/status** button.
2. **Expectation**:
   - The bot replies with the current Ampere readings for all 4 lines and a Google Maps link.
