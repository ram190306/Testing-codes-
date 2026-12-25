#include <WiFi.h>
#include <WebServer.h>
#include <time.h>

// ======================================================
// WIFI
// ======================================================
const char* ssid     = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// ======================================================
// RELAY
// ======================================================
#define RELAY_PIN 23

// Most relay modules are ACTIVE LOW.
// If your relay is ACTIVE HIGH, change these two lines.
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

// ======================================================
// WEB SERVER
// ======================================================
WebServer server(80);

// ======================================================
// TIMER SETTINGS
// ======================================================
int onHour  = 18;
int onMinute = 0;

int offHour = 22;
int offMinute = 0;

bool automaticMode = true;

// ======================================================
// TIMEZONE - INDIA
// UTC +5:30
// ======================================================
const long GMT_OFFSET_SEC = 19800;
const int DAYLIGHT_OFFSET_SEC = 0;

// ======================================================
// RELAY CONTROL
// ======================================================
void lightOn() {
  digitalWrite(RELAY_PIN, RELAY_ON);
}

void lightOff() {
  digitalWrite(RELAY_PIN, RELAY_OFF);
}

bool isLightOn() {
  return digitalRead(RELAY_PIN) == RELAY_ON;
}

// ======================================================
// GET CURRENT TIME STRING
// ======================================================
String getCurrentTime() {

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return "--:--:--";
  }

  char buffer[20];

  sprintf(
    buffer,
    "%02d:%02d:%02d",
    timeinfo.tm_hour,
    timeinfo.tm_min,
    timeinfo.tm_sec
  );

  return String(buffer);
}

// ======================================================
// GET CURRENT DATE
// ======================================================
String getCurrentDate() {

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return "----/--/--";
  }

  char buffer[20];

  sprintf(
    buffer,
    "%04d-%02d-%02d",
    timeinfo.tm_year + 1900,
    timeinfo.tm_mon + 1,
    timeinfo.tm_mday
  );

  return String(buffer);
}

// ======================================================
// WEB PAGE
// ======================================================
String getWebPage() {

  String html = R"rawliteral(
<!DOCTYPE html>

<html>

<head>

<meta name="viewport"
      content="width=device-width, initial-scale=1">

<title>ESP32 Light Timer</title>

<style>

* {
    box-sizing: border-box;
}

body {
    margin: 0;
    padding: 0;
    font-family: Arial, Helvetica, sans-serif;
    background: linear-gradient(135deg,#eaf2ff,#f7f9fc);
    color: #222;
}

.header {
    background: #1266f1;
    color: white;
    padding: 22px 15px;
    text-align: center;
}

.header h1 {
    margin: 0;
    font-size: 27px;
}

.header p {
    margin: 7px 0 0;
    opacity: 0.9;
}

.container {
    width: 95%;
    max-width: 600px;
    margin: 20px auto 40px;
}

.card {
    background: white;
    padding: 20px;
    margin-bottom: 18px;
    border-radius: 16px;
    box-shadow: 0 5px 18px rgba(0,0,0,0.08);
}

.card h2 {
    margin-top: 0;
    font-size: 21px;
}

.clock {
    text-align: center;
    font-size: 48px;
    font-weight: bold;
    color: #1266f1;
    letter-spacing: 2px;
}

.date {
    text-align: center;
    color: #777;
    margin-top: 5px;
}

.status {
    text-align: center;
    padding: 18px;
    border-radius: 12px;
    font-size: 25px;
    font-weight: bold;
    margin-top: 15px;
}

.status-on {
    background: #d8f8df;
    color: #14852d;
}

.status-off {
    background: #ffe0e0;
    color: #c62828;
}

.mode {
    text-align: center;
    margin-top: 10px;
    font-size: 16px;
    color: #555;
}

label {
    display: block;
    font-weight: bold;
    margin-top: 12px;
    margin-bottom: 6px;
}

input[type="time"] {
    width: 100%;
    padding: 13px;
    font-size: 20px;
    border: 1px solid #ccc;
    border-radius: 9px;
}

input[type="submit"] {
    width: 100%;
    padding: 14px;
    margin-top: 18px;
    border: none;
    border-radius: 9px;
    background: #1266f1;
    color: white;
    font-size: 17px;
    font-weight: bold;
}

button {
    width: 100%;
    padding: 14px;
    margin-top: 10px;
    border: none;
    border-radius: 9px;
    color: white;
    font-size: 17px;
    font-weight: bold;
}

.btn-on {
    background: #159447;
}

.btn-off {
    background: #d52b2b;
}

.btn-auto {
    background: #1266f1;
}

.info {
    background: #f2f6fc;
    padding: 13px;
    border-radius: 9px;
    margin-top: 10px;
}

.row {
    display: flex;
    justify-content: space-between;
    padding: 7px 0;
    border-bottom: 1px solid #ddd;
}

.row:last-child {
    border-bottom: none;
}

.footer {
    text-align: center;
    color: #777;
    font-size: 13px;
    padding: 10px;
}

.ip {
    font-weight: bold;
    color: #1266f1;
}

</style>

<script>

function updateClock() {

    fetch('/api/time')
    .then(response => response.json())
    .then(data => {

        document.getElementById("clock").innerHTML =
            data.time;

        document.getElementById("date").innerHTML =
            data.date;

        document.getElementById("lightStatus").innerHTML =
            data.light ? "LIGHT ON" : "LIGHT OFF";

        document.getElementById("lightStatus").className =
            data.light
            ? "status status-on"
            : "status status-off";

        document.getElementById("mode").innerHTML =
            data.auto
            ? "Mode: AUTOMATIC TIMER"
            : "Mode: MANUAL";

    })
    .catch(error => {
        console.log(error);
    });
}

setInterval(updateClock, 1000);

window.onload = updateClock;

</script>

</head>

<body>

<div class="header">

<h1>ESP32 LIGHT CONTROLLER</h1>

<p>Wi-Fi Timer & Automatic Light Control</p>

</div>

<div class="container">

<!-- CURRENT TIME -->

<div class="card">

<h2>Current Time</h2>

<div id="clock" class="clock">
--:--:--
</div>

<div id="date" class="date">
----/--/--
</div>

<div id="lightStatus"
     class="status status-off">
Checking...
</div>

<div id="mode"
     class="mode">
Mode: ---
</div>

</div>


<!-- SET CURRENT TIME -->

<div class="card">

<h2>Set ESP32 Time</h2>

<form action="/set-time" method="GET">

<label>Current Time</label>

<input type="time"
       name="time"
       step="1"
       required>

<input type="submit"
       value="SET CURRENT TIME">

</form>

</div>


<!-- TIMER -->

<div class="card">

<h2>Automatic Timer</h2>

<div class="info">

<div class="row">
<span>Light ON</span>
<strong>)rawliteral";

  if (onHour < 10) html += "0";
  html += String(onHour);
  html += ":";

  if (onMinute < 10) html += "0";
  html += String(onMinute);

  html += R"rawliteral(</strong>
</div>

<div class="row">
<span>Light OFF</span>
<strong>)rawliteral";

  if (offHour < 10) html += "0";
  html += String(offHour);
  html += ":";

  if (offMinute < 10) html += "0";
  html += String(offMinute);

  html += R"rawliteral(</strong>
</div>

</div>

<form action="/set-timer" method="GET">

<label>Light ON Time</label>

<input type="time"
       name="on"
       required>

<label>Light OFF Time</label>

<input type="time"
       name="off"
       required>

<input type="submit"
       value="SAVE TIMER">

</form>

</div>


<!-- MANUAL CONTROL -->

<div class="card">

<h2>Manual Control</h2>

<form action="/light-on">

<button class="btn-on"
        type="submit">
TURN LIGHT ON
</button>

</form>

<form action="/light-off">

<button class="btn-off"
        type="submit">
TURN LIGHT OFF
</button>

</form>

<form action="/automatic">

<button class="btn-auto"
        type="submit">
ENABLE AUTOMATIC MODE
</button>

</form>

</div>


<!-- NETWORK -->

<div class="card">

<h2>Network Information</h2>

<div class="info">

<div class="row">
<span>IP Address</span>
<strong class="ip">)rawliteral";

  html += WiFi.localIP().toString();

  html += R"rawliteral(</strong>
</div>

<div class="row">
<span>Wi-Fi Signal</span>
<strong>)rawliteral";

  html += String(WiFi.RSSI());
  html += " dBm";

  html += R"rawliteral(</strong>
</div>

</div>

</div>

<div class="footer">

ESP32 Automatic Light Timer

</div>

</div>

</body>

</html>

)rawliteral";

  return html;
}

// ======================================================
// HOME
// ======================================================
void handleRoot() {

  server.send(
    200,
    "text/html",
    getWebPage()
  );
}

// ======================================================
// API CURRENT TIME
// ======================================================
void handleApiTime() {

  String json = "{";

  json += "\"time\":\"";
  json += getCurrentTime();
  json += "\",";

  json += "\"date\":\"";
  json += getCurrentDate();
  json += "\",";

  json += "\"light\":";
  json += isLightOn() ? "true" : "false";
  json += ",";

  json += "\"auto\":";
  json += automaticMode ? "true" : "false";

  json += "}";

  server.send(
    200,
    "application/json",
    json
  );
}

// ======================================================
// SET CURRENT TIME
// ======================================================
void handleSetTime() {

  if (!server.hasArg("time")) {

    server.send(
      400,
      "text/plain",
      "Time not provided"
    );

    return;
  }

  String value = server.arg("time");

  int hour = 0;
  int minute = 0;
  int second = 0;

  if (value.length() >= 5) {

    hour = value.substring(0,2).toInt();

    minute = value.substring(3,5).toInt();
  }

  if (value.length() >= 8) {

    second = value.substring(6,8).toInt();
  }

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {

    server.send(
      500,
      "text/plain",
      "Could not read current date"
    );

    return;
  }

  timeinfo.tm_hour = hour;
  timeinfo.tm_min  = minute;
  timeinfo.tm_sec  = second;

  time_t newTime = mktime(&timeinfo);

  struct timeval tv;

  tv.tv_sec = newTime;
  tv.tv_usec = 0;

  settimeofday(
    &tv,
    NULL
  );

  server.sendHeader(
    "Location",
    "/"
  );

  server.send(
    303
  );
}

// ======================================================
// SET TIMER
// ======================================================
void handleSetTimer() {

  if (!server.hasArg("on") ||
      !server.hasArg("off")) {

    server.send(
      400,
      "text/plain",
      "Timer values missing"
    );

    return;
  }

  String onValue =
      server.arg("on");

  String offValue =
      server.arg("off");

  if (onValue.length() >= 5) {

    onHour =
        onValue.substring(0,2).toInt();

    onMinute =
        onValue.substring(3,5).toInt();
  }

  if (offValue.length() >= 5) {

    offHour =
        offValue.substring(0,2).toInt();

    offMinute =
        offValue.substring(3,5).toInt();
  }

  automaticMode = true;

  server.sendHeader(
    "Location",
    "/"
  );

  server.send(
    303
  );
}

// ======================================================
// MANUAL LIGHT ON
// ======================================================
void handleLightOn() {

  automaticMode = false;

  lightOn();

  server.sendHeader(
    "Location",
    "/"
  );

  server.send(
    303
  );
}

// ======================================================
// MANUAL LIGHT OFF
// ======================================================
void handleLightOff() {

  automaticMode = false;

  lightOff();

  server.sendHeader(
    "Location",
    "/"
  );

  server.send(
    303
  );
}

// ======================================================
// AUTOMATIC MODE
// ======================================================
void handleAutomatic() {

  automaticMode = true;

  server.sendHeader(
    "Location",
    "/"
  );

  server.send(
    303
  );
}

// ======================================================
// CHECK TIMER
// ======================================================
void checkTimer() {

  if (!automaticMode) {
    return;
  }

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return;
  }

  int currentMinutes =
      timeinfo.tm_hour * 60 +
      timeinfo.tm_min;

  int startMinutes =
      onHour * 60 +
      onMinute;

  int stopMinutes =
      offHour * 60 +
      offMinute;

  bool shouldBeOn = false;

  // --------------------------------------------------
  // NORMAL TIMER
  // Example:
  // 18:00 -> ON
  // 22:00 -> OFF
  // --------------------------------------------------

  if (startMinutes < stopMinutes) {

    if (currentMinutes >= startMinutes &&
        currentMinutes < stopMinutes) {

      shouldBeOn = true;
    }
    else {

      shouldBeOn = false;
    }
  }

  // --------------------------------------------------
  // OVERNIGHT TIMER
  // Example:
  // 22:00 -> ON
  // 06:00 -> OFF
  // --------------------------------------------------

  else if (startMinutes > stopMinutes) {

    if (currentMinutes >= startMinutes ||
        currentMinutes < stopMinutes) {

      shouldBeOn = true;
    }
    else {

      shouldBeOn = false;
    }
  }

  // --------------------------------------------------
  // SAME TIME
  // --------------------------------------------------

  else {

    shouldBeOn = false;
  }

  if (shouldBeOn) {

    lightOn();

  }
  else {

    lightOff();
  }
}

// ======================================================
// SETUP
// ======================================================
void setup() {

  Serial.begin(115200);

  delay(1000);

  // --------------------------------------------------
  // RELAY
  // --------------------------------------------------

  pinMode(
    RELAY_PIN,
    OUTPUT
  );

  lightOff();

  // --------------------------------------------------
  // WIFI
  // --------------------------------------------------

  WiFi.mode(WIFI_STA);

  WiFi.begin(
    ssid,
    password
  );

  Serial.println();
  Serial.println(
    "Connecting to Wi-Fi..."
  );

  while (
    WiFi.status() != WL_CONNECTED
  ) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();
  Serial.println(
    "Wi-Fi connected"
  );

  Serial.print(
    "ESP32 IP Address: "
  );

  Serial.println(
    WiFi.localIP()
  );

  // --------------------------------------------------
  // NTP TIME
  // --------------------------------------------------

  configTime(
    GMT_OFFSET_SEC,
    DAYLIGHT_OFFSET_SEC,
    "pool.ntp.org",
    "time.nist.gov"
  );

  Serial.println(
    "Synchronizing time..."
  );

  struct tm timeinfo;

  while (
    !getLocalTime(&timeinfo)
  ) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();

  Serial.println(
    "Time synchronized"
  );

  Serial.println(
    getCurrentTime()
  );

  // --------------------------------------------------
  // WEB SERVER ROUTES
  // --------------------------------------------------

  server.on(
    "/",
    handleRoot
  );

  server.on(
    "/api/time",
    handleApiTime
  );

  server.on(
    "/set-time",
    handleSetTime
  );

  server.on(
    "/set-timer",
    handleSetTimer
  );

  server.on(
    "/light-on",
    handleLightOn
  );

  server.on(
    "/light-off",
    handleLightOff
  );

  server.on(
    "/automatic",
    handleAutomatic
  );

  // --------------------------------------------------
  // START SERVER
  // --------------------------------------------------

  server.begin();

  Serial.println(
    "Web server started"
  );

  Serial.println(
    "Open the IP address in your browser."
  );
}

// ======================================================
// LOOP
// ======================================================
void loop() {

  server.handleClient();

  checkTimer();

  delay(100);
}
