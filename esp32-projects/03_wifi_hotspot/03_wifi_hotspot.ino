#include <WiFi.h>

// Hotspot name and password
const char* ssid = "ESP32_Hotspot";
const char* password = "12345678";   // Minimum 8 characters

void setup() {
  Serial.begin(115200);

  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);

  Serial.println("ESP32 Hotspot Started!");
  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  // Your code here
}
