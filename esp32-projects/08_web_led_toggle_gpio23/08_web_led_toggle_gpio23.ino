#include <WiFi.h>
#include <WebServer.h>

const char* ssid = " your hotspot name";
const char* password = "password";

WebServer server(80);

// LED Pin
#define LED_PIN 23

bool ledState = LOW;

String webpage() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body{
  font-family:Arial;
  text-align:center;
  background:#f2f2f2;
}
.switch{
  position:relative;
  display:inline-block;
  width:60px;
  height:34px;
}
.switch input{
  display:none;
}
.slider{
  position:absolute;
  cursor:pointer;
  top:0;
  left:0;
  right:0;
  bottom:0;
  background:#ccc;
  transition:.4s;
}
.slider:before{
  position:absolute;
  content:"";
  height:26px;
  width:26px;
  left:4px;
  bottom:4px;
  background:white;
  transition:.4s;
}
input:checked + .slider{
  background:#4CAF50;
}
input:checked + .slider:before{
  transform:translateX(26px);
}
.slider.round{
  border-radius:34px;
}
.slider.round:before{
  border-radius:50%;
}
</style>
</head>
<body>

<h2>ESP32 LED Control</h2>

<p>LED (GPIO23)</p>

<label class="switch">
<input type="checkbox" onchange="toggle(this.checked)"
)rawliteral";

  page += ledState ? "checked" : "";

  page += R"rawliteral(>
<span class="slider round"></span>
</label>

<script>
function toggle(state){
  var x = new XMLHttpRequest();
  x.open("GET","/toggle?state="+(state?1:0),true);
  x.send();
}
</script>

</body>
</html>
)rawliteral";

  return page;
}

void handleRoot() {
  server.send(200,"text/html",webpage());
}

void handleToggle() {

  int state = server.arg("state").toInt();

  ledState = state;

  digitalWrite(LED_PIN, ledState);

  server.send(200,"text/plain","OK");
}

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.begin(ssid,password);

  Serial.print("Connecting");

  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/",handleRoot);
  server.on("/toggle",handleToggle);

  server.begin();
}

void loop() {
  server.handleClient();
}
