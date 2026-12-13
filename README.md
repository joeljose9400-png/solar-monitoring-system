
# Solar-Powered Energy Monitoring and Management System

### Intelligent Embedded Electronics and Renewable Energy Monitoring

**Designed and Developed by Joel Jose**

Electronics Engineering Graduate  
New Zealand Diploma in Engineering (Electronics Engineering), Level 6

---

![ESP32](https://img.shields.io/badge/Microcontroller-ESP32-blue)
![Arduino](https://img.shields.io/badge/Firmware-Arduino_C%2B%2B-00979D)
![Altium](https://img.shields.io/badge/PCB_Design-Altium_Designer-orange)
![IoT](https://img.shields.io/badge/Connectivity-IoT-green)
![n8n](https://img.shields.io/badge/Automation-n8n-EA4B71)
![Status](https://img.shields.io/badge/Status-Engineering_Prototype-blue)

---

## Quick Access

| Resource | Link |
|---|---|
| Interactive Dashboard | [Launch Dashboard](https://joeljose9400-png.github.io/solar-monitoring-system/) |
| Installation and Operating Guide | [Setup Guide](SETUP_GUIDE.md) |
| Embedded Firmware | [Arduino Source Code](SolarMonitor_Final_15Pages_Plus.ino) |
| Original Project Architecture | [Full Project Block Diagram](Solar_Block_Diagram%20Full%20project.png) |
| Updated System Architecture | [System Block Diagram](Solar_Block_Diagram.png) |
| Power Distribution | [Power Tree](Solar_Power_Tree.png) |
| Component Selection | [Bill of Materials](ESP32_Solar_Energy_Monitor_BOM.xlsx) |
| Electronic Circuit Design | [Altium Schematic](Power%20Supply%20and%20Protection.SchDoc) |
| Mechanical Design | [3D Enclosure Print Files](3D_Box_Print_Files_Only.zip) |
| Professional Portfolio | [Engineering Portfolio](https://joeljose9400-png.github.io/joeljose-portfolio/) |

---

## Table of Contents

- [Project Overview](#1-project-overview)
- [Engineering Objectives](#2-engineering-objectives)
- [System Architecture](#3-system-architecture)
- [Hardware Components](#4-hardware-components)
- [Technical Specifications](#5-technical-specifications)
- [System Features](#6-system-features)
- [Firmware Architecture](#7-firmware-architecture)
- [Interactive Dashboard](#8-interactive-dashboard)
- [Communication and Automation](#9-communication-and-automation)
- [Electronic Circuit and PCB Design](#10-electronic-circuit-and-pcb-design)
- [Power Distribution](#11-power-distribution)
- [Mechanical Enclosure](#12-mechanical-enclosure)
- [Engineering Calculations](#13-engineering-calculations)
- [GPIO Configuration](#14-gpio-configuration)
- [Firmware Installation](#15-firmware-installation)
- [Testing and Validation](#16-testing-and-validation)
- [Repository Structure](#17-repository-structure)
- [Engineering Limitations](#18-engineering-limitations)
- [Future Development](#19-future-development)
- [Engineering Skills](#20-engineering-skills)
- [Safety and Security](#21-safety-and-security)
- [Conclusion](#22-conclusion)
- [Author](#23-author)

---

## 1. Project Overview

The Solar-Powered Energy Monitoring and Management System is an ESP32-based embedded electronics engineering project designed to monitor solar electrical generation, battery conditions, environmental parameters and system operating status.

The project integrates electronic circuit design, embedded firmware, sensor technology, power management, intelligent fault detection, wireless communication and browser-based visualisation into a modular engineering prototype.

The system was developed to investigate how low-cost embedded electronics can support renewable energy monitoring, battery condition assessment, fault identification and intelligent system management.

### Project Deliverables

- Electronic schematic design.
- Custom two-layer PCB design.
- ESP32 embedded firmware.
- Functional breadboard prototype.
- Interactive web monitoring dashboard.
- Intelligent warning and alarm system.
- Power management and deep-sleep logic.
- Sensor diagnostics and automatic recovery logic.
- External notification architecture.
- Mechanical enclosure design.
- Component selection and Bill of Materials.
- Technical installation and operating documentation.

The original PCB and solar power architecture were developed using Altium Designer.

The functional demonstration was completed using a breadboard-based implementation, allowing the embedded firmware, sensor integration and monitoring functions to be evaluated independently of complete PCB validation.

---

## 2. Engineering Objectives

The main engineering objectives were to:

- Monitor solar voltage, current and electrical power.
- Estimate electrical energy generation.
- Monitor battery voltage and estimated charge condition.
- Measure environmental temperature.
- Estimate relative light intensity.
- Provide real-time local system monitoring.
- Identify abnormal operating conditions.
- Generate visual and audible warnings.
- Implement intelligent power-saving functionality.
- Support wireless data communication.
- Develop an interactive monitoring dashboard.
- Investigate external automation and remote notifications.
- Develop electronic schematics and PCB designs.
- Design a suitable mechanical enclosure.
- Evaluate system performance and engineering limitations.

---

## 3. System Architecture

### 3.1 Original Full Project Architecture

![Full Project Block Diagram](Solar_Block_Diagram%20Full%20project.png)

*Figure 1: Original full engineering project architecture.*

The original design incorporates solar energy generation, battery charging, voltage regulation, embedded processing, environmental monitoring, local display, warning indicators and wireless communication.

The ESP32 acts as the central processing and communication unit.

### 3.2 Updated System Architecture

![Updated System Block Diagram](Solar_Block_Diagram.png)

*Figure 2: Updated system implementation architecture.*

The updated architecture documents the ESP32-based monitoring implementation and the changes introduced during prototype development.

### 3.3 Input Subsystems

- INA219 voltage and current measurements.
- Battery voltage measurement.
- DS18B20 temperature measurement.
- LDR light intensity measurement.
- User-operated control buttons.

### 3.4 Processing Subsystems

- ESP32 microcontroller.
- Analogue-to-digital conversion.
- I2C communication.
- OneWire communication.
- Sensor data acquisition.
- Digital signal averaging.
- Electrical energy calculations.
- Threshold-based fault detection.
- Intelligent trend analysis.
- Power management.
- Communication management.

### 3.5 Output Subsystems

- SSD1306 OLED display.
- Green status LED.
- Yellow warning LED.
- Red danger LED.
- Audible buzzer.
- Local HTTP web server.
- Interactive web dashboard.
- JSON data communication.
- Optional external n8n notifications.

### 3.6 Original Design and Final Implementation

| Original Engineering Design | Final Prototype Implementation |
|---|---|
| VEML7700 light sensor | LDR-based light measurement |
| Digital I2C light sensing | Analogue ADC light sensing |
| Solar and battery power architecture | USB-powered final demonstration |
| Custom PCB implementation | Functional breadboard prototype |
| Reset and wake controls | Sleep and multifunction wake controls |
| External notification architecture | Partial n8n integration |
| Proposed low-power operation | Deep-sleep firmware requiring further validation |

Both engineering diagrams are retained to document the original design and the subsequent prototype development.

The original architecture should not be interpreted as a fully validated final wiring diagram.

---

## 4. Hardware Components

| Component | Engineering Function |
|---|---|
| ESP32 | Embedded processing and wireless communication |
| INA219 | Voltage, current and power monitoring |
| DS18B20 | Digital temperature measurement |
| VEML7700 | Light sensor included in original design |
| LDR | Relative light monitoring in final prototype |
| SSD1306 OLED | Local system monitoring |
| Solar Panel | Renewable energy source |
| Lithium-ion Battery | Energy storage |
| Voltage Divider | Battery voltage measurement |
| MPPT Charging Module | Proposed solar charging architecture |
| Voltage Regulator | Power supply regulation |
| Green LED | Normal operation indication |
| Yellow LED | Warning indication |
| Red LED | Critical fault indication |
| Buzzer | Audible fault warning |
| 2N3904 Transistor | Buzzer switching circuit |
| Push Buttons | Sleep, wake and display navigation |
| Resistors and Capacitors | Circuit support and signal conditioning |
| 3D Printable Enclosure | Mechanical integration |

### Bill of Materials

The complete component selection document is available below:

[Download Engineering Bill of Materials](ESP32_Solar_Energy_Monitor_BOM.xlsx)

Components listed in the original design may differ from those used in the final breadboard implementation.

---

## 5. Technical Specifications

| Parameter | Specification |
|---|---|
| Microcontroller | ESP32 |
| Programming Language | Embedded C/C++ |
| Development Environment | Arduino IDE |
| PCB Design Software | Altium Designer |
| Logic Voltage | 3.3 V |
| Display | SSD1306 OLED |
| Display Resolution | 128 x 64 pixels |
| Display Pages | 15 |
| Display Interface | I2C |
| Temperature Interface | OneWire |
| Analogue Inputs | ESP32 ADC |
| Wireless Connectivity | 2.4 GHz Wi-Fi |
| Communication Protocol | HTTP |
| Data Exchange Format | JSON |
| Dashboard Development | HTML, CSS and JavaScript |
| Automation Platform | n8n |
| PCB Architecture | Two-layer custom PCB |
| Mechanical Design | 3D printable enclosure |
| Serial Baud Rate | 115200 |
| I2C Clock | 100 kHz |
| Historical Measurement Records | 180 |
| Fault History Records | 64 |
| Defined Fault Categories | 19 |
| Buzzer Activation | 30 seconds |
| Buzzer Silent Period | 60 seconds |
| Automatic Sleep Eligibility Timer | 60 seconds |
| Timer Wake-up | 30 seconds |

---

## 6. System Features

### 6.1 Electrical Energy Monitoring

- Solar voltage measurement.
- Solar current measurement.
- Electrical power calculation.
- Electrical energy generation estimation.
- Battery voltage monitoring.
- Estimated battery state of charge.
- Peak power monitoring.
- Minimum, maximum and average measurements.
- Historical measurement storage.
- Estimated daily energy generation.

### 6.2 Environmental Monitoring

- Digital temperature measurement.
- Relative light intensity estimation.
- Day and night detection.
- Rapid temperature increase detection.
- Environmental condition monitoring.
- Sensor communication fault detection.

### 6.3 OLED Display System

The firmware provides a 15-page OLED display interface for:

- Live electrical measurements.
- Battery condition.
- Solar input measurements.
- Temperature monitoring.
- Light monitoring.
- Energy monitoring.
- Battery trend analysis.
- Solar performance.
- Sensor health.
- Active warnings.
- Alarm operation.
- Power-saving information.
- Network information.
- Additional system diagnostics.

The display supports automatic rotation and manual page navigation using the multifunction control button.

### 6.4 Intelligent Warning System

| Operating Condition | Indicator | Function |
|---|---|---|
| Normal | Green LED | Parameters within configured operating limits |
| Warning | Yellow LED | Abnormal operating condition |
| Danger | Red LED | Critical condition requiring attention |

The firmware evaluates monitored parameters against configured thresholds and uses hysteresis to reduce repeated switching near threshold boundaries.

### 6.5 Audible Alarm System

The audible warning system uses a non-blocking alarm cycle:

- Buzzer ON for 30 seconds.
- Buzzer OFF for 60 seconds.
- Monitoring continues during both periods.
- The alarm repeats while an audible fault remains active.
- The user can temporarily acknowledge the alarm.
- New audible faults may restart the alarm.
- The buzzer stops when all audible faults clear.

Network communication faults remain visible but are excluded from continuous physical buzzer activation.

### 6.6 Fault Detection

The firmware defines 19 fault categories.

| Fault Category |
|---|
| Battery overvoltage |
| Low battery voltage |
| Critical battery voltage |
| Temperature warning |
| Critical temperature |
| Temperature sensor failure |
| INA219 measurement failure |
| Battery sensor failure |
| LDR sensor failure |
| Reverse current |
| Solar overvoltage |
| Solar overcurrent |
| INA219 range error |
| OLED communication failure |
| Wi-Fi communication failure |
| n8n communication failure |
| Rapid temperature increase |
| Rapid battery voltage decrease |
| Solar maintenance advisory |

### 6.7 Battery Monitoring Thresholds

| Condition | Configured Threshold |
|---|---|
| Low Battery | Below 3.30 V |
| Critical Battery | Below 3.00 V |
| Battery Overvoltage | Above 4.20 V |

These thresholds are configured for the intended single-cell lithium-ion battery architecture.

Independent battery protection is required.

### 6.8 Temperature Monitoring Thresholds

| Condition | Configured Threshold |
|---|---|
| Temperature Warning | 40°C or above |
| Temperature Danger | 50°C or above |
| Warning Recovery | Below 38°C |
| Danger Recovery | Below 48°C |

The firmware also includes rapid heating detection.

These settings require application-specific evaluation before practical deployment.

### 6.9 Intelligent Sensor Diagnostics

- Automatic sensor availability checking.
- I2C device detection.
- Invalid sensor reading detection.
- Sensor health estimation.
- Automatic recovery attempts.
- Fault occurrence counters.
- Fault recovery counters.
- Communication diagnostics.
- Hardware self-test functionality.

### 6.10 Intelligent Power Management

The firmware implements:

- Automatic sleep requests.
- Manual sleep requests.
- Timer-based wake-up.
- Button-based wake-up.
- Sleep countdown.
- Fault-based sleep interlocks.
- Dashboard activity monitoring.
- Sleep cancellation.
- RTC-retained operating information.
- Preferences-based persistent storage.

Relevant warning conditions receive priority over energy-saving operations.

Deep-sleep operation and actual energy savings require further hardware validation.

---

## 7. Firmware Architecture

The embedded firmware is written in C/C++ using Arduino IDE.

### 7.1 Firmware Functional Structure

The main software architecture includes:

- Hardware initialisation.
- Sensor acquisition.
- Analogue measurement averaging.
- Battery condition monitoring.
- Electrical power calculations.
- Energy accumulation.
- Temperature monitoring.
- Light intensity estimation.
- Fault classification.
- Alarm management.
- OLED display management.
- Button debounce and control.
- Historical data management.
- Persistent data storage.
- Wi-Fi connection management.
- HTTP web server.
- JSON communication.
- Background notification processing.
- FreeRTOS task management.
- Deep-sleep control.

### 7.2 Firmware State Diagram

```mermaid id="v760c2"
stateDiagram-v2
    [*] --> Initialisation
    Initialisation --> SensorChecking
    SensorChecking --> Monitoring
    Monitoring --> Normal
    Monitoring --> Warning
    Monitoring --> Danger
    Normal --> Monitoring
    Warning --> AlarmEvaluation
    Danger --> AlarmEvaluation
    AlarmEvaluation --> Monitoring
    Normal --> SleepRequest: Sleep eligible
    SleepRequest --> Monitoring: Fault or cancellation
    SleepRequest --> DeepSleep: Interlocks clear
    DeepSleep --> Initialisation: Timer or button wake
```

The state diagram represents the high-level operating behaviour of the firmware.

### 7.3 Firmware Timing

| Function | Timing |
|---|---|
| Electrical measurement | 2 seconds |
| OLED display refresh | 300 milliseconds |
| OLED page rotation | 4 seconds |
| Historical data recording | 5 seconds |
| Sensor recovery checks | 5 seconds |
| Intelligent trend analysis | 30 seconds |
| Persistent storage | 5 minutes |
| Wi-Fi retry | 15 seconds |
| Notification retry | 30 seconds |
| Heartbeat notification | 10 minutes |

The ADC voltage acquisition function averages 32 measurements to reduce measurement noise.

### 7.4 Firmware Source Code

[View Complete Arduino Firmware](SolarMonitor_Final_15Pages_Plus.ino)

---

## 8. Interactive Dashboard

### Launch Dashboard

[Open Solar Energy Monitoring Dashboard](https://joeljose9400-png.github.io/solar-monitoring-system/)

### Dashboard Technologies

- HTML
- CSS
- JavaScript
- HTTP communication
- JSON data processing
- Interactive data visualisation

### Dashboard Features

- Solar electrical monitoring.
- Battery condition monitoring.
- Temperature visualisation.
- Light intensity monitoring.
- Power and energy visualisation.
- Historical measurement trends.
- Sensor diagnostics.
- System warning indication.
- Demonstration mode.
- Live monitoring mode.
- Dark and light display modes.
- Remote notification configuration.

### Demonstration Mode

Demonstration mode uses simulated measurements to illustrate dashboard operation without requiring a physical ESP32 connection.

Simulated values must not be interpreted as actual measured prototype performance.

### Live Monitoring Mode

Live monitoring is intended to receive real-time sensor measurements from an accessible ESP32 through its HTTP API.

The ESP32 and monitoring computer must be configured on compatible networks.

Browser security restrictions may prevent a public HTTPS dashboard from accessing a local HTTP device.

The ESP32 also provides a built-in local dashboard.

### Dashboard Source Code

[View Interactive Dashboard Source](index.html)

GitHub Pages must be enabled for the public dashboard link to operate.

---

## 9. Communication and Automation

### 9.1 Wi-Fi Communication

The ESP32 implements Wi-Fi connectivity for local monitoring, system diagnostics and communication with external services.

The public firmware contains placeholder network configuration values.

Network credentials must be configured privately before programming the ESP32.

### 9.2 HTTP API

| Endpoint | Function |
|---|---|
| / | Built-in ESP32 dashboard |
| /api | Live JSON measurements |
| /api/data | Live sensor measurements |
| /api/diagnostics | Diagnostic information |
| /api/faults | Active fault list |
| /history.csv | Historical measurement export |
| /fault-history.csv | Fault history export |
| /health | Device health information |

### 9.3 JSON Data Communication

Illustrative JSON response:

```json id="kwkhax"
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

These values illustrate the communication format and are not recorded prototype measurements.

### 9.4 n8n Automation

The firmware includes provisions for external automation using n8n.

Potential notification channels include:

- Email notifications.
- SMS notifications.
- Mobile push notifications.
- Voice-call notifications.
- Critical fault alerts.
- Fault recovery notifications.
- Heartbeat notifications.

### 9.5 Notification Architecture

```mermaid id="46fc04"
flowchart LR
    A[ESP32 Measurements] --> B[Fault Detection]
    B --> C[Notification Queue]
    C --> D[Background FreeRTOS Worker]
    D --> E[HTTP JSON POST]
    E --> F[n8n Webhook]
    F --> G[Notification Processing]
    G --> H[Email]
    G --> I[SMS]
    G --> J[Voice Call]
    G --> K[Mobile Push]
```

The firmware contains notification queue management, background processing and retry logic.

Manual notification functionality was demonstrated during project development.

Complete automatic notification integration requires an independently configured external workflow and further validation.

---

## 10. Electronic Circuit and PCB Design

### 10.1 Electronic Schematic

The electronic design was developed using Altium Designer.

The engineering design incorporates:

- ESP32 microcontroller interfaces.
- Sensor communication circuits.
- Voltage regulation.
- Battery voltage measurement.
- Solar voltage and current sensing.
- LED indication circuits.
- Transistor-based buzzer switching.
- User control buttons.
- Power distribution.
- Proposed power supply protection.

### 10.2 Power Supply and Protection Schematic

[View Altium Power Supply and Protection Schematic](Power%20Supply%20and%20Protection.SchDoc)

Altium Designer is required to open the original schematic document.

The uploaded document represents the power supply and protection schematic sheet.

Additional original project files may be required to reconstruct the complete Altium design.

### 10.3 PCB Engineering

A custom two-layer PCB was developed during the project.

PCB engineering activities included:

- Schematic capture.
- Component footprint selection.
- Component placement.
- PCB routing.
- Power distribution.
- Ground distribution.
- Design rule checking.
- Three-dimensional PCB visualisation.
- Mechanical integration.
- Manufacturing preparation.

The functional system demonstration used a breadboard prototype.

Complete manufactured PCB operation requires further validation.

---

## 11. Power Distribution

### System Power Tree

![Solar Energy Monitoring Power Tree](Solar_Power_Tree.png)

*Figure 3: System power distribution and voltage regulation architecture.*

### Power Architecture

The engineering design incorporates:

- Solar energy input.
- Proposed MPPT charging stage.
- Rechargeable lithium-ion battery.
- Battery protection architecture.
- Voltage regulation.
- Microcontroller power distribution.
- Sensor power distribution.
- OLED display supply.
- Indicator and buzzer circuits.

The functional breadboard demonstration was powered using USB.

The proposed solar charging and battery-powered architecture requires further validation.

### Voltage Regulation Consideration

The LM2596 is a step-down voltage regulator.

A suitable boost or buck-boost regulator is required where a regulated 5 V output must be produced from a single-cell 3.7 V lithium-ion battery.

This represents an engineering improvement requiring appropriate hardware selection and validation.

---

## 12. Mechanical Enclosure

The project includes mechanical enclosure design files intended to support integration of the electronic hardware.

### Design Considerations

- PCB mounting.
- Component placement.
- Battery compartment.
- USB cable access.
- External cable routing.
- LED visibility.
- Buzzer opening.
- Mechanical protection.
- Assembly accessibility.
- Internal ventilation.
- Electrical clearance.

### 3D Print Files

[Download Mechanical Enclosure Design Files](3D_Box_Print_Files_Only.zip)

The enclosure dimensions and mounting positions must be verified against the final assembled hardware before manufacturing.

---

## 13. Engineering Calculations

### 13.1 Electrical Power

P = V × I

Where:

- P = Electrical power in watts.
- V = Voltage in volts.
- I = Current in amperes.

The firmware calculates electrical power using measured solar voltage and current.

### 13.2 Electrical Energy

E = P × t

Where:

- E = Electrical energy in watt-hours.
- P = Electrical power in watts.
- t = Time in hours.

The firmware estimates electrical energy using trapezoidal numerical integration:

E = [(Pprevious + Pcurrent) / 2] × Δt

Only valid awake measurements contribute to the calculation.

### 13.3 Battery Voltage Divider

Vout = Vin × R2 / (R1 + R2)

The intended battery monitoring circuit uses two 10 kΩ resistors.

For a 4.2 V battery:

Vout = 4.2 × 10000 / 20000

Vout = 2.1 V

The voltage divider reduces battery voltage to a suitable level for ESP32 analogue measurement.

### 13.4 INA219 Current Measurement

I = Vshunt / Rshunt

The firmware assumes a shunt resistance of 0.1 Ω.

The actual module shunt resistance and operating limits must be verified.

### 13.5 Battery State-of-Charge Estimation

SOC (%) = [(Vbattery - 3.0) / 1.2] × 100

The estimated percentage is constrained between 0% and 100%.

Voltage-based SOC estimation is approximate and is influenced by battery chemistry, temperature, loading and battery condition.

### 13.6 LDR Resistance Calculation

Rldr = Rfixed × Vout / (Vsupply - Vout)

The resistance estimate is used to calculate approximate light intensity.

Calibration against suitable reference instruments is required for quantitative lux or irradiance measurements.

---

## 14. GPIO Configuration

| Component | Signal | ESP32 GPIO |
|---|---|---|
| OLED and INA219 | I2C SDA | GPIO21 |
| OLED and INA219 | I2C SCL | GPIO22 |
| DS18B20 | OneWire Data | GPIO4 |
| LDR | Analogue Input | GPIO34 |
| Battery Divider | Analogue Input | GPIO35 |
| Green LED | Digital Output | GPIO18 |
| Yellow LED | Digital Output | GPIO19 |
| Red LED | Digital Output | GPIO23 |
| Buzzer | Digital Output | GPIO17 |
| SW1 | Sleep Request | GPIO5 |
| SW2 | Wake, Silence and Navigation | GPIO15 |

### I2C Addresses

| Device | Address |
|---|---|
| SSD1306 OLED | 0x3C or 0x3D |
| INA219 | 0x40 |

### Required Arduino Libraries

- Adafruit GFX Library
- Adafruit SSD1306
- Adafruit INA219
- Adafruit BusIO
- OneWire
- DallasTemperature

The firmware also uses ESP32 Wi-Fi, HTTP, Preferences, deep-sleep and FreeRTOS libraries.

---

## 15. Firmware Installation

### Complete Installation Guide

[Read the Complete Firmware, Hardware and Operating Guide](SETUP_GUIDE.md)

The setup guide contains detailed instructions covering:

- Arduino IDE installation.
- ESP32 board configuration.
- Required libraries.
- Hardware wiring.
- Sensor interfacing.
- Wi-Fi configuration.
- Firmware uploading.
- OLED operation.
- Push-button controls.
- Alarm operation.
- Deep-sleep configuration.
- Dashboard connection.
- HTTP API communication.
- n8n automation.
- Mechanical enclosure.
- Troubleshooting.
- Testing and safety.

### Quick Start

1. Install Arduino IDE.
2. Install the ESP32 board support package.
3. Install the required Arduino libraries.
4. Download the firmware.
5. Select the appropriate ESP32 board.
6. Configure Wi-Fi credentials privately.
7. Disable optional n8n integration if not configured.
8. Connect the hardware according to the setup guide.
9. Compile the firmware.
10. Upload the firmware to ESP32.
11. Open Serial Monitor at 115200 baud.
12. Verify sensor operation.
13. Obtain the assigned ESP32 IP address.
14. Open the local monitoring dashboard.
15. Verify the system operating conditions.

### Source Code

[Open ESP32 Firmware](SolarMonitor_Final_15Pages_Plus.ino)

---

## 16. Testing and Validation

### Prototype Development

The functional prototype was developed using a breadboard-based implementation.

Development activities included:

- Electronic component integration.
- Sensor interfacing.
- Embedded firmware programming.
- I2C communication troubleshooting.
- OneWire communication.
- Analogue voltage acquisition.
- OLED display testing.
- LED indicator testing.
- Buzzer operation.
- Wi-Fi connectivity.
- Dashboard development.
- Hardware fault identification.
- Firmware diagnostics.
- System integration.

### Project Validation Status

| Engineering Function | Status |
|---|---|
| ESP32 firmware | Implemented |
| OLED display | Demonstrated |
| Temperature monitoring | Demonstrated |
| Battery voltage monitoring | Demonstrated |
| Relative light monitoring | Implemented |
| INA219 monitoring | Implemented |
| LED warning indication | Demonstrated |
| Buzzer warning logic | Demonstrated |
| Wi-Fi connectivity | Demonstrated |
| Interactive dashboard | Developed |
| Dashboard simulation | Implemented |
| Fault detection | Implemented |
| Sensor recovery logic | Implemented |
| Historical data storage | Implemented |
| Energy estimation | Implemented |
| Manual external notification | Demonstrated |
| Automatic n8n notification integration | Requires further integration |
| Deep-sleep operation | Requires further validation |
| Custom PCB | Designed |
| Mechanical enclosure | Design files provided |
| Solar charging architecture | Requires further validation |

Firmware implementation does not necessarily indicate complete hardware validation.

---

## 17. Repository Structure

```text id="0jykhj"
solar-monitoring-system/
|
|-- README.md
|-- SETUP_GUIDE.md
|-- SolarMonitor_Final_15Pages_Plus.ino
|-- index.html
|
|-- Solar_Block_Diagram Full project.png
|-- Solar_Block_Diagram.png
|-- Solar_Power_Tree.png
|
|-- ESP32_Solar_Energy_Monitor_BOM.xlsx
|-- Power Supply and Protection.SchDoc
|
|-- 3D_Box_Print_Files_Only.zip
```

### Repository Documentation

| File | Description |
|---|---|
| README.md | Main engineering project documentation |
| SETUP_GUIDE.md | Complete installation and operating guide |
| SolarMonitor_Final_15Pages_Plus.ino | ESP32 embedded firmware |
| index.html | Interactive monitoring dashboard |
| Solar_Block_Diagram Full project.png | Original full project architecture |
| Solar_Block_Diagram.png | Updated system architecture |
| Solar_Power_Tree.png | Power distribution diagram |
| ESP32_Solar_Energy_Monitor_BOM.xlsx | Engineering Bill of Materials |
| Power Supply and Protection.SchDoc | Altium schematic document |
| 3D_Box_Print_Files_Only.zip | Mechanical enclosure print files |

---

## 18. Engineering Limitations

The project is an educational engineering prototype.

Identified limitations include:

- Complete manufactured PCB operation requires further validation.
- Solar charging performance requires independent verification.
- Battery state-of-charge estimation requires calibration.
- LDR-based lux and irradiance estimates are approximate.
- Automatic n8n notifications require further integration.
- Deep-sleep power consumption requires additional measurement.
- Historical data storage has limited capacity.
- Energy generation during deep sleep is not independently measured.
- Live dashboard access depends on network configuration.
- The mechanical enclosure requires final fitment verification.
- Software monitoring does not replace independent hardware protection.

---

## 19. Future Development

Potential engineering improvements include:

- Complete PCB testing and validation.
- Improved voltage regulation architecture.
- Automatic solar panel cleaning.
- MPPT optimisation.
- Intelligent battery management.
- Accurate battery state-of-charge measurement.
- Coulomb-counting implementation.
- Automatic load isolation.
- Permanent offline data logging.
- Cloud-based monitoring.
- Secure remote communication.
- Predictive maintenance.
- Improved sensor calibration.
- Low-power optimisation.
- Mobile application development.
- Advanced energy forecasting.
- Multi-sensor expansion.
- Complete n8n automation integration.
- Improved mechanical integration.
- Independent hardware protection validation.

---

## 20. Engineering Skills

### Electronics Engineering

- Electronic Circuit Design
- Schematic Capture
- PCB Design
- Altium Designer
- Circuit Analysis
- Component Selection
- Hardware Troubleshooting
- Electronic Prototyping
- Sensor Integration
- Hardware Testing
- Power Management

### Embedded Systems

- ESP32 Development
- Embedded C/C++
- Arduino IDE
- Analogue-to-Digital Conversion
- GPIO Configuration
- I2C Communication
- OneWire Communication
- FreeRTOS
- Embedded Diagnostics
- Deep-Sleep Management
- Persistent Storage
- Fault Detection
- Non-blocking Firmware Design

### Software and IoT

- HTML
- CSS
- JavaScript
- HTTP Communication
- JSON Data Processing
- Web Dashboard Development
- Wi-Fi Communication
- IoT System Integration
- n8n Automation
- GitHub

### Engineering Development

- System Architecture
- Technical Documentation
- Mechanical Integration
- Engineering Calculations
- Prototype Development
- Testing and Evaluation
- Technical Problem-Solving

---

## 21. Safety and Security

This project is an educational electronics engineering prototype.

It is not a certified commercial battery management system, solar inverter or electrical protection device.

Appropriate independent protection hardware is required before practical deployment.

### Electrical Safety

- Use an appropriate protected battery.
- Use a suitable battery charging circuit.
- Verify voltage regulator outputs.
- Observe sensor voltage and current ratings.
- Do not exceed ESP32 GPIO voltage limits.
- Use appropriate current-limiting resistors.
- Disconnect power before modifying wiring.
- Avoid battery short circuits.
- Do not intentionally overcharge or overheat batteries.
- Do not connect the prototype directly to AC mains.

### Network Security

- Configure Wi-Fi credentials privately.
- Never publish personal passwords.
- Never publish API keys.
- Protect webhook credentials.
- Do not expose unauthenticated ESP32 endpoints publicly.
- Use appropriate network protection for external communication.

---

## 22. Conclusion

The Solar-Powered Energy Monitoring and Management System demonstrates the integration of embedded electronics, electronic circuit design, PCB development, sensor acquisition, wireless communication, intelligent fault detection and mechanical design.

The project combines theoretical engineering knowledge with practical prototype development, embedded programming, system integration, hardware troubleshooting and technical evaluation.

The functional breadboard prototype provides a foundation for further investigation of intelligent renewable energy monitoring, battery management, predictive maintenance and connected electronic systems.

Future development will focus on complete PCB validation, measurement calibration, solar charging verification, improved power management and secure remote automation.

---

## 23. Author

### Joel Jose

**Electronics Engineering Graduate**

New Zealand Diploma in Engineering  
(Electronics Engineering), Level 6

New Zealand

### Professional Links

- [Engineering Portfolio](https://joeljose9400-png.github.io/joeljose-portfolio/)
- [LinkedIn Profile](https://www.linkedin.com/in/joel-jose-engineering/)
- [GitHub Profile](https://github.com/joeljose9400-png)
- [Solar Energy Monitoring Dashboard](https://joeljose9400-png.github.io/solar-monitoring-system/)

---

**Designed and Developed by Joel Jose**

Electronics Engineering | Embedded Systems | PCB Design | IoT | Renewable Energy | Hardware Development

Copyright Joel Jose, 2026.
