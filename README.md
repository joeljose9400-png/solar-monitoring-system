
# Solar-Powered Energy Monitoring and Management System

### Developed by Joel Jose
Electronics Engineering Graduate | New Zealand Diploma in Engineering (Electronics Engineering), Level 6

---

## 1. Project Overview

The Solar-Powered Energy Monitoring and Management System is an ESP32-based embedded electronics project designed to monitor solar energy generation, battery conditions, environmental parameters and system operating status.

The system integrates electronic circuit design, embedded programming, sensor technology, power management, wireless communication, intelligent fault detection and web-based monitoring into a single engineering prototype.

The project includes custom schematic and PCB design using Altium Designer, a functional breadboard prototype, an OLED user interface and an interactive web dashboard.

## 2. Project Objectives

- Monitor solar voltage, current and power.
- Monitor battery voltage and estimate battery charge percentage.
- Measure environmental temperature and relative light intensity.
- Provide real-time system monitoring through an OLED display.
- Detect abnormal operating conditions.
- Generate visual and audible warnings.
- Implement intelligent power-management logic.
- Enable wireless monitoring through Wi-Fi.
- Support remote notification integration through n8n.
- Develop a custom electronic circuit and PCB design.

## 3. System Architecture

```mermaid
flowchart TD
    A[Solar Panel] --> B[Charging and Power Management]
    B --> C[Battery]
    A --> D[INA219 Sensor]
    C --> E[Voltage Divider]
    F[DS18B20 Temperature Sensor] --> H[ESP32]
    G[LDR Light Sensor] --> H
    D --> H
    E --> H
    H --> I[OLED Display]
    H --> J[LED Indicators]
    H --> K[Buzzer]
    H --> L[Wi-Fi Communication]
    L --> M[Web Dashboard]
    L -. Optional Integration .-> N[n8n Automation]
    N --> O[Remote Notifications]
```

## 4. Hardware Components

| Component | Function |
|---|---|
| ESP32 | Main embedded processing and communication |
| INA219 | Voltage, current and power monitoring |
| DS18B20 | Digital temperature measurement |
| LDR | Relative light intensity monitoring |
| SSD1306 OLED | Real-time local display |
| Solar Panel | Renewable energy source |
| Rechargeable Battery | Energy storage |
| Voltage Divider | Battery voltage measurement |
| Charging Circuit | Proposed solar battery charging |
| Buck Converter | Voltage regulation |
| Green LED | Normal operating indication |
| Yellow LED | Warning indication |
| Red LED | Critical condition indication |
| Buzzer | Audible fault warning |
| 2N3904 Transistor | Buzzer switching circuit |
| Push Buttons | User interaction and display navigation |

## 5. Technical Specifications

| Parameter | Specification |
|---|---|
| Microcontroller | ESP32 |
| Programming Environment | Arduino IDE |
| Programming Language | Embedded C/C++ |
| PCB Design Software | Altium Designer |
| Logic Voltage | 3.3 V |
| Display | 128 x 64 SSD1306 OLED |
| OLED Interface | I2C |
| Temperature Interface | OneWire |
| Analogue Measurements | ESP32 ADC |
| Wireless Communication | Wi-Fi |
| Data Format | JSON |
| Dashboard Technologies | HTML, CSS and JavaScript |
| Automation Platform | n8n |
| PCB Design | Two-layer custom PCB |
| OLED Interface | 15 display pages |

## 6. System Features

### Energy Monitoring

- Solar voltage measurement
- Current measurement
- Electrical power calculation
- Energy consumption estimation
- Battery voltage monitoring
- Estimated battery charge percentage
- Energy trend monitoring

Electrical power is calculated using:

P = V x I

Energy is estimated by integrating power over time.

### Environmental Monitoring

- Digital temperature measurement
- Relative light intensity detection
- Environmental condition monitoring
- Sensor fault identification

### OLED Display

The firmware implements a 15-page OLED user interface for displaying electrical measurements, environmental parameters, battery information, wireless connectivity, operating conditions and system diagnostics.

### Intelligent Warning System

The system uses three operating conditions.

| Condition | Indicator | Description |
|---|---|---|
| Normal | Green LED | Parameters within configured operating limits |
| Warning | Yellow LED | Abnormal condition requiring attention |
| Danger | Red LED | Critical condition requiring immediate attention |

### Audible Warning System

The buzzer implements a repeating alarm cycle:

- Buzzer activated for 30 seconds.
- Buzzer remains silent for 60 seconds.
- Warning conditions continue to be monitored.
- The alarm repeats while the relevant fault remains active.
- Audible warnings stop when the fault clears.

### Power Management

The firmware includes deep-sleep and wake-up logic intended to reduce unnecessary energy consumption.

Safety warnings receive priority over energy-saving operations.

When relevant warning conditions are active, deep sleep is inhibited to maintain system monitoring and fault indication.

Deep-sleep performance requires further hardware validation.

### Sensor Diagnostics

- Sensor availability checking
- Communication fault identification
- Invalid measurement detection
- Sensor recovery logic
- System operating status monitoring

## 7. Firmware State Diagram

```mermaid
stateDiagram-v2
    [*] --> Initialisation
    Initialisation --> SensorChecking
    SensorChecking --> Monitoring
    Monitoring --> Normal
    Monitoring --> Warning
    Monitoring --> Danger
    Normal --> Monitoring
    Warning --> Alarm
    Danger --> Alarm
    Alarm --> Monitoring
    Normal --> DeepSleep: Sleep conditions satisfied
    DeepSleep --> Initialisation: Wake-up
```

This diagram represents the high-level firmware operating logic.

## 8. Web-Based Monitoring Dashboard

The project includes an interactive browser-based dashboard developed using HTML, CSS and JavaScript.

Dashboard capabilities include:

- Solar energy monitoring
- Battery monitoring
- Temperature monitoring
- Light intensity monitoring
- Electrical power visualisation
- Historical data visualisation
- System status indication
- Fault and warning monitoring
- Energy estimation
- Dark and light display modes
- Demonstration mode
- Live monitoring configuration
- Remote notification configuration

### Demonstration Mode

Demonstration mode uses simulated sensor measurements to illustrate dashboard functionality without requiring a physical ESP32 connection.

### Live Monitoring Mode

Live monitoring is intended to receive measurements from the ESP32 through a compatible network connection and HTTP API.

## 9. Interactive Dashboard

[Open Solar Energy Monitoring Dashboard](https://joeljose9400-png.github.io/solar-monitoring-system/)

Note: Live measurements require a configured ESP32 connection. The public dashboard can demonstrate simulated measurements.

GitHub Pages must be enabled for this website link to operate.

## 10. n8n Automation and Remote Notifications

The system includes provisions for integrating an external n8n automation workflow.

Potential notification channels include:

- Email notifications
- SMS notifications
- Mobile push notifications
- Voice-call notifications
- Critical system alerts
- System heartbeat notifications

The ESP32 and dashboard can be configured to communicate with a compatible webhook.

Manual notification functionality was demonstrated during project development. Complete automatic notification integration requires further configuration and validation.

## 11. Electronic Circuit Design

The electronic circuit was developed using Altium Designer.

The design includes:

- ESP32 microcontroller interfaces
- Sensor communication circuits
- I2C communication
- OneWire communication
- Analogue voltage measurement
- Voltage regulation
- Battery monitoring
- LED indication circuits
- Transistor-based buzzer driver
- User input circuits
- Power distribution

## 12. PCB Design

A custom two-layer PCB was developed as part of the engineering design process.

PCB development activities included:

- Electronic schematic capture
- Component footprint selection
- Component placement
- PCB routing
- Power and ground distribution
- Design rule checking
- Three-dimensional PCB visualisation
- Hardware integration planning

The functional demonstration used a breadboard prototype. Full manufactured PCB operation requires further verification.

## 13. Power Distribution

```mermaid
flowchart TD
    A[Solar Energy Input] --> B[Proposed Charging Circuit]
    B --> C[Rechargeable Battery]
    C --> D[Voltage Regulation]
    D --> E[ESP32]
    D --> F[Sensor Modules]
    D --> G[OLED Display]
    E --> H[LED Indicators]
    E --> I[Buzzer Driver]
```

The diagram represents the intended power architecture. Independent validation of solar charging and battery protection is required.

## 14. Engineering Calculations

### Electrical Power

P = V x I

Where:

- P = Electrical power in watts
- V = Voltage in volts
- I = Current in amperes

### Electrical Energy

E = P x t

Where:

- E = Electrical energy in watt-hours
- P = Power in watts
- t = Time in hours

### Voltage Divider

Vout = Vin x R2 / (R1 + R2)

The voltage divider reduces battery voltage to a suitable level for analogue measurement through the ESP32 ADC.

### Battery Charge Estimation

Battery charge percentage is estimated using measured battery voltage.

Voltage-based battery percentage is an approximation and does not provide the same accuracy as a calibrated coulomb-counting battery management system.

## 15. Prototype Development

The functional prototype was developed using a breadboard-based implementation.

Development activities included:

- Component integration
- Sensor interfacing
- ESP32 programming
- Serial communication
- I2C communication testing
- OLED display development
- LED and buzzer testing
- Wi-Fi connectivity
- Web dashboard development
- Sensor troubleshooting
- Firmware fault identification
- System integration and testing

## 16. Testing and Validation

| Function | Project Status |
|---|---|
| ESP32 firmware development | Implemented |
| OLED interface | Demonstrated |
| Temperature monitoring | Demonstrated |
| Battery voltage monitoring | Demonstrated |
| Relative light monitoring | Implemented |
| INA219 monitoring | Implemented |
| LED indication | Demonstrated |
| Buzzer warning logic | Demonstrated |
| Wi-Fi connectivity | Demonstrated |
| Web dashboard | Developed |
| Simulated dashboard measurements | Implemented |
| Deep-sleep logic | Requires further validation |
| Automatic n8n notifications | Requires further integration |
| Custom PCB | Designed |
| Complete solar charging system | Requires further validation |

## 17. Project Advantages

- Real-time system monitoring
- Multiple sensor integration
- Local and remote monitoring capability
- Modular electronic architecture
- Intelligent warning logic
- Energy monitoring and estimation
- Expandable embedded firmware
- Custom PCB development
- Potential integration with home automation systems
- Low-cost prototype architecture

## 18. Project Limitations

- Full manufactured PCB validation remains incomplete.
- Battery percentage estimation requires calibration.
- LDR readings represent relative light intensity rather than calibrated solar irradiance.
- Automatic remote notification integration requires further development.
- Deep-sleep energy savings require additional testing.
- Solar charging performance requires independent validation.
- Live dashboard monitoring depends on network configuration.

## 19. Future Improvements

- Automatic solar panel cleaning
- Maximum Power Point Tracking optimisation
- Intelligent battery management
- Accurate battery state-of-charge measurement
- Coulomb-counting integration
- Automatic load isolation
- Offline data logging
- Cloud-based historical data storage
- Secure remote communication
- Predictive maintenance
- Improved PCB design
- Low-power optimisation
- Mobile application development
- Advanced energy forecasting
- Multi-sensor expansion
- Complete n8n automation integration

## 20. Technologies and Tools

### Hardware Engineering

- Electronic Circuit Design
- PCB Design
- Schematic Capture
- Sensor Integration
- Hardware Testing
- Fault Finding
- Power Management
- Electronic Prototyping

### Embedded Software

- Embedded C/C++
- Arduino IDE
- ESP32
- ADC
- I2C
- OneWire
- GPIO
- Wi-Fi
- HTTP
- JSON

### Software and Development Tools

- Altium Designer
- LTspice
- HTML
- CSS
- JavaScript
- GitHub
- n8n

## 21. Repository Structure

```text
solar-monitoring-system/
|
|-- README.md
|-- index.html
|-- firmware/
|-- hardware/
|-- diagrams/
|-- prototype/
|-- documentation/
|-- testing/
|-- automation/
```

Additional firmware, hardware design files and technical documentation will be organised in these directories as they are uploaded.

## 22. Firmware Installation

1. Install Arduino IDE.
2. Install the ESP32 board support package.
3. Install the required sensor and display libraries.
4. Open the ESP32 firmware.
5. Select the appropriate ESP32 development board.
6. Configure the Wi-Fi credentials locally.
7. Connect the electronic components according to the schematic.
8. Compile and upload the firmware.
9. Open the Serial Monitor.
10. Verify sensor measurements and operating conditions.
11. Configure the dashboard connection.

Never publish personal Wi-Fi passwords, API keys or private webhook credentials.

## 23. Safety Notice

This project is an educational engineering prototype.

It is not a certified commercial battery management system, solar inverter or electrical protection device.

Appropriate battery protection, charging circuits, electrical isolation and independent safety mechanisms must be provided before practical deployment.

Do not connect the prototype directly to AC mains electricity.

## 24. Engineering Skills Demonstrated

- Electronics Engineering
- Embedded Systems
- PCB Design
- Altium Designer
- Electronic Circuit Analysis
- Hardware Troubleshooting
- Sensor Integration
- ESP32 Programming
- Power Management
- Hardware Testing
- IoT Development
- Web Dashboard Development
- System Integration
- Engineering Documentation
- Technical Problem-Solving

## 25. Conclusion

The Solar-Powered Energy Monitoring and Management System demonstrates the integration of embedded electronics, sensor acquisition, electronic circuit design, PCB development, wireless communication and intelligent monitoring.

The project provides a foundation for further development of renewable energy monitoring, smart battery management and connected electronic monitoring systems.

## 26. Author

**Joel Jose**

Electronics Engineering Graduate

New Zealand Diploma in Engineering (Electronics Engineering), Level 6

New Zealand

### Professional Links

- [Engineering Portfolio](https://joeljose9400-png.github.io/joeljose-portfolio/)
- [LinkedIn](https://www.linkedin.com/in/joel-jose-engineering/)
- [GitHub](https://github.com/joeljose9400-png)

---

Designed and developed by Joel Jose.

Electronics Engineering | Embedded Systems | Renewable Energy | Hardware Development
