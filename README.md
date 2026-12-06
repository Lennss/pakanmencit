# Pakan Mencit Otomatis

Alat pemberi pakan mencit otomatis berbasis ESP8266 (NodeMCU) dan servo 360°, dikendalikan lewat dashboard web.

## Rangkaian

| Komponen       | Sambungan                         |
|----------------|-----------------------------------|
| Sinyal servo   | D5 (GPIO14)                       |
| VCC servo      | 5V catu daya eksternal            |
| GND servo      | GND catu daya dan GND ESP8266     |

## Cara pakai

1. Sambungkan HP ke WiFi `Pakan-Mencit-XXXX` dengan sandi `pakan1234`.
2. Buka `http://192.168.4.1` di browser.
3. Atur jadwal dan porsi pakan dari dashboard.

## Fitur

- Beri pakan manual atau terjadwal (hingga 8 jadwal).
- Kalibrasi gram per porsi.
- Perkiraan sisa stok pakan.
- Riwayat pemberian pakan, bisa diunduh sebagai CSV.

## Upload ke ESP8266

Library yang dibutuhkan: **ArduinoJson**. Library lainnya sudah termasuk di paket board ESP8266.

```
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 --upload -p COM8 .
```

Jika `index.html` diubah, jalankan `python gen_html.py` sebelum upload.
