#include <ESP8266WiFi.h>
#include <espnow.h>

/* ===================== PIN MAP ===================== */
#define JOY_X_PIN   A0    // Joystick X-axis (Analog)
#define JOY_BTN_PIN 5     // Joystick Button (Digital D1)

/* ===================== CONFIG ===================== */
// REPLACE THIS with your ESP32's MAC Address
uint8_t esp32Mac[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; 

/* ===================== DATA STRUCT ===================== */
// This MUST match the ESP32's JoyData struct exactly
typedef struct {
  int x;
  bool btn;
} JoyData;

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
  // Read sensor values
  myData.x = analogRead(JOY_X_PIN);       // 0 - 1024
  myData.btn = !digitalRead(JOY_BTN_PIN); // Inverted because of PULLUP

  // Send message via ESP-NOW
  esp_now_send(esp32Mac, (uint8_t *) &myData, sizeof(myData));

  // Debugging
  Serial.printf("X: %d | BTN: %d\n", myData.x, myData.btn);

  delay(50); // Small delay to prevent flooding
}
