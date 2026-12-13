
# Solar Energy Monitoring System
## Firmware Installation, Hardware Setup and Operating Guide

**Developer:** Joel Jose

**Project:** Solar-Powered Energy Monitoring and Management System

**Platform:** ESP32 | Arduino IDE | Embedded C/C++ | Altium Designer

---

## 1. Introduction

This document provides instructions for configuring, assembling, programming, operating and troubleshooting the Solar Energy Monitoring and Management System.

The system integrates embedded electronics, sensor acquisition, electrical energy monitoring, intelligent fault detection, local display, Wi-Fi communication and external automation.

The functional demonstration was developed using a breadboard prototype. The custom PCB and solar charging architecture require further hardware validation.

## 2. Repository Files

| File | Description |
|---|---|
| README.md | Complete project overview |
| SETUP_GUIDE.md | Installation and operating instructions |
| SolarMonitor_Final_15Pages_Plus.ino | Complete ESP32 firmware |
| index.html | Interactive web monitoring dashboard |
| Solar_Block_Diagram.png | System architecture |
| Solar_Power_Tree.png | Power distribution architecture |
| ESP32_Solar_Energy_Monitor_BOM.xlsx | Bill of materials |
| Power Supply and Protection.SchDoc | Altium schematic document |
| 3D_Box_Print_Files_Only.zip | Mechanical enclosure print files |

## 3. Hardware Requirements

- ESP32 development board
- INA219 voltage and current sensor
- DS18B20 digital temperature sensor
- SSD1306 128 x 64 I2C OLED display
- Light-dependent resistor (LDR)
- 10 kΩ resistors
- 4.7 kΩ OneWire pull-up resistor
- LED current-limiting resistors
- Green, yellow and red LEDs
- Buzzer
- 2N3904 NPN transistor
- Suitable transistor base resistor
- Two push buttons
- Single-cell 3.7 V lithium-ion battery
- Suitable battery protection and charging circuit
- Breadboard and jumper wires
- USB programming cable
- Computer with Arduino IDE

Refer to the BOM for additional design-stage components.

## 4. Software Requirements

- Arduino IDE
- ESP32 Arduino board support package
- USB serial driver appropriate to the ESP32 board
- Modern web browser
- Altium Designer for opening schematic files
- Optional n8n automation environment

## 5. Arduino IDE Installation

Download Arduino IDE:

https://www.arduino.cc/en/software

Install the application and connect the ESP32 development board using a USB data cable.

Ensure the operating system detects the USB serial interface.

## 6. ESP32 Board Installation

Open Arduino IDE.

Navigate to:

File > Preferences

Add the ESP32 board manager URL:

https://espressif.github.io/arduino-esp32/package_esp32_index.json

Open:

Tools > Board > Boards Manager

Search for:

esp32 by Espressif Systems

Install the board support package.

Select the appropriate ESP32 development board under Tools > Board.

The original implementation uses a classic ESP32 with GPIO34 and GPIO35 analogue inputs. Other ESP32 variants may require pin and sleep configuration changes.

## 7. Required Arduino Libraries

Open:

Sketch > Include Library > Manage Libraries

Install the following libraries:

| Library | Purpose |
|---|---|
| Adafruit GFX Library | OLED graphical functions |
| Adafruit SSD1306 | OLED communication |
| Adafruit INA219 | Solar voltage and current sensor |
| OneWire | DS18B20 communication |
| DallasTemperature | Temperature acquisition |
| Adafruit BusIO | Adafruit library dependency |

The following are supplied by the ESP32 Arduino environment:

- Arduino.h
- Wire.h
- WiFi.h
- WebServer.h
- HTTPClient.h
- Preferences.h
- esp_sleep.h
- driver/rtc_io.h
- FreeRTOS libraries
- math.h

Install any additional dependencies requested by Arduino IDE.

## 8. ESP32 GPIO Configuration

| Component | Signal | ESP32 GPIO |
|---|---|---|
| OLED and INA219 | SDA | GPIO21 |
| OLED and INA219 | SCL | GPIO22 |
| DS18B20 | Temperature data | GPIO4 |
| LDR | Analogue light measurement | GPIO34 |
| Battery divider | Analogue voltage measurement | GPIO35 |
| Green LED | Normal indication | GPIO18 |
| Yellow LED | Warning indication | GPIO19 |
| Red LED | Danger indication | GPIO23 |
| Buzzer driver | Alarm output | GPIO17 |
| SW1 | Sleep request | GPIO5 |
| SW2 | Wake, silence and navigation | GPIO15 |

GPIO34 and GPIO35 are input-only pins on the original ESP32.

GPIO5 and GPIO15 are also boot-strapping pins. Ensure the external button circuits do not interfere with normal boot operation.

## 9. OLED Display Connection

| OLED Pin | ESP32 Connection |
|---|---|
| VCC | 3.3 V |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

The firmware supports OLED I2C addresses:

- 0x3C
- 0x3D

The firmware automatically checks both addresses.

## 10. INA219 Connection

| INA219 Pin | Connection |
|---|---|
| VCC | 3.3 V |
| GND | Common GND |
| SDA | GPIO21 |
| SCL | GPIO22 |
| VIN+ | Positive input from monitored source |
| VIN- | Positive output towards monitored load |

The INA219 measures current through an inline shunt resistor.

The firmware assumes a 0.1 Ω shunt resistance.

Default I2C address:

0x40

Verify the actual module shunt resistance and operating limits.

Do not connect a high-voltage solar array directly to the INA219.

## 11. DS18B20 Temperature Sensor

| Sensor Pin | Connection |
|---|---|
| VDD | 3.3 V |
| GND | GND |
| DATA | GPIO4 |

Connect a 4.7 kΩ pull-up resistor between DATA and 3.3 V.

The firmware uses 12-bit temperature resolution and non-blocking temperature acquisition.

Sensor wiring and cable colours should be verified against the actual component documentation.

## 12. LDR Light Sensor

The LDR is connected using a voltage divider.

```text
3.3 V
  |
10 kΩ fixed resistor
  |
  +---- GPIO34
  |
 LDR
  |
 GND
```

The firmware calculates the approximate LDR resistance and estimates relative light intensity.

Estimated lux and solar irradiance values require calibration against suitable reference instruments.

## 13. Battery Voltage Monitoring

The battery monitoring circuit uses two 10 kΩ resistors.

```text
Battery positive
      |
     10 kΩ
      |
      +---- GPIO35
      |
     10 kΩ
      |
Battery negative / GND
```

Voltage divider equation:

Vout = Vin × R2 / (R1 + R2)

With equal resistors:

Vout = Vin / 2

For a 4.2 V battery:

ADC input = 2.1 V

The firmware reconstructs the battery voltage using the voltage divider ratio.

Only the intended single-cell battery configuration should be used without redesigning the measurement circuit.

The battery percentage is a voltage-based estimate, not a precision state-of-charge measurement.

## 14. LED Connections

| LED | GPIO | Function |
|---|---|---|
| Green | GPIO18 | Normal operation |
| Yellow | GPIO19 | Warning |
| Red | GPIO23 | Critical fault |

Connect each LED through a suitable current-limiting resistor.

Do not connect LEDs directly to GPIO outputs without current limiting.

## 15. Buzzer Connection

The buzzer is controlled through a transistor switching circuit.

GPIO17 controls the transistor base through a suitable resistor.

The transistor allows the ESP32 to control the buzzer without supplying its full operating current directly from a GPIO pin.

Use a suitable suppression diode if required by the buzzer's inductive construction.

Check the transistor pinout and buzzer supply rating before connecting.

## 16. Push Button Connections

| Button | GPIO | Connection |
|---|---|---|
| SW1 | GPIO5 | Switch to GND |
| SW2 | GPIO15 | Switch to GND |

The firmware uses internal pull-up resistors and software debounce.

Buttons are active LOW.

## 17. Wi-Fi Configuration

Open:

SolarMonitor_Final_15Pages_Plus.ino

Locate Section 1:

WIFI AND N8N CONFIGURATION

Configure the network credentials in a private local copy.

```cpp
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
```

The network must be compatible with the original ESP32's 2.4 GHz Wi-Fi interface.

Never upload actual passwords to the public repository.

## 18. Optional n8n Configuration

Configure the webhook URL in your local firmware:

```cpp
const char* N8N_URL =
  "http://YOUR_N8N_HOST:5678/webhook/solar-alert";
```

The firmware supports the following notification configuration:

```cpp
const bool N8N_ENABLED = true;
const bool ENABLE_EMAIL = true;
const bool ENABLE_SMS = true;
const bool ENABLE_VOICE_CALL = true;
const bool ENABLE_HEARTBEAT = true;
```

For initial testing without an n8n server, set:

```cpp
const bool N8N_ENABLED = false;
```

The firmware also supports automatic hotspot gateway addressing.

When using a fixed webhook address rather than the hotspot gateway, configure:

```cpp
const bool USE_HOTSPOT_GATEWAY = false;
```

The notification worker uses HTTP requests.

Do not expose unprotected webhooks or the ESP32 HTTP server directly to the public internet.

## 19. Uploading the Firmware

1. Open the Arduino firmware.
2. Verify that all required libraries are installed.
3. Select the appropriate ESP32 board.
4. Select the detected serial port.
5. Configure Wi-Fi locally.
6. Disable n8n initially if no workflow is available.
7. Click Verify to compile.
8. Click Upload.
9. Follow the board-specific bootloader procedure if required.
10. Open Serial Monitor.

Set the Serial Monitor baud rate to:

115200

## 20. Initial System Startup

The firmware performs the following functions during startup:

- ESP32 initialisation
- GPIO configuration
- Serial communication initialisation
- I2C communication setup
- Sensor detection
- OLED initialisation
- Temperature sensor setup
- Wi-Fi connection
- Notification worker configuration
- Historical energy data recovery
- System monitoring

Check the Serial Monitor for sensor status and error messages.

The firmware uses a 100 kHz I2C clock.

Typical expected I2C devices:

- OLED: 0x3C or 0x3D
- INA219: 0x40

## 21. OLED Display Operation

The firmware contains 15 display pages covering:

- Live measurements
- Battery condition
- Solar electrical input
- Temperature statistics
- Light monitoring
- Electrical energy
- Battery trend analysis
- Solar performance
- Sensor health
- Active warnings
- Alarm operation
- Power-saving status
- Network information
- Additional system diagnostics

The automatic screen rotation interval is four seconds.

The display refresh interval is 300 milliseconds.

## 22. Button Operation

### SW1 - Sleep Request

- Press to request deep sleep.
- Press again to cancel an active sleep request.

### SW2 - Multi-function Button

- Single short press: next OLED page.
- Double press: previous OLED page.
- Three or more presses: return to the first page.
- Hold for approximately 1.2 seconds: toggle automatic screen rotation.
- Press during an audible alarm: temporarily silence the buzzer.
- Press during sleep countdown: cancel the sleep request.
- Press during deep sleep: request wake-up.

Alarm and sleep-related actions receive priority over normal display navigation.

## 23. Sensor Sampling and Processing

| Function | Firmware Timing |
|---|---|
| Electrical and analogue measurements | 2 seconds |
| OLED page rotation | 4 seconds |
| Display refresh | 300 milliseconds |
| Historical data recording | 5 seconds |
| Sensor recovery checks | 5 seconds |
| Intelligent trend analysis | 30 seconds |
| Persistent storage interval | 5 minutes |
| Wi-Fi retry | 15 seconds |
| Notification retry | 30 seconds |
| Heartbeat | 10 minutes |

The analogue voltage measurement function averages 32 readings to reduce measurement noise.

## 24. Energy Calculations

Electrical power:

P = V × I

The firmware calculates solar power in milliwatts and converts it into watts for display.

Energy is estimated using numerical integration of measured power over time.

The firmware uses trapezoidal integration:

Energy (Wh) =
[(Previous Power + Current Power) / 2] × Time (hours)

Only valid awake measurements contribute to the energy calculation.

The firmware does not independently measure energy generated during deep sleep.

## 25. Battery Monitoring Thresholds

| Condition | Threshold |
|---|---|
| Low battery | Below 3.30 V |
| Critical battery | Below 3.00 V |
| Overvoltage | Above 4.20 V |

Hysteresis is implemented to reduce repeated fault switching near threshold values.

These are firmware monitoring thresholds for the intended single-cell lithium-ion battery configuration.

Independent battery protection remains mandatory.

## 26. Temperature Monitoring Thresholds

| Condition | Threshold |
|---|---|
| Temperature warning | 40°C or above |
| Temperature danger | 50°C or above |
| Warning recovery | Below 38°C |
| Danger recovery | Below 48°C |

The firmware also monitors rapid temperature changes.

These thresholds are prototype settings and must be evaluated for the intended battery and application.

## 27. Intelligent Fault Detection

The firmware defines 19 fault categories, including:

- Battery overvoltage
- Battery undervoltage
- Critical battery condition
- Temperature warning
- Critical temperature
- Temperature sensor failure
- INA219 measurement failure
- Light sensor failure
- Battery sensor failure
- Reverse current
- Solar overvoltage
- Solar overcurrent
- INA219 range error
- Wi-Fi failure
- n8n communication failure
- OLED failure
- Rapid heating
- Rapid battery voltage drop
- Solar maintenance advisory

Faults are classified into warning and critical conditions.

Network communication failures remain visible but are excluded from continuous physical buzzer activation.

Optional panel-specific current and voltage limits must be configured appropriately for the actual hardware.

## 28. Buzzer Alarm Operation

The audible warning system implements:

30 seconds ON

60 seconds OFF

If an audible fault remains active, the alarm cycle repeats.

Pressing SW2 temporarily acknowledges and silences the alarm.

A new audible fault may restart the alarm.

When all audible faults clear, the buzzer stops.

```mermaid
flowchart TD
    A[Monitor Sensors] --> B{Audible Fault Active?}
    B -- No --> C[Stop Buzzer]
    C --> A
    B -- Yes --> D[Buzzer ON]
    D --> E[30 Second Alarm]
    E --> F[Buzzer OFF]
    F --> G[60 Second Silence]
    G --> B
```

## 29. Deep Sleep and Wake-up

The firmware implements an automatic sleep request after 60 seconds of eligible inactivity.

The sleep countdown is three seconds.

Deep sleep is subject to firmware interlocks, including fault and activity conditions.

The system can wake through:

- A 30-second timer
- SW2 connected to GPIO15

The firmware attempts to disable the OLED, LEDs, buzzer and Wi-Fi before entering deep sleep.

```mermaid
flowchart TD
    A[Active Monitoring] --> B{Sleep Eligible?}
    B -- No --> A
    B -- Yes --> C[Idle Timer]
    C --> D[Sleep Request]
    D --> E{Interlocks Clear?}
    E -- No --> A
    E -- Yes --> F[3 Second Countdown]
    F --> G[Deep Sleep]
    G --> H[Timer or SW2 Wake-up]
    H --> I[System Initialisation]
    I --> A
```

Deep-sleep operation and actual energy savings require additional hardware verification.

## 30. Wi-Fi Dashboard Setup

Connect the ESP32 and computer to the same compatible network.

Open Serial Monitor and locate the assigned ESP32 IP address.

Enter the address into a browser:

http://ESP32_IP_ADDRESS/

The ESP32 firmware provides a local web dashboard.

The separate index.html file provides an extended browser-based monitoring interface.

The extended dashboard supports demonstration and live monitoring modes.

## 31. Dashboard Demonstration Mode

Open index.html using a compatible web browser or GitHub Pages.

Select Demo Mode.

Demo Mode uses simulated measurements to illustrate the monitoring interface.

Demonstration readings must not be interpreted as actual measured solar energy or hardware performance.

## 32. Dashboard Live Mode

1. Power on the ESP32.
2. Confirm Wi-Fi connection.
3. Obtain the ESP32 IP address.
4. Open the dashboard.
5. Locate the connection configuration.
6. Enter the live API address.

Example:

http://ESP32_IP_ADDRESS/api

7. Select Live Mode.
8. Confirm that valid measurements are received.

A public HTTPS dashboard may be prevented from accessing a local HTTP device because of browser mixed-content, private-network or cross-origin restrictions.

For troubleshooting, use the ESP32's built-in local dashboard or a compatible local hosting configuration.

## 33. ESP32 HTTP API Endpoints

| Endpoint | Purpose |
|---|---|
| / | Built-in monitoring dashboard |
| /api | Live JSON measurements |
| /api/data | Live JSON measurements |
| /api/diagnostics | Diagnostic JSON measurements |
| /api/faults | Active fault list |
| /history.csv | Historical sensor data |
| /fault-history.csv | Fault event history |
| /health | Device health endpoint |

Example live request:

http://ESP32_IP_ADDRESS/api

## 34. JSON Communication

The ESP32 exposes sensor data in JSON format.

Illustrative example:

```json
{
  "temperature_c": 25.0,
  "battery_voltage": 3.9,
  "battery_percentage": 75.0,
  "voltage_v": 5.0,
  "current_ma": 100.0,
  "power_w": 0.5,
  "light_lux": 1000,
  "status": "NORMAL"
}
```

These values are examples of the data format, not recorded prototype measurements.

JSON enables data exchange between the ESP32, web dashboard and external automation systems.

## 35. n8n Automation Setup

The firmware includes background notification processing using FreeRTOS tasks and notification queues.

A compatible n8n workflow must be configured separately.

Suggested workflow:

1. Create an HTTP webhook node.
2. Configure the solar-alert webhook path.
3. Accept JSON POST requests.
4. Inspect the event_type and level fields.
5. Check the requested notification channels.
6. Route email, SMS or voice-call notifications.
7. Configure the relevant service credentials privately.
8. Activate the workflow.
9. Test with a safe demonstration event.

```mermaid
flowchart LR
    A[ESP32 Sensors] --> B[Fault Detection]
    B --> C[Notification Queue]
    C --> D[HTTP JSON POST]
    D --> E[n8n Webhook]
    E --> F[Severity and Channel Check]
    F --> G[Email]
    F --> H[SMS]
    F --> I[Voice Call]
```

The external notification workflow is not included as a fully validated deployment in the current repository.

Automatic notification integration requires further testing.

## 36. Data Logging and Storage

The firmware includes:

- 180 historical measurement records
- 64 fault history records
- Minimum, maximum and average statistics
- Energy accumulation
- Peak power monitoring
- Fault occurrence counters
- Sensor recovery counters
- Network diagnostics
- RTC-retained data
- Preferences-based persistent storage

Historical measurements can be exported using the CSV endpoints.

The historical buffers have limited capacity and are not a replacement for permanent external data logging.

## 37. Mechanical Enclosure

The repository includes:

3D_Box_Print_Files_Only.zip

Extract the archive and inspect the available print models.

Before manufacturing the enclosure, verify:

- PCB dimensions
- Mounting hole positions
- USB opening
- LED positions
- Buzzer opening
- Cable access
- Battery compartment
- Internal electrical clearance
- Ventilation and heat management

The enclosure design must be checked against the final assembled hardware.

## 38. Altium Schematic

The repository includes:

Power Supply and Protection.SchDoc

Open the file in Altium Designer.

Review the power supply and protection circuit before hardware assembly.

The uploaded document represents a schematic sheet and may not include every sheet, library or PCB file required to reconstruct the entire Altium project.

The original PCB and power-management architecture require further validation.

## 39. Troubleshooting Guide

| Problem | Recommended Check |
|---|---|
| ESP32 not detected | USB cable, serial driver and COM port |
| Firmware compilation fails | Board selection and libraries |
| Upload fails | Serial port and bootloader procedure |
| OLED not detected | Supply, SDA, SCL and I2C address |
| INA219 not detected | Wiring, common ground and address 0x40 |
| DS18B20 not detected | GPIO4 wiring and 4.7 kΩ pull-up |
| Incorrect battery voltage | Divider values and ADC calibration |
| Incorrect light readings | LDR wiring and sensor calibration |
| Buzzer continuously repeating | Check active audible faults |
| Deep sleep not activating | Check faults, dashboard activity and sleep interlocks |
| Wi-Fi connection failure | Network credentials and 2.4 GHz compatibility |
| Dashboard not receiving data | ESP32 IP address and network access |
| n8n communication failure | Webhook URL, workflow activation and network reachability |

## 40. Recommended Verification Procedure

Perform testing in the following order:

1. Inspect wiring with power disconnected.
2. Verify supply voltage and common ground.
3. Connect ESP32 through USB.
4. Check OLED communication.
5. Verify DS18B20 readings.
6. Verify LDR response.
7. Compare battery voltage against a multimeter.
8. Verify INA219 measurements using a suitable low-voltage test circuit.
9. Check LED operation.
10. Check buzzer operation.
11. Verify Wi-Fi connection.
12. Test the JSON API.
13. Test the dashboard.
14. Verify warning and recovery logic using safe simulated conditions.
15. Test deep-sleep and wake-up behaviour.
16. Configure and test optional notifications.
17. Record measurement results and limitations.

Do not deliberately overcharge, overheat or short-circuit a battery to test alarm thresholds.

## 41. Safety Considerations

This project is an educational electronics engineering prototype.

The software does not replace independent electrical protection hardware.

- Use a suitable protected battery and charger.
- Verify all power supply voltages.
- Do not exceed GPIO voltage limits.
- Use appropriate current-limiting resistors.
- Disconnect power before modifying wiring.
- Verify sensor voltage and current ratings.
- Avoid battery short circuits.
- Do not connect directly to AC mains.
- Do not expose unauthenticated device endpoints publicly.
- Keep passwords and service credentials private.

## 42. Known Limitations

- Full PCB operation requires further validation.
- Solar charging performance requires further verification.
- Deep-sleep energy savings have not been fully validated.
- LDR-based lux and irradiance values are approximate.
- Battery percentage is estimated from voltage.
- Automatic external notifications require additional integration.
- The public dashboard includes simulated measurements.
- Network access depends on local configuration.
- Historical storage capacity is limited.

## 43. Future Development

- Complete PCB validation
- Improved power management
- Battery state-of-charge calibration
- Coulomb counting
- Solar charging optimisation
- Automatic solar panel cleaning
- Secure remote monitoring
- Permanent data logging
- Predictive maintenance
- Advanced hardware protection
- Complete n8n integration
- Mobile monitoring application

## 44. Author

Joel Jose

Electronics Engineering Graduate

New Zealand Diploma in Engineering
(Electronics Engineering), Level 6

### Professional Links

- GitHub: https://github.com/joeljose9400-png
- LinkedIn: https://www.linkedin.com/in/joel-jose-engineering/
- Portfolio: https://joeljose9400-png.github.io/joeljose-portfolio/

---

Designed and developed by Joel Jose.

Electronics Engineering | Embedded Systems | PCB Design |
IoT | Renewable Energy Monitoring | Hardware Development
