/**
 * ESP32 DEV KIT V1 - TELEGRAM ALERT GATEWAY
 * - Receives fault data from Arduino Uno
 * - Sends instant Telegram alerts with Google Maps location
 * - Provides live status via /status command
 *
 * Target: ESP32 DevKit V1
 */

#include <ArduinoJson.h>
#include <TinyGPS++.h>
#include <UniversalTelegramBot.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>

// --- CONFIGURATION ---
const char *ssid = "WiFi";
const char *password = "wordpass";
const char *botToken = "7942940782:AAFtOAeJOIC35JgJ0GQaGraj83X7NWbpbzw";
const char *chatID = "5785351066";

// Pin Mapping for DevKit V1
#define GPS_RX 16 // GPIO 16 (RX2)
#define GPS_TX 17 // GPIO 17 (TX2)
#define UNO_RX 4  // GPIO 4
#define UNO_TX 5  // GPIO 5
// ---------------------

WiFiClientSecure client;
UniversalTelegramBot bot(botToken, client);
TinyGPSPlus gps;
HardwareSerial SerialGPS(2);
HardwareSerial SerialUno(1);

unsigned long lastTimeBotRan;
int FT = 1;
int MAP = 0;
float I_Neutral, I_Red, I_Green, I_Blue;
String lastLat = "0.000";
String lastLon = "0.000";
bool faultActive = false;

String getFaultName() {
  switch (FT) {
  case 1:
    return "✅ Healthy";
  case 2:
    return "❗ Three Phase Fault";
  case 3:
    return "❗ Double Line to Ground";
  case 4:
    return "❗ Line to Line Fault";
  case 5: {
    // Determine which phase has the highest current surge
    if (I_Red > I_Green && I_Red > I_Blue)
      return "❗ SLG (RED PHASE)";
    if (I_Green > I_Red && I_Green > I_Blue)
      return "❗ SLG (YELLOW PHASE)";
    if (I_Blue > I_Red && I_Blue > I_Green)
      return "❗ SLG (BLUE PHASE)";
    return "❗ SLG (Phase Grounded)";
  }
  default:
    return "✅ Healthy";
  }
}

void handleNewMessages(int numNewMessages) {
  for (int i = 0; i < numNewMessages; i++) {
    String text = bot.messages[i].text;
    String chat_id = String(bot.messages[i].chat_id);

    if (text == "/status") {
      String status = "*SYSTEM STATUS:* " + getFaultName() + "\n\n";
      status += "🔴 Red: " + String(I_Red, 1) + " A\n";
      status += "🟢 Green: " + String(I_Green, 1) + " A\n";
      status += "🔵 Blue: " + String(I_Blue, 1) + " A\n";
      status += "⚪ Neutral: " + String(I_Neutral, 1) + " A\n\n";
      status +=
          "📍 [Device Location](https://www.google.com/maps?q=" + lastLat +
          "," + lastLon + ")";
      bot.sendMessage(chat_id, status, "Markdown");
    }

    if (text == "/start") {
      String welcome = "Welcome to Transmission Fault Monitor.\n";
      welcome += "Click a button below for quick stats:";

      // Professional Keyboard Layout
      String keyboardJson = "[[\"/status\"], [\"/start\"]]";
      bot.sendMessageWithReplyKeyboard(chat_id, welcome, "", keyboardJson,
                                       true);
    }
  }
}

void setup() {
  Serial.begin(115200);

  // Initialize GPS and Arduino communication
  SerialGPS.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);
  SerialUno.begin(9600, SERIAL_8N1, UNO_RX, UNO_TX); // Matched with Uno 9600

  // Connect to WiFi
  WiFi.begin(ssid, password);
  client.setInsecure(); // Required for Telegram bot

  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");

  String startMsg =
      "📡 *Transmission Fault System Online*\nClick /status to begin.";
  String keyboardJson = "[[\"/status\"]]";
  bot.sendMessageWithReplyKeyboard(chatID, startMsg, "Markdown", keyboardJson,
                                   true);
}

void loop() {
  // 1. Process GPS data
  while (SerialGPS.available() > 0) {
    if (gps.encode(SerialGPS.read())) {
      if (gps.location.isValid()) {
        lastLat = String(gps.location.lat(), 6);
        lastLon = String(gps.location.lng(), 6);
      }
    }
  }

  // 2. Read Fault Data from Arduino Uno
  if (SerialUno.available()) {
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, SerialUno);
    if (!error) {
      FT = doc["FT"];
      MAP = doc["MAP"];
      I_Neutral = doc["I1"];
      I_Red = doc["I2"];
      I_Green = doc["I3"];
      I_Blue = doc["I4"];

      // 2.5 Notify on new Fault (Debounced)
      static unsigned long lastNotifyTime = 0;
      if (FT > 1 && !faultActive && (millis() - lastNotifyTime > 5000)) {
        String msg = "🚨 *EMERGENCY: FAULT DETECTED!*\n";
        msg += "Type: " + getFaultName() + "\n";
        msg += "Distance: " + String(MAP) + " KM\n\n";
        msg += "📍 [Google Maps Location](https://www.google.com/maps?q=" +
               lastLat + "," + lastLon + ")";

        if (bot.sendMessage(chatID, msg, "Markdown")) {
          faultActive = true;
          lastNotifyTime = millis();
        }
      } else if (FT == 1) {
        faultActive = false;
        lastNotifyTime = 0; // Reset cooldown for next fault
      }
    }
  }

  // 3. Handle Telegram Commands
  if (millis() > lastTimeBotRan + 1000) {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    while (numNewMessages) {
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    lastTimeBotRan = millis();
  }
}
