# Smart Energy Meter

DIY smart energy meter built on an STM32F401 that measures mains voltage and load current, calculates power, and uploads data to ThingSpeak via an ESP8266.

## Hardware
- STM32F401 microcontroller
- ZMPT101B voltage sensor
- SCT-013 current clamp
- ESP8266 Wi-Fi module

## Status
- Voltage, current and power measurement working
- Cloud logging to ThingSpeak working
- Planned: SD card module for local logging
