/**
 * FINAL REFINED THREE PHASE FAULT DETECTION SYSTEM - V2.2 (BUZZER & SLG FIX)
 * - 4 Current Sensors (A0-A3)
 * - 4 Relays (D2, D3, D5, D6)
 * - 3 Phase LEDs (D8, D11, D12)
 * - Telegram Bot Integration (via ESP32)
 */

#include <ArduinoJson.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <Wire.h>

// --- SETTINGS ---
LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial espComm(9, 10); // RX, TX to ESP32

// SENSOR CONFIGURATION
// If you have ACS712-05B use 185.0
// If you have ACS712-20A use 100.0
const float SENSITIVITY = 100.0;
double pickup_value =
    0.70;             // Increased threshold to 700mA to avoid false triggers
int faultCounter = 0; // Counter for noise debouncing

// Relay Pins
const int relayN = 2; // Neutral Relay
const int relayR = 3; // Phase Red Relay
const int relayY = 5; // Phase Yellow Relay
const int relayB = 6; // Phase Blue Relay

const int resetPin = 4;   // Reset button
const int buzzerPin = 13; // Alarm

// Phase Status LEDs
const int ledR = 8;
const int ledY = 11;
const int ledB = 12;

float offsetN, offsetR, offsetY, offsetB;
int FT = 1;
int MAP = 0;
float I_Neutral, I_Red, I_Green, I_Blue;
float P_Red, P_Yellow, P_Blue;   // Power in Watts
float V_Red, V_Yellow, V_Blue;   // Tower Volts
const float LINE_VOLTAGE = 12.0; // Assume 12V DC for power calculation

float getDistance(float voltage);

void setup() {
  pinMode(relayN, OUTPUT);
  pinMode(relayR, OUTPUT);
  pinMode(relayY, OUTPUT);
  pinMode(relayB, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledB, OUTPUT);
  pinMode(resetPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  // Relays start CLOSED
  digitalWrite(relayN, LOW);
  digitalWrite(relayR, LOW);
  digitalWrite(relayY, LOW);
  digitalWrite(relayB, LOW);
  digitalWrite(ledR, HIGH);
  digitalWrite(ledY, HIGH);
  digitalWrite(ledB, HIGH);

  lcd.init();
  lcd.backlight();
  Serial.begin(9600);
  espComm.begin(9600); // Lowered from 115200 for Uno stability

  lcd.print(" TRANSMISSION ");
  lcd.setCursor(0, 1);
  lcd.print("     LINE     ");
  delay(1500);

  lcd.clear();
  lcd.print("ZERO CALIBRATION");
  lcd.setCursor(0, 1);
  lcd.print("DO NOT DRAW CURR");

  float sN = 0, sR = 0, sY = 0, sB = 0;
  for (int i = 0; i < 200; i++) { // More samples for ultra-stable baseline
    sN += analogRead(A0);
    sR += analogRead(A1);
    sY += analogRead(A2);
    sB += analogRead(A3);
    delay(5);
  }
  offsetN = sN / 200.0;
  offsetR = sR / 200.0;
  offsetY = sY / 200.0;
  offsetB = sB / 200.0;

  lcd.clear();
  lcd.print("READY!");
  delay(1000);
  lcd.clear();
}

float getVal(int pin, float offset) {
  long val = 0;
  for (int i = 0; i < 50; i++) { // Increased averaging for High Sensitivity
    val += (analogRead(pin) - offset);
  }
  float amps = (val / 50.0 * 5000.0 / 1024.0) / SENSITIVITY;
  return abs(amps);
}

void loop() {
  I_Neutral = getVal(A0, offsetN);
  I_Red = getVal(A1, offsetR);
  I_Green = getVal(A2, offsetY);
  I_Blue = getVal(A3, offsetB);

  // Tower Voltage Calculation (V = I * R, where R = 1k resistor)
  V_Red = I_Red * 1000.0;
  V_Yellow = I_Green * 1000.0;
  V_Blue = I_Blue * 1000.0;

  // Power Calculation (P = V_source * I)
  P_Red = I_Red * LINE_VOLTAGE;
  P_Yellow = I_Green * LINE_VOLTAGE;
  P_Blue = I_Blue * LINE_VOLTAGE;

  bool Red_Line = (I_Red > pickup_value);
  bool Green_Line = (I_Green > pickup_value);
  bool Blue_Line = (I_Blue > pickup_value);
  bool Neutral_Line = (I_Neutral > pickup_value);

  // Fault Verification Logic (Filters out random noise spikes)
  if (Red_Line || Green_Line || Blue_Line || Neutral_Line) {
    faultCounter++;
  } else {
    faultCounter = 0;
  }

  // SYSTEM TRIPS ONLY AFTER 5 CONSECUTIVE READINGS (Increased for stability)
  if (faultCounter >= 5) {

    // 1. CUT POWER INSTANTLY
    digitalWrite(relayN, HIGH);
    digitalWrite(relayR, HIGH);
    digitalWrite(relayY, HIGH);
    digitalWrite(relayB, HIGH);

    // 2. ACTIVATE BUZZER (Compatible with both Active & Passive)
    digitalWrite(buzzerPin, HIGH);
    tone(buzzerPin, 1000);

    // 3. INDICATE FAULTY LINE
    if (Red_Line)
      digitalWrite(ledR, LOW);
    if (Green_Line)
      digitalWrite(ledY, LOW);
    if (Blue_Line)
      digitalWrite(ledB, LOW);

    // 4. CLASSIFY & UI - Line 1: Fault Type, Line 2: Details
    lcd.clear();
    if (Red_Line && Blue_Line && Green_Line) {
      FT = 2;
      lcd.print("3-PHASE FAULT");
      lcd.setCursor(0, 1);
      lcd.print("ALL PHASES TRIP");
    } else if ((Red_Line && Blue_Line) || (Blue_Line && Green_Line) ||
               (Green_Line && Red_Line)) {
      if (Neutral_Line) {
        FT = 3;
        lcd.print("DL TO GROUND");
        lcd.setCursor(0, 1);
        if (Red_Line && Green_Line)
          lcd.print("RED+YELLOW+GND");
        else if (Green_Line && Blue_Line)
          lcd.print("YELLOW+BLUE+GND");
        else
          lcd.print("RED+BLUE+GND");
      } else {
        FT = 4;
        lcd.print("LINE TO LINE");
        lcd.setCursor(0, 1);
        if (Red_Line && Green_Line)
          lcd.print("RED + YELLOW");
        else if (Green_Line && Blue_Line)
          lcd.print("YELLOW + BLUE");
        else
          lcd.print("RED + BLUE");
      }
    } else {
      FT = 5;
      lcd.print("SL TO GROUND");
      lcd.setCursor(0, 1);
      if (Red_Line)
        lcd.print("RED LINE SHORT");
      else if (Green_Line)
        lcd.print("YELLOW LN SHORT");
      else if (Blue_Line)
        lcd.print("BLUE LINE SHORT");
      else
        lcd.print("NEUTRAL FAULT");
    }

    // --- CALIBRATED DISTANCE MAPPING ---
    float max_v = max(V_Red, max(V_Yellow, V_Blue));
    MAP = getDistance(max_v);

    delay(2000); // Show fault name for 2 seconds
    lcd.clear();
    lcd.print("DISTANCE: ");
    lcd.print(MAP);
    lcd.print("KM");
    lcd.setCursor(0, 1);
    lcd.print("PRESS TO RESET");

    // 5. SEND INSTANT ALERT DATA
    sendStatus();

    // 6. LOCK SYSTEM & SYNC DATA
    while (digitalRead(resetPin) == HIGH) {
      delay(2000);
      sendStatus();
    }

    // 6. CLEAR FAULT (After Button Press)
    digitalWrite(relayN, LOW);
    digitalWrite(relayR, LOW);
    digitalWrite(relayY, LOW);
    digitalWrite(relayB, LOW);
    digitalWrite(ledR, HIGH);
    digitalWrite(ledY, HIGH);
    digitalWrite(ledB, HIGH);
    digitalWrite(buzzerPin, LOW);
    noTone(buzzerPin);
    lcd.clear();
  } else {
    // Alternate between Volts and Distance every 2 seconds
    static uint32_t lastDisplaySwap = 0;
    static bool showDistance = false;
    if (millis() - lastDisplaySwap > 2000) {
      showDistance = !showDistance;
      lastDisplaySwap = millis();
    }

    // Line 1: Labels
    lcd.setCursor(0, 0);
    lcd.print(" R-V   Y-V   B-V");

    // Line 2: Values (Volts or Distance)
    lcd.setCursor(0, 1);
    char bufR[6], bufY[6], bufB[6];

    if (showDistance) {
      lcd.print("DIST: ");
      float max_v = max(V_Red, max(V_Yellow, V_Blue));
      lcd.print(getDistance(max_v));
      lcd.print(" KM       ");
    } else {
      dtostrf(V_Red, 4, 1, bufR);
      dtostrf(V_Yellow, 4, 1, bufY);
      dtostrf(V_Blue, 4, 1, bufB);
      lcd.print(bufR);
      lcd.print(" ");
      lcd.print(bufY);
      lcd.print(" ");
      lcd.print(bufB);
    }

    sendStatus();
    delay(100);
  }
}

void displayFault(String msg) {
  lcd.clear();
  lcd.print(msg);
  lcd.setCursor(0, 1);
  lcd.print("DIST: ");
}

void sendStatus() {
  StaticJsonDocument<256> doc;
  doc["FT"] = FT;
  doc["MAP"] = MAP;
  doc["I1"] = I_Neutral;
  doc["I2"] = I_Red;
  doc["I3"] = I_Green;
  doc["I4"] = I_Blue;
  doc["P1"] = P_Red;
  doc["P2"] = P_Yellow;
  doc["P3"] = P_Blue;
  serializeJson(doc, espComm);
  espComm.println();
}

// Distance Mapping Function - Placeholder Logic
float getDistance(float voltage) {
  // --- USER CALIBRATION NEEDED ---
  // Replace these values with your tower measurement data
  if (voltage >= 0.8)
    return 2.0; // Direct Short / Tower 1
  if (voltage >= 0.4)
    return 4.0; // Tower 2
  if (voltage >= 0.2)
    return 6.0; // Tower 3
  if (voltage >= 0.1)
    return 8.0; // Tower 4
  return 0.0;   // Normal
}
