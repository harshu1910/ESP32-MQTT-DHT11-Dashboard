# ESP32 IoT Temperature and Humidity Monitor (Adafruit IO)

This project implements a real-time IoT monitoring system using an ESP32 and a DHT11 sensor. Temperature and humidity data are collected by the ESP32 and published via MQTT to Adafruit IO, where they are visualized on a dashboard.

## Features
- Real-time temperature and humidity monitoring
- MQTT-based data transmission
- Cloud visualization using Adafruit IO
- Simple and low-cost hardware setup

## Hardware
- ESP32 development board
- DHT11 temperature and humidity sensor
- Jumper wires

## Wiring
- DHT11 VCC → ESP32 3.3V  
- DHT11 GND → ESP32 GND  
- DHT11 DATA → ESP32 GPIO 4  

## Software and Tools
- Arduino IDE
- Adafruit MQTT Library
- DHT Sensor Library
- Adafruit IO (cloud dashboard)

## Project Structure
