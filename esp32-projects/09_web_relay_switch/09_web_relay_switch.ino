#include <WiFi.h>
#include <WebServer.h>

// ===============================
// WiFi Details
// ===============================
const char* ssid = "your hotspot name";
const char* password = "password";

WebServer server(80);

// ===============================
// LED / Relay GPIO
// ===============================
#define LED_PIN 23

// Web switch state
bool ledState = LOW;

// ===============================
// Webpage
// ===============================
String webpage() {

  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta name="viewport"
      content="width=device-width, initial-scale=1">

<title>ESP32 LED Control</title>

<style>

body {
  font-family: Arial;
  text-align: center;
  background: #f2f2f2;
  margin-top: 50px;
}

h2 {
  color: #333;
}

p {
  font-size: 20px;
}

/* Switch */
.switch {
  position: relative;
  display: inline-block;
  width: 60px;
  height: 34px;
}

.switch input {
  display: none;
}

.slider {
  position: absolute;
  cursor: pointer;
  top: 0;
  left: 0;
  right: 0;
  bottom: 0;

  background: #ccc;

  transition: 0.4s;
}

.slider:before {
  position: absolute;

  content: "";

  height: 26px;
  width: 26px;

  left: 4px;
  bottom: 4px;

  background: white;

  transition: 0.4s;
}

/* Switch ON */
input:checked + .slider {
  background: #4CAF50;
}

/* Switch button movement */
input:checked + .slider:before {
  transform: translateX(26px);
}

/* Round switch */
.slider.round {
  border-radius: 34px;
}

.slider.round:before {
  border-radius: 50%;
}

</style>

</head>

<body>

<h2>ESP32 LED / Relay Control</h2>

<p>GPIO 23</p>

<label class="switch">

<input type="checkbox"
       onchange="toggle(this.checked)"
)rawliteral";

  // Show current web switch state
  if (ledState) {
    page += "checked";
  }

  page += R"rawliteral(>

<span class="slider round"></span>

</label>

<p id="status">OFF</p>

<script>

function toggle(state) {

  var x = new XMLHttpRequest();

  x.open(
    "GET",
    "/toggle?state=" + (state ? 1 : 0),
    true
  );

  x.send();

  // Update status
  if (state) {
    document.getElementById("status").innerHTML = "ON";
  }
  else {
    document.getElementById("status").innerHTML = "OFF";
  }
}

</script>

</body>
</html>
)rawliteral";

  return page;
}

// ===============================
// Main Webpage
// ===============================
void handleRoot() {

  server.send(
    200,
    "text/html",
    webpage()
  );
}

// ===============================
// Toggle GPIO
// ===============================
void handleToggle() {

  int state = server.arg("state").toInt();

  ledState = state;

  // =================================
  // ACTIVE LOW LOGIC
  //
  // Web ON  -> GPIO LOW
  // Web OFF -> GPIO HIGH
  // =================================

  if (ledState) {

    digitalWrite(LED_PIN, LOW);

  } else {

    digitalWrite(LED_PIN, HIGH);

  }

  Serial.print("Web Switch: ");

  if (ledState) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }

  Serial.print("GPIO 23: ");

  Serial.println(
    digitalRead(LED_PIN) == LOW
      ? "LOW"
      : "HIGH"
  );

  server.send(
    200,
    "text/plain",
    "OK"
  );
}

// ===============================
// Setup
// ===============================
void setup() {

  Serial.begin(115200);

  // GPIO 23 output
  pinMode(LED_PIN, OUTPUT);

  // Initial state
  // Web switch OFF
  // GPIO HIGH
  digitalWrite(LED_PIN, HIGH);

  Serial.println();
  Serial.println("==============================");
  Serial.println("ESP32 LED / Relay Controller");
  Serial.println("==============================");

  // Connect WiFi
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();

  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");

  Serial.println(
    WiFi.localIP()
  );

  // Web server routes
  server.on(
    "/",
    handleRoot
  );

  server.on(
    "/toggle",
    handleToggle
  );

  // Start server
  server.begin();

  Serial.println("Web Server Started");
  Serial.println("==============================");
}

// ===============================
// Loop
// ===============================
void loop() {

  server.handleClient();
}
