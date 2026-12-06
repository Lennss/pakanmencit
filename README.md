# Pakan Mencit Otomatis (Auger Feeder, ESP8266)

## Wiring

| Komponen            | ESP8266 (NodeMCU)                         |
|---------------------|-------------------------------------------|
| Servo 360 sinyal    | D5 (GPIO14)                               |
| Servo VCC           | 5V catu daya eksternal (>= 1 A untuk MG996R) |
| Servo GND           | GND catu daya **dan** GND ESP8266 (disatukan) |
| Tombol FLASH (bawaan) | 1 porsi / stop darurat                  |
| LED bawaan (GPIO2)  | Menyala saat auger berputar               |

Tambahkan kapasitor 470–1000 µF di jalur 5V servo agar ESP tidak reset saat servo menyentak.

## Akses dashboard

1. Sambung ke WiFi `Pakan-Mencit-XXXX`, sandi `pakan1234`.
2. Buka `http://192.168.4.1` (di HP biasanya muncul otomatis seperti halaman login WiFi).
3. Di Pengaturan > WiFi, isi WiFi lab supaya jam tersinkron dari internet. Setelah itu dashboard juga bisa dibuka di `http://pakan.local` atau IP yang tampil di Serial Monitor (115200).

## Fitur

- Pakan manual dengan jumlah porsi, tombol Hentikan, dan tombol FLASH fisik.
- Sampai 8 jadwal, masing-masing dengan jam, porsi, dan hari; bisa dijeda sekaligus.
- Kalibrasi gram per porsi (jalankan 5 porsi lalu timbang hasilnya).
- Anti-macet: auger memutar balik sebentar secara berkala.
- Perkiraan stok hopper dan peringatan bila hampir habis.
- Batas porsi per kali dan per hari untuk mencegah pakan berlebih.
- Riwayat 40 pemberian terakhir (tersimpan di flash), bisa diunduh sebagai CSV.
- Jam dari NTP, atau disamakan otomatis dari browser bila tanpa internet.
- Pengaturan disimpan di LittleFS, jadi tetap ada setelah listrik padam.

## Dashboard

Dashboard dibagi 4 halaman:

- **Beranda**: model 3D alat, kartu kandang (pakan berikutnya, porsi hari ini, stok), pakan manual, dan isi ulang hopper.
- **Jadwal**: garis waktu 24 jam dan daftar jadwal.
- **Riwayat**: dikelompokkan per hari, bisa diunduh sebagai CSV.
- **Pengaturan**: kalibrasi, batas, waktu, WiFi, dan perangkat.

Model 3D mengikuti bentuk alat: hopper kuning, tutup hitam, kotak elektronik dengan USB-C, servo vertikal, tabung auger, dan blok keluaran depan. Gambar bisa digeser untuk diputar dan diklik dua kali untuk kembali ke sudut awal. Saat pakan keluar, horn servo berputar, butiran jatuh dari lubang depan, dan bagian dalam (ulir dan isi hopper) otomatis terlihat tembus pandang. Tombol "Lihat bagian dalam" menampilkannya kapan saja.

Semua dibuat tanpa library atau font eksternal, jadi tetap jalan lewat hotspot tanpa internet.

## Catatan

- Tanpa internet dan tanpa modul RTC, jam hilang saat listrik padam dan baru kembali setelah dashboard dibuka (otomatis disamakan dari browser). Untuk lab tanpa internet, sebaiknya tambahkan DS3231.
- Setelah mengubah `index.html`, jalankan `python gen_html.py` sebelum compile.

## Compile & upload

```
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 --upload -p COM8 .
```
