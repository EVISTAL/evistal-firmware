# EVISTAL Firmware

ESP32 tabanlı akıllı difüzör cihazı için firmware.

## Özellikler

- **BLE (Bluetooth Low Energy)** ile kablosuz kontrol
- **RGB LED kontrol** - Off/Cycle/8Colors/White modları
- **Difüzör kontrol** - Off/Continuous/Interval modları
- **Fiziksel buton** ile kontrol (kısa/uzun/factory reset basma)
- **NVS** ile kalıcı ayar saklama
- **FreeRTOS** task tabanlı çoklu görev yönetimi

## Donanım Gereksinimleri

- **MCU:** ESP32
- **RGB LED:** Pin 32 (Red), Pin 33 (Green), Pin 27 (Blue)
- **Buton:** Pin 26
- **Difüzör:** Pin 18

## Versiyon

v0.1.0

