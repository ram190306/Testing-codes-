/*   GENFOTECH
  ESP32 GPIO2 LED Web Control
  Connect your phone and ESP32 t
  Open the IP shown in the Serial Monitor.   Print with Serial Monitor check
*/

#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "YOUR_HOTSPOT_NAME";
const char* password = "YOUR_HOTSPOT_PASSWORD";

WebServer server(80);

const int LED_PIN = 2;
bool ledState = false;

void sendPage() {

  String html = "<!DOCTYPE html><html>";
  html += "<head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>ESP32 LED Control</title>";
  html += "<style>";
  html += "body{font-family:Arial;background:#222;color:white;text-align:center;padding-top:50px;}";
  html += ".btn{padding:20px 50px;font-size:25px;border:none;border-radius:10px;margin:15px;}";
  html += ".on{background:#00cc44;color:white;}";
  html += ".off{background:#ff3333;color:white;}";
  html += "</style>";
  html += "</head><body>";

  html += "<h1>ESP32 GPIO 2 LED</h1>";

  html += "<h2>";
  html += ledState ? "LED : ON" : "LED : OFF";
  html += "</h2>";

  html += "<p><a href='/on'><button class='btn on'>ON</button></a></p>";
  html += "<p><a href='/off'><button class='btn off'>OFF</button></a></p>";

  html += "</body></html>";

  server.send(200, "text/html", html);
}

void handleRoot() {
  sendPage();
}

void handleON() {

  ledState = true;

  digitalWrite(LED_PIN, HIGH);

  Serial.println("LED ON");

  sendPage();
}

void handleOFF() {

  ledState = false;

  digitalWrite(LED_PIN, LOW);

  Serial.println("LED OFF");

  sendPage();
}

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println();
  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("-----------------------------");
  Serial.println("WiFi Connected");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.println("-----------------------------");

  server.on("/", handleRoot);
  server.on("/on", handleON);
  server.on("/off", handleOFF);

  server.begin();

  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}
