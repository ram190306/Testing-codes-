#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

WebServer server(80);

int buttonCount = 0;

String webpage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>ESP32 Button Counter</title>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body{
font-family:Arial;
text-align:center;
margin-top:60px;
}
button{
font-size:30px;
padding:20px 40px;
}
#count{
font-size:40px;
color:blue;
margin:20px;
}
</style>
</head>
<body>

<h2>ESP32 Button Counter</h2>

<div id="count">0</div>

<button onclick="pressButton()">TOUCH BUTTON</button>

<script>
function pressButton(){
fetch('/press')
.then(response=>response.text())
.then(data=>{
document.getElementById('count').innerHTML=data;
});
}
</script>

</body>
</html>
)rawliteral";

  return html;
}

void handleRoot() {
  server.send(200, "text/html", webpage());
}

void handlePress() {
  buttonCount++;

  Serial.print("Button Press Count : ");
  Serial.println(buttonCount);

  server.send(200, "text/plain", String(buttonCount));
}

void setup() {

  Serial.begin(115200);

  WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
  Serial.print("ESP32 IP Address : ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/press", handlePress);

  server.begin();

  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}
