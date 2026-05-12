#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

const char* ssid = "You n";
const char* password = "dharsh28";

#define BOTtoken "8209771730:AAHc26-iG6bMWbYcO8WpWoL3BVlyAVcWFPo"
#define CHAT_ID "7284996257"

WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

#define PIR_PIN 13
#define LED_PIN 14

unsigned long lastBotCheck = 0;
bool motionState = false;

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  client.setInsecure(); // skip SSL certificate check
  bot.sendMessage(CHAT_ID, "🤖 Bot started!", "");
}

void loop() {
  if (millis() - lastBotCheck > 1000) {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    lastBotCheck = millis();
  }

  bool motionDetected = digitalRead(PIR_PIN);
  if (motionDetected && !motionState) {
    motionState = true;
    digitalWrite(LED_PIN, HIGH);
    bot.sendMessage(CHAT_ID, "⚡ Motion detected! Lights ON 😎", "");
    Serial.println("Motion detected!");
  }

  if (!motionDetected && motionState) {
    motionState = false;
    digitalWrite(LED_PIN, LOW);
    bot.sendMessage(CHAT_ID, "😴 No motion detected. Lights OFF.", "");
    Serial.println("No motion detected.");
  }

  delay(100);
}