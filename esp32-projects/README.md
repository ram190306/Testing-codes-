# ESP32 Projects

Arduino IDE sketches for ESP32: GPIO, Wi-Fi, web server and relay timer.

| Folder | What it does |
|---|---|
| 01_led_blink | Built-in LED blink (GPIO2) |
| 02_wifi_connect | Connect ESP32 to Wi-Fi and print IP |
| 03_wifi_hotspot | ESP32 as Wi-Fi hotspot (AP mode) |
| 04_web_led_switch | Web page ON/OFF switch for GPIO2 LED |
| 05_web_led_control_v2 | Another version of GPIO2 web LED control |
| 06_web_button_counter | Web button press counter |
| 07_web_3_relay_control | 3 outputs (GPIO 23, 22, 21) from a web page |
| 08_web_led_toggle_gpio23 | Web toggle for LED on GPIO23 |
| 09_web_relay_switch | LED / active-LOW relay control on GPIO23 |
| 10_web_relay_timer | Relay control with timer and time sync |
| 11_web_light_timer | Light controller: set time, auto timer, manual |

## Run
1. Arduino IDE with the ESP32 board package.
2. Replace the Wi-Fi name and password placeholders.
3. Select your board and port, upload, open Serial Monitor at the baud rate in `Serial.begin`.
