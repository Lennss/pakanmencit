<div align="center">

# 🐭 Automatic Mouse Feeder

### Pemberi Pakan Mencit Otomatis

An ESP8266-based automatic feeder for lab mice, with scheduled feeding and a built-in web dashboard — no app or internet required.

![Platform](https://img.shields.io/badge/Platform-ESP8266-blue)
![Framework](https://img.shields.io/badge/Framework-Arduino-00979D)
![Interface](https://img.shields.io/badge/Interface-Web%20Dashboard-F1CC3F)
![Offline](https://img.shields.io/badge/Works-Offline-2B6B47)

<img src="docs/dashboard.png" alt="Web dashboard" width="820">

</div>

## Overview

The feeder uses a 360° servo to drive an auger that dispenses food in fixed portions. A NodeMCU (ESP8266) runs a web server, so the whole device is controlled from a phone or laptop browser over its own WiFi hotspot — no app to install and no internet needed. Settings and feeding history are stored on the device, so they survive a power cut.

## Features

| | |
|---|---|
| 🍽️ **Feeding** | Manual portions, physical FLASH button, and up to 8 time-based schedules. |
| ⚖️ **Calibration** | Measure grams per portion for accurate dosing. |
| 📦 **Stock tracking** | Estimates remaining hopper stock and warns when low. |
| 🛡️ **Safety limits** | Caps portions per feed and per day to prevent overfeeding. |
| 🗒️ **History** | Keeps the last 40 feedings; export as CSV. |
| 🕒 **Clock** | Syncs from NTP, or from the browser when offline. |
| 💾 **Persistent** | Settings and history saved to flash (LittleFS). |

## Hardware

| Component    | Connection                        |
|--------------|-----------------------------------|
| Servo signal | D5 (GPIO14)                       |
| Servo VCC    | External 5V power supply           |
| Servo GND    | Power supply GND **and** ESP8266 GND |

> A 360° continuous-rotation servo (e.g. MG996R) drives the auger. Share the ground between the servo's power supply and the ESP8266.

## Getting started

1. Flash the firmware (see below).
2. On your phone, connect to the WiFi network **`Pakan-Mencit-XXXX`** (password `pakan1234`).
3. Open **`http://192.168.4.1`** in a browser.
4. Set the schedule and portions from the dashboard.

Optionally, enter your WiFi in **Settings → WiFi** so the clock syncs from the internet; the dashboard is then also reachable at `http://pakan.local`.

## Dashboard

The interface has four pages, and runs entirely offline (no external fonts or libraries):

- **Beranda (Home)** — live 3D model of the device, next feeding, today's portions, stock, and manual feed.
- **Jadwal (Schedule)** — 24-hour timeline and schedule list.
- **Riwayat (History)** — feedings grouped by day, downloadable as CSV.
- **Pengaturan (Settings)** — calibration, limits, time, WiFi, and device.

## Flashing

The only external library required is **ArduinoJson**; the rest ship with the ESP8266 board package.

```bash
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 --upload -p COM8 .
```

> If you edit `index.html`, run `python gen_html.py` to regenerate `index_html.h` before flashing.

## Project structure

```
pakanmencit.ino   Firmware (WiFi, web server, servo, scheduling, storage)
index.html        Web dashboard (HTML/CSS/JS, single file)
index_html.h      Dashboard embedded for the firmware (auto-generated)
gen_html.py       Regenerates index_html.h from index.html
```

---

<div align="center">
Dibuat oleh <strong>Electrical Workshop</strong>
</div>
