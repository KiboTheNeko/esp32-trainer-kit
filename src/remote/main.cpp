#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <espnow.h>

#include "config.h"
#include "protocol.h"

/* ===================== PIN MAP ===================== */
#define JOY_X_PIN   A0    // Joystick X-axis (Analog)
#define JOY_BTN_PIN 5     // Joystick Button (Digital D1)

#define SEND_INTERVAL_MS 50

/* ESP32 MAC comes from include/secrets.h (see config.h) */
uint8_t esp32Mac[6];

/* Packet layout shared with the ESP32 via include/protocol.h */
JoyData myData;

/* ===================== CALLBACKS ===================== */
// Callback when data is sent
void onDataSent(uint8_t *mac_addr, uint8_t sendStatus) {
  Serial.print("Status: ");
  Serial.println(sendStatus == 0 ? "Success" : "Failed");
}

/* ===================== SETUP ===================== */
void setup() {
  Serial.begin(115200);
  memcpy(esp32Mac, ESP32_MAC, sizeof(esp32Mac));
  
  pinMode(JOY_BTN_PIN, INPUT_PULLUP);

  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // Init ESP-NOW
  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Set ESP-NOW Role
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  
  // Register send callback
  esp_now_register_send_cb(onDataSent);
  
  // Register peer (The ESP32)
  esp_now_add_peer(esp32Mac, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);
  
  Serial.println("ESP8266 Joystick Ready");
}

/* ===================== LOOP ===================== */
void loop() {
  // Non-blocking rate limit instead of delay()
  static uint32_t lastSend = 0;
  if (millis() - lastSend < SEND_INTERVAL_MS) return;
  lastSend = millis();

  // Read sensor values
  myData.x = analogRead(JOY_X_PIN);       // 0 - 1024
  myData.btn = !digitalRead(JOY_BTN_PIN); // Inverted because of PULLUP

  // Send message via ESP-NOW
  esp_now_send(esp32Mac, (uint8_t *) &myData, sizeof(myData));

  // Debugging
  Serial.printf("X: %d | BTN: %d\n", myData.x, myData.btn);
}
