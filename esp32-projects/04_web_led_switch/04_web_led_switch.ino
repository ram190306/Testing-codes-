#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "YOUR_HOTSPOT_NAME";
const char* password = "YOUR_HOTSPOT_PASSWORD";

WebServer server(80);

bool ledState = false;

const int LED = 2;

void handleRoot() {

  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 LED Control</title>

<style>
body{
font-family:Arial;
background:#202124;
color:white;
text-align:center;
margin-top:60px;
}

.switch{
position:relative;
display:inline-block;
width:80px;
height:40px;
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
background:#888;
border-radius:40px;
transition:.4s;
}

.slider:before{
position:absolute;
content:"";
height:30px;
width:30px;
left:5px;
bottom:5px;
background:white;
border-radius:50%;
transition:.4s;
}

input:checked + .slider{
background:#00cc44;
}

input:checked + .slider:before{
transform:translateX(40px);
}
</style>

</head>

<body>

<h1>ESP32 GPIO2 LED</h1>

<label class="switch">
<input type="checkbox" id="sw" %CHECKED% onchange="toggleLED(this.checked)">
<span class="slider"></span>
</label>

<h2 id="state">%STATE%</h2>

<script>

function toggleLED(v){

fetch(v?"/on":"/off")
.then(()=>{

document.getElementById("state").innerHTML=v?"ON":"OFF";

});

}

</script>

</body>
</html>
)rawliteral";

  html.replace("%STATE%", ledState ? "ON" : "OFF");
  html.replace("%CHECKED%", ledState ? "checked" : "");

  server.send(200, "text/html", html);
}

void handleON() {
  ledState = true;
  digitalWrite(LED, HIGH);
  server.send(200, "text/plain", "ON");
}

void handleOFF() {
  ledState = false;
  digitalWrite(LED, LOW);
  server.send(200, "text/plain", "OFF");
}

void setup() {

  Serial.begin(115200);

  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);

  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleON);
  server.on("/off", handleOFF);

  server.begin();

  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}
