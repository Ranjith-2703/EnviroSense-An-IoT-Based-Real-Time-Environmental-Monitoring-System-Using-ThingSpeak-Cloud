# EnviroSense: An IoT-Based Real-Time Environmental Monitoring System Using ThingSpeak Cloud

An embedded IoT project developed using the LPC21xx ARM7 microcontroller. The system monitors temperature, humidity, air quality and analog voltage. Sensor readings are displayed on a 16×2 LCD and uploaded to the ThingSpeak cloud using an ESP8266 ESP-01 Wi-Fi module.

## Table of Contents

- [Overview](#overview)
- [Objectives](#objectives)
- [Hardware Components](#hardware-components)
- [Software and Tools](#software-and-tools)
- [System Block Diagram](#system-block-diagram)
- [Software Architecture](#software-architecture)
- [Working Principle](#working-principle)
- [Peripheral Interfacing](#peripheral-interfacing)
- [ThingSpeak Cloud Configuration](#thingspeak-cloud-configuration)
- [Learning Outcomes](#learning-outcomes)
- [Applications](#applications)
- [Advantages](#advantages)
- [Limitations](#limitations)
- [Future Enhancements](#future-enhancements)
- [Important Implementation Notes](#important-implementation-notes)

## Overview

EnviroSense is an IoT-based environmental monitoring system that collects environmental parameters and uploads them to the ThingSpeak cloud platform for remote monitoring.

The LPC21xx ARM7 microcontroller acts as the central controller. It receives temperature and humidity readings from the DHT11 sensor, monitors air quality using the MQ135 gas sensor, and measures an additional analog voltage through its built-in ADC.

The collected data is displayed locally on a 16×2 LCD. An ESP-01 Wi-Fi module communicates with the microcontroller through UART0 and uploads the readings to ThingSpeak using HTTP GET requests.

ThingSpeak stores the readings in separate channel fields and displays them as live graphs that can be accessed through a web browser or mobile device.

## Objectives

- Measure temperature and humidity using the DHT11 sensor.
- Monitor air quality using the MQ135 gas sensor.
- Measure analog voltage using the LPC21xx built-in ADC.
- Display sensor readings on a 16×2 LCD.
- Establish UART communication between LPC21xx and ESP-01.
- Connect the system to a Wi-Fi network.
- Upload sensor readings to the ThingSpeak cloud.
- Validate DHT11 sensor data using checksum verification.
- Enable remote monitoring of environmental parameters.

## Hardware Components

| Component | Function |
|---|---|
| LPC21xx ARM7 Microcontroller | Main controller for sensor reading and data processing |
| DHT11 Sensor | Measures temperature and relative humidity |
| MQ135 Gas Sensor | Monitors changes in air quality |
| ESP8266 ESP-01 | Provides Wi-Fi connectivity |
| 16×2 LCD | Displays sensor readings locally |
| Analog Voltage Input | Measures an additional analog voltage |
| Voltage Regulator | Provides regulated power supply |
| Connecting Wires | Hardware interfacing |

## Software and Tools

- Embedded C programming language
- Keil µVision IDE
- LPC21xx microcontroller device support
- Flash Magic or a compatible programming tool
- UART serial communication
- ADC programming
- ESP8266 AT command firmware
- ThingSpeak IoT cloud platform

## System Block Diagram

<img width="522" height="271" alt="Screenshot 2026-12-01 163528" src="https://github.com/user-attachments/assets/3104b2ca-8ab4-4a0d-829f-00c936ddee07" />

## Software Architecture

### 1. Main Application

Responsible for:
- Initializing the microcontroller peripherals.
- Initializing ADC, UART0 and LCD.
- Reading sensor data.
- Processing analog voltage readings.
- Validating DHT11 data.
- Calculating the air-quality status.
- Displaying readings on the LCD.
- Sending readings to ThingSpeak through ESP-01.

### 2. ADC Module

Responsible for reading analog signals from the LPC21xx ADC channels.

Functions:
- `ADC_init()` – Initializes the ADC peripheral.
- `ADC_read(channel)` – Reads the selected ADC channel and converts the result into voltage.

ADC channels used:
- AD0.1 – MQ135 analog output.
- AD0.2 – Analog voltage input.

### 3. DHT11 Sensor Module

Responsible for:
- Sending a start signal to the DHT11.
- Receiving the 40-bit sensor frame.
- Extracting humidity and temperature values.
- Validating the checksum.
- Rejecting invalid sensor data.

### 4. UART0 Driver

Responsible for serial communication between the LPC21xx and ESP-01.

Functions:
- `uart_init()` – Initializes UART0.
- `uart_tx()` – Transmits a character.
- `uart_string()` – Transmits a string.

Configuration:
- Baud rate: 9600
- Data bits: 8
- Parity: None
- Stop bits: 1

### 5. LCD Driver

Responsible for displaying:
- Analog voltage.
- Air-quality level.
- Humidity.
- Temperature.

The 16×2 LCD operates in 4-bit mode using the project's LCD driver library.

### 6. ESP-01 Wi-Fi Module

Responsible for:
- Initializing the ESP-01 module.
- Connecting to the configured Wi-Fi network.
- Establishing a TCP connection with ThingSpeak.
- Sending HTTP GET requests.
- Uploading sensor readings to the cloud.

AT commands are used to control the ESP-01.

### 7. Air Quality Processing Module

The MQ135 analog voltage is processed by the microcontroller.

The firmware compares the voltage against configured thresholds and classifies the air-quality level as:

- GOOD
- MOD
- POOR

These categories are software-defined indicators and are not standardized AQI measurements.

## Working Principle

1. The LPC21xx microcontroller initializes GPIO, ADC, UART0 and LCD peripherals.
2. The ESP-01 is initialized and connected to the configured Wi-Fi network.
3. The analog voltage input is read using ADC channel AD0.2.
4. The ADC value is converted into voltage and displayed on the LCD.
5. The voltage reading is uploaded to ThingSpeak Field 1.
6. The microcontroller requests temperature and humidity data from DHT11.
7. The DHT11 transmits five bytes of data.
8. The microcontroller validates the received data using checksum verification.
9. If the checksum is valid, humidity and temperature are displayed and uploaded to ThingSpeak Fields 2 and 3.
10. If the checksum is invalid, the reading is rejected and an error or no-data message is displayed.
11. The MQ135 sensor output is read through ADC channel AD0.1.
12. The microcontroller converts the MQ135 reading into voltage and determines the air-quality level.
13. The air-quality level is displayed on the LCD and the MQ135 voltage is uploaded to ThingSpeak Field 4.
14. The monitoring cycle repeats continuously.

## Peripheral Interfacing

### 1. DHT11 Interfacing

- DHT11 DATA pin: P0.4
- Communication: Single-wire digital protocol
- Measures temperature and humidity.
- Data frame: 40 bits.
- Checksum validation is performed before accepting the readings.

### 2. ADC Interfacing

The LPC21xx contains a 10-bit ADC.

ADC output range: 0–1023.

**Analog voltage input:**

- Microcontroller pin: P0.29
- ADC channel: AD0.2

**MQ135 sensor:**

- Analog output: AO
- Microcontroller pin: P0.28
- ADC channel: AD0.1

The MQ135 analog output is connected through a voltage divider to protect the microcontroller ADC input.

### 3. UART0 Communication

UART0 is used for communication between the LPC21xx and ESP-01.

| LPC21xx Pin | ESP-01 Pin |
|---|---|
| P0.0 / TXD0 | RX |
| P0.1 / RXD0 | TX |
| GND | GND |

UART configuration: 9600 baud, 8-N-1.

### 4. LCD Interfacing

- Display: 16×2 character LCD.
- Communication: 4-bit parallel mode.
- Driver: `4_bit.h` library.
- Displays analog voltage, air-quality level, humidity and temperature.

The LCD GPIO mapping is defined in the project LCD driver.

### 5. MQ135 Interfacing

The MQ135 sensor is used for air-quality monitoring.

- Sensor output: Analog output (AO).
- ADC channel: AD0.1.
- Microcontroller pin: P0.28.
- The output voltage is processed to determine the air-quality level.

### 6. ESP-01 Interfacing

- Module: ESP8266 ESP-01.
- Communication: UART0.
- Supply voltage: Regulated 3.3 V.
- Communication speed: 9600 baud.
- Network: 2.4 GHz Wi-Fi.
- Cloud communication: HTTP GET requests.

## ThingSpeak Cloud Configuration

ThingSpeak is an IoT cloud platform used to store, visualize and monitor sensor data.

Create a ThingSpeak channel with the following four fields:

| Field | Parameter |
|---|---|
| Field 1 | Analog Voltage |
| Field 2 | Humidity |
| Field 3 | Temperature |
| Field 4 | MQ135 Voltage |

### Configuration Steps

1. Create an account on ThingSpeak.
2. Create a new channel.
3. Enable four channel fields.
4. Enter the field names.
5. Save the channel.
6. Open the API Keys section.
7. Copy the Write API Key.
8. Configure the Wi-Fi SSID, password and API key in the firmware.
9. Connect the ESP-01 to the Wi-Fi network.
10. Monitor the sensor readings through the ThingSpeak dashboard.

## Learning Outcomes

- LPC21xx ARM7 microcontroller programming.
- Embedded C programming using Keil µVision.
- DHT11 sensor interfacing.
- MQ135 gas sensor interfacing.
- ADC configuration and analog voltage measurement.
- UART0 serial communication.
- ESP8266 Wi-Fi module interfacing.
- LCD interfacing in 4-bit mode.
- Sensor data validation using checksum.
- HTTP-based cloud communication.
- ThingSpeak IoT platform integration.
- Real-time environmental monitoring.

## Applications

- Smart home environmental monitoring.
- Indoor air-quality observation.
- Greenhouses and agriculture.
- Laboratories and research facilities.
- Server rooms and data centres.
- Warehouses and storage facilities.
- Educational IoT projects.

## Advantages

- Low-cost environmental monitoring system.
- Real-time sensor data collection.
- Local monitoring using an LCD.
- Remote monitoring through ThingSpeak.
- Cloud-based data storage and visualization.
- Checksum verification for DHT11 data.
- Modular design that supports future expansion.

## Limitations

- DHT11 has limited measurement range and accuracy.
- MQ135 is sensitive to multiple gases and requires calibration for concentration measurement.
- Wi-Fi connectivity is required for cloud updates.
- ESP-01 requires a stable 3.3 V supply.
- HTTP communication does not provide the same transport security as HTTPS.
- Sensor readings can be affected by environmental conditions and power-supply variations.

## Future Enhancements

- Replace DHT11 with DHT22 or SHT31 for improved accuracy.
- Add a particulate matter sensor such as PM2.5.
- Add alert notifications when configured thresholds are exceeded.
- Implement MQTT or HTTPS communication.
- Add local data storage during internet failures.
- Develop a dedicated mobile application.
- Add battery or solar power support.
- Improve air-quality measurement through sensor calibration.

## Important Implementation Notes

- The LPC21xx ADC is a 3.3 V-class input; never exceed its permitted input voltage.
- Use a voltage divider for the MQ135 analog output when necessary.
- The MQ135 heater requires a suitable 5 V supply.
- ESP-01 requires a stable regulated 3.3 V supply capable of handling Wi-Fi current peaks.
- Connect the grounds of the microcontroller, sensor circuits and ESP-01 together.
- Allow the MQ135 to warm up before relying on its readings.
- Validate the DHT11 checksum before displaying or uploading data.
- Keep Wi-Fi credentials and the ThingSpeak Write API Key private.

## Conclusion

EnviroSense demonstrates an IoT-based environmental monitoring system using the LPC21xx ARM7 microcontroller, DHT11 temperature and humidity sensor, MQ135 air-quality sensor and ESP8266 ESP-01 Wi-Fi module.

The system collects environmental readings, displays them locally and uploads them to ThingSpeak for remote monitoring and analysis.

The project provides practical experience in embedded C programming, sensor interfacing, ADC, UART communication, Wi-Fi connectivity and cloud-based IoT applications.

## References

1. LPC21xx ARM7 Microcontroller Datasheet and User Manual.
2. DHT11 Temperature and Humidity Sensor Datasheet.
3. MQ135 Gas Sensor Datasheet.
4. ESP8266 AT Command Documentation – Espressif Systems.
5. ThingSpeak Documentation – https://www.mathworks.com/help/thingspeak/
6. ThingSpeak REST API – https://www.mathworks.com/help/thingspeak/rest-api.html
7. HD44780-Compatible 16×2 LCD Datasheet.
