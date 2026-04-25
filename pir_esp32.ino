#include <WiFi.h>
#include <HTTPClient.h>

// WiFi
const char* SSID     = "ny SSID WiFi anao";
const char* PASSWORD = "ny mot de passe WiFi anao";

// Telegram
const String BOT_TOKEN = "Ny bot token anao";
const String CHAT_ID   = "ny ID profile anao";

// PIR
const int PIR_PIN = 14;

// Réglages
const unsigned long COOLDOWN_MS = 10000;

bool lastState = LOW;
unsigned long lastAlert = 0;

void sendTelegram(const String& msg) {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  String url = "https://api.telegram.org/bot" + BOT_TOKEN + "/sendMessage";

  http.begin(url);
  http.addHeader("Content-Type", "application/json");

  String body = "{\"chat_id\":\"" + CHAT_ID + "\",\"text\":\"" + msg + "\"}";
  http.POST(body);

  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT); // IMPORTANT

  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connexion WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi OK");

  Serial.println("Calibration PIR...");
  delay(60000); // 60s obligatoire pour HC-SR501

  sendTelegram("Systeme actif - surveillance OK");
}

void loop() {
  bool currentState = digitalRead(PIR_PIN);

  // Détection du front montant
  if (currentState == HIGH && lastState == LOW) {
    unsigned long now = millis();

    if (now - lastAlert > COOLDOWN_MS) {
      Serial.println(">>> Mouvement detecte !");
      sendTelegram("Mouvement detecte !");
      lastAlert = now;
    } else {
      Serial.println("Cooldown actif");
    }
  }

  lastState = currentState;

  delay(100);
}