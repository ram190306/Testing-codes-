#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

WebServer server(80);

#define OUTPUT1 23
#define OUTPUT2 22
#define OUTPUT3 21

bool state1 = LOW;
bool state2 = LOW;
bool state3 = LOW;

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
.switch input{display:none;}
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

<h2>ESP32 3 Relay Control</h2>

<p>GPIO23</p>
<label class="switch">
<input type="checkbox" onchange="toggle(1,this.checked)" )rawliteral";

  page += state1 ? "checked" : "";

  page += R"rawliteral(>
<span class="slider round"></span>
</label>

<p>GPIO22</p>
<label class="switch">
<input type="checkbox" onchange="toggle(2,this.checked)" )rawliteral";

  page += state2 ? "checked" : "";

  page += R"rawliteral(>
<span class="slider round"></span>
</label>

<p>GPIO21</p>
<label class="switch">
<input type="checkbox" onchange="toggle(3,this.checked)" )rawliteral";

  page += state3 ? "checked" : "";

  page += R"rawliteral(>
<span class="slider round"></span>
</label>

<script>
function toggle(pin,state){
var x=new XMLHttpRequest();
x.open("GET","/toggle?pin="+pin+"&state="+(state?1:0),true);
x.send();
}
</script>

</body>
</html>
)rawliteral";

  return page;
}

void handleRoot() {
  server.send(200, "text/html", webpage());
}

void handleToggle() {
  int pin = server.arg("pin").toInt();
  int state = server.arg("state").toInt();

  if(pin==1){
    state1=state;
    digitalWrite(OUTPUT1,state1);
  }
  if(pin==2){
    state2=state;
    digitalWrite(OUTPUT2,state2);
  }
  if(pin==3){
    state3=state;
    digitalWrite(OUTPUT3,state3);
  }

  server.send(200,"text/plain","OK");
}

void setup() {
  Serial.begin(115200);

  pinMode(OUTPUT1,OUTPUT);
  pinMode(OUTPUT2,OUTPUT);
  pinMode(OUTPUT3,OUTPUT);

  digitalWrite(OUTPUT1,LOW);
  digitalWrite(OUTPUT2,LOW);
  digitalWrite(OUTPUT3,LOW);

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
