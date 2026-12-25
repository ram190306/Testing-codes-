#include <WiFi.h>
#include <WebServer.h>
#include <time.h>

// =====================================================
// WiFi Details
// =====================================================
const char* ssid = "your hotspot name";
const char* password = "password";

WebServer server(80);

// =====================================================
// GPIO
// =====================================================
#define LED_PIN 23

// Active LOW
// ON  = LOW
// OFF = HIGH

bool ledState = false;

// =====================================================
// Timer Settings
// =====================================================
bool timerEnabled = false;

int onHour = 8;
int onMinute = 0;

int offHour = 18;
int offMinute = 0;

// Prevent repeated switching in same minute
int lastTimerMinute = -1;

// =====================================================
// Time Zone - India
// =====================================================
const char* ntpServer = "pool.ntp.org";

const long gmtOffset_sec = 19800;   // UTC +5:30
const int daylightOffset_sec = 0;

// =====================================================
// Set GPIO
// =====================================================
void setOutput(bool state)
{
  ledState = state;

  if (ledState) {
    // Web ON
    digitalWrite(LED_PIN, LOW);
  }
  else {
    // Web OFF
    digitalWrite(LED_PIN, HIGH);
  }

  Serial.print("Output: ");

  if (ledState) {
    Serial.println("ON - GPIO LOW");
  }
  else {
    Serial.println("OFF - GPIO HIGH");
  }
}

// =====================================================
// Get Current Time
// =====================================================
String getTimeString()
{
  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return "Time unavailable";
  }

  char buffer[20];

  strftime(
    buffer,
    sizeof(buffer),
    "%H:%M:%S",
    &timeinfo
  );

  return String(buffer);
}

// =====================================================
// Timer Function
// =====================================================
void checkTimer()
{
  if (!timerEnabled) {
    return;
  }

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return;
  }

  int currentHour = timeinfo.tm_hour;
  int currentMinute = timeinfo.tm_min;

  // Only process once per minute
  int currentTotalMinutes =
    currentHour * 60 + currentMinute;

  if (currentTotalMinutes == lastTimerMinute) {
    return;
  }

  lastTimerMinute = currentTotalMinutes;

  int currentTime =
    currentHour * 60 + currentMinute;

  int onTime =
    onHour * 60 + onMinute;

  int offTime =
    offHour * 60 + offMinute;

  // -------------------------------------------------
  // Normal schedule
  // Example:
  // ON  08:00
  // OFF 18:00
  // -------------------------------------------------

  if (onTime < offTime) {

    if (currentTime == onTime) {

      Serial.println("TIMER: ON");

      setOutput(true);
    }

    if (currentTime == offTime) {

      Serial.println("TIMER: OFF");

      setOutput(false);
    }
  }

  // -------------------------------------------------
  // Overnight schedule
  // Example:
  // ON  22:00
  // OFF 06:00
  // -------------------------------------------------

  else if (onTime > offTime) {

    if (currentTime == onTime) {

      Serial.println("TIMER: ON");

      setOutput(true);
    }

    if (currentTime == offTime) {

      Serial.println("TIMER: OFF");

      setOutput(false);
    }
  }
}

// =====================================================
// Webpage
// =====================================================
String webpage()
{
  String page = R"rawliteral(

<!DOCTYPE html>

<html>

<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>ESP32 Timer Control</title>

<style>

body {
  font-family: Arial;
  text-align: center;
  background: #f2f2f2;
  margin: 0;
  padding: 20px;
}

.container {
  max-width: 500px;
  margin: auto;
  background: white;
  padding: 25px;
  border-radius: 15px;
  box-shadow: 0 3px 10px rgba(0,0,0,0.15);
}

h2 {
  color: #333;
}

.time {
  font-size: 32px;
  font-weight: bold;
  margin: 15px;
}

.status {
  font-size: 22px;
  font-weight: bold;
  margin: 15px;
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

input:checked + .slider {
  background: #4CAF50;
}

input:checked + .slider:before {
  transform: translateX(26px);
}

.slider.round {
  border-radius: 34px;
}

.slider.round:before {
  border-radius: 50%;
}

/* Timer */

.timerBox {
  margin-top: 25px;
  padding: 20px;

  background: #f7f7f7;

  border-radius: 12px;
}

input[type="time"] {

  font-size: 20px;

  padding: 8px;

  margin: 8px;

  border: 1px solid #ccc;

  border-radius: 6px;
}

button {

  margin-top: 15px;

  padding: 12px 25px;

  font-size: 17px;

  border: none;

  border-radius: 7px;

  background: #2196F3;

  color: white;

  cursor: pointer;
}

button:hover {
  background: #1976D2;
}

.timerStatus {
  margin-top: 15px;
  font-size: 18px;
}

</style>

</head>

<body>

<div class="container">

<h2>ESP32 LED / Relay Control</h2>

<div>
GPIO 23
</div>

<div class="time" id="clock">
--:--:--
</div>

<div>

Manual Control

</div>

<br>

<label class="switch">

<input
type="checkbox"
id="manualSwitch"
onchange="manualToggle(this.checked)"
>

<span class="slider round"></span>

</label>

<div class="status"
id="status">

OFF

</div>


<!-- TIMER -->

<div class="timerBox">

<h3>Automatic Timer</h3>

<label>

ON Time

<br>

<input
type="time"
id="onTime"
>

</label>

<br>

<label>

OFF Time

<br>

<input
type="time"
id="offTime"
>

</label>

<br>

<label>

<input
type="checkbox"
id="timerEnable"
>

Enable Timer

</label>

<br>

<button onclick="saveTimer()">

Save Timer

</button>

<div
class="timerStatus"
id="timerStatus">

Timer Disabled

</div>

</div>

</div>


<script>

// =================================================
// Update Live Clock
// =================================================

function updateClock()
{

  var x =
    new XMLHttpRequest();

  x.open(
    "GET",
    "/time",
    true
  );

  x.onload =
    function()
    {

      if (x.status == 200)
      {

        document.getElementById(
          "clock"
        ).innerHTML = x.responseText;

      }

    };

  x.send();

}


// =================================================
// Manual ON/OFF
// =================================================

function manualToggle(state)
{

  var x =
    new XMLHttpRequest();

  x.open(
    "GET",
    "/toggle?state=" +
    (state ? 1 : 0),
    true
  );

  x.send();

  updateStatus(state);

}


// =================================================
// Update Status
// =================================================

function updateStatus(state)
{

  if (state)
  {

    document.getElementById(
      "status"
    ).innerHTML = "ON";

  }
  else
  {

    document.getElementById(
      "status"
    ).innerHTML = "OFF";

  }

}


// =================================================
// Save Timer
// =================================================

function saveTimer()
{

  var on =
    document.getElementById(
      "onTime"
    ).value;

  var off =
    document.getElementById(
      "offTime"
    ).value;

  var enable =
    document.getElementById(
      "timerEnable"
    ).checked;

  if (on == "" || off == "")
  {

    alert(
      "Please select ON and OFF time"
    );

    return;

  }


  var url =
    "/settimer?on=" +
    encodeURIComponent(on) +
    "&off=" +
    encodeURIComponent(off) +
    "&enable=" +
    (enable ? 1 : 0);


  var x =
    new XMLHttpRequest();

  x.open(
    "GET",
    url,
    true
  );

  x.onload =
    function()
    {

      if (x.status == 200)
      {

        document.getElementById(
          "timerStatus"
        ).innerHTML =
          x.responseText;

      }

    };

  x.send();

}


// =================================================
// Update Timer Status
// =================================================

function loadTimer()
{

  var x =
    new XMLHttpRequest();

  x.open(
    "GET",
    "/timerstatus",
    true
  );

  x.onload =
    function()
    {

      if (x.status == 200)
      {

        var data =
          JSON.parse(
            x.responseText
          );


        document.getElementById(
          "onTime"
        ).value =
          data.on;


        document.getElementById(
          "offTime"
        ).value =
          data.off;


        document.getElementById(
          "timerEnable"
        ).checked =
          data.enabled;


        document.getElementById(
          "timerStatus"
        ).innerHTML =
          data.enabled
          ? "Timer Enabled"
          : "Timer Disabled";

      }

    };

  x.send();

}


// =================================================
// Clock Refresh
// =================================================

setInterval(
  updateClock,
  1000
);


// =================================================
// Start
// =================================================

updateClock();

loadTimer();

</script>

</body>

</html>

)rawliteral";

  return page;
}


// =====================================================
// Main Webpage
// =====================================================
void handleRoot()
{

  server.send(
    200,
    "text/html",
    webpage()
  );

}


// =====================================================
// Manual Toggle
// =====================================================
void handleToggle()
{

  int state =
    server.arg("state").toInt();

  setOutput(state);

  Serial.print(
    "Manual Switch: "
  );

  Serial.println(
    state ? "ON" : "OFF"
  );

  server.send(
    200,
    "text/plain",
    "OK"
  );

}


// =====================================================
// Live Time
// =====================================================
void handleTime()
{

  server.send(
    200,
    "text/plain",
    getTimeString()
  );

}


// =====================================================
// Set Timer
// =====================================================
void handleSetTimer()
{

  String on =
    server.arg("on");

  String off =
    server.arg("off");

  int enable =
    server.arg("enable").toInt();


  // ON time

  onHour =
    on.substring(
      0,
      2
    ).toInt();

  onMinute =
    on.substring(
      3,
      5
    ).toInt();


  // OFF time

  offHour =
    off.substring(
      0,
      2
    ).toInt();

  offMinute =
    off.substring(
      3,
      5
    ).toInt();


  timerEnabled =
    enable;


  // Allow timer to trigger immediately
  lastTimerMinute = -1;


  Serial.println();
  Serial.println(
    "========== TIMER SET =========="
  );

  Serial.printf(
    "ON  : %02d:%02d\n",
    onHour,
    onMinute
  );

  Serial.printf(
    "OFF : %02d:%02d\n",
    offHour,
    offMinute
  );

  Serial.print(
    "Timer: "
  );

  Serial.println(
    timerEnabled
      ? "ENABLED"
      : "DISABLED"
  );


  String response;

  if (timerEnabled)
  {

    response =
      "Timer Enabled | ON " +
      on +
      " | OFF " +
      off;

  }
  else
  {

    response =
      "Timer Disabled";

  }


  server.send(
    200,
    "text/plain",
    response
  );

}


// =====================================================
// Timer Status
// =====================================================
void handleTimerStatus()
{

  char onBuffer[6];

  char offBuffer[6];


  sprintf(
    onBuffer,
    "%02d:%02d",
    onHour,
    onMinute
  );


  sprintf(
    offBuffer,
    "%02d:%02d",
    offHour,
    offMinute
  );


  String json = "{";

  json +=
    "\"on\":\"" +
    String(onBuffer) +
    "\",";


  json +=
    "\"off\":\"" +
    String(offBuffer) +
    "\",";


  json +=
    "\"enabled\":" +
    String(
      timerEnabled
      ? "true"
      : "false"
    );


  json += "}";


  server.send(
    200,
    "application/json",
    json
  );

}


// =====================================================
// Setup
// =====================================================
void setup()
{

  Serial.begin(115200);


  // GPIO 23

  pinMode(
    LED_PIN,
    OUTPUT
  );


  // Initial OFF

  setOutput(false);


  Serial.println();

  Serial.println(
    "=============================="
  );

  Serial.println(
    "ESP32 LED / Relay Controller"
  );

  Serial.println(
    "=============================="
  );


  // =================================================
  // WiFi
  // =================================================

  WiFi.begin(
    ssid,
    password
  );


  Serial.print(
    "Connecting to WiFi"
  );


  while (
    WiFi.status() !=
    WL_CONNECTED
  )
  {

    delay(500);

    Serial.print(".");

  }


  Serial.println();

  Serial.println(
    "WiFi Connected!"
  );


  Serial.print(
    "IP Address: "
  );

  Serial.println(
    WiFi.localIP()
  );


  // =================================================
  // NTP Time
  // =================================================

  configTime(
    gmtOffset_sec,
    daylightOffset_sec,
    ntpServer
  );


  Serial.println(
    "Synchronizing time..."
  );


  struct tm timeinfo;


  if (
    getLocalTime(
      &timeinfo
    )
  )
  {

    Serial.println(
      "Time synchronized!"
    );

    Serial.println(
      getTimeString()
    );

  }
  else
  {

    Serial.println(
      "Time synchronization failed"
    );

  }


  // =================================================
  // Web Routes
  // =================================================

  server.on(
    "/",
    handleRoot
  );


  server.on(
    "/toggle",
    handleToggle
  );


  server.on(
    "/time",
    handleTime
  );


  server.on(
    "/settimer",
    handleSetTimer
  );


  server.on(
    "/timerstatus",
    handleTimerStatus
  );


  // =================================================
  // Start Server
  // =================================================

  server.begin();


  Serial.println(
    "Web Server Started"
  );

  Serial.println(
    "=============================="
  );

}


// =====================================================
// Loop
// =====================================================
void loop()
{

  server.handleClient();

  checkTimer();

  delay(10);

}
