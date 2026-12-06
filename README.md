# Automatic Mouse Feeder

An automatic mouse feeder built on the ESP8266 (NodeMCU) and a 360° servo, controlled from a web dashboard.

## Wiring

| Component      | Connection                          |
|----------------|-------------------------------------|
| Servo signal   | D5 (GPIO14)                         |
| Servo VCC      | External 5V power supply            |
| Servo GND      | Power supply GND and ESP8266 GND    |

## Usage

1. Connect your phone to the `Pakan-Mencit-XXXX` WiFi network with the password `pakan1234`.
2. Open `http://192.168.4.1` in a browser.
3. Set the feeding schedule and portions from the dashboard.

## Features

- Manual or scheduled feeding (up to 8 schedules).
- Grams-per-portion calibration.
- Remaining food estimate.
- Feeding history, downloadable as CSV.

## Uploading to the ESP8266

Required library: **ArduinoJson**. The other libraries come with the ESP8266 board package.

```
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 --upload -p COM8 .
```

If you edit `index.html`, run `python gen_html.py` before uploading.
