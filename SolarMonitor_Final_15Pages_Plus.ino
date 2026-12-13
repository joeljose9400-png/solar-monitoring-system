/************************************************************
 INTELLIGENT SOLAR ENERGY MONITORING AND MANAGEMENT SYSTEM
 FINAL ADVANCED ENGINEERING EDITION

 ESP32 + INA219 + DS18B20 + LDR + SSD1306 OLED
 WiFi + n8n + Email + SMS + Voice Call
 Deep Sleep + Smart Alarm + Live Dashboard

 Serial Monitor: 115200 baud

 SW1: Sleep request
 SW2: Wake / Silence / Screen navigation

 Monitoring system only.
 Independent battery protection hardware is required.
************************************************************/

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_INA219.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <Preferences.h>
#include <esp_sleep.h>
#include <driver/rtc_io.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include <math.h>

// =========================================================
// 1. WIFI AND N8N CONFIGURATION
// =========================================================

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* N8N_URL =
  "http://YOUR_N8N_HOST:5678/webhook/solar-alert";

const bool N8N_ENABLED = true;
const bool ENABLE_EMAIL = true;
const bool ENABLE_SMS = true;
const bool ENABLE_VOICE_CALL = true;
const bool ENABLE_HEARTBEAT = true;

const bool USE_HOTSPOT_GATEWAY = true;

const unsigned long HEARTBEAT_MS = 600000;
const unsigned long WIFI_RETRY_MS = 15000;
const unsigned long ALERT_RETRY_MS = 30000;

// =========================================================
// 2. ESP32 GPIO CONFIGURATION
// =========================================================

#define SDA_PIN 21
#define SCL_PIN 22

#define DS18B20_PIN 4
#define LDR_PIN 34
#define BATTERY_PIN 35

#define GREEN_LED 18
#define YELLOW_LED 19
#define RED_LED 23

#define BUZZER_PIN 17

#define SLEEP_BUTTON 5
#define WAKE_BUTTON 15

// =========================================================
// 3. OLED CONFIGURATION
// =========================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

const uint8_t TOTAL_SCREENS = 15;

const unsigned long SCREEN_INTERVAL = 4000;
const unsigned long DISPLAY_INTERVAL = 300;

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

Adafruit_INA219 ina219;

OneWire oneWire(DS18B20_PIN);
DallasTemperature ds18b20(&oneWire);

WebServer server(80);
Preferences preferences;

// =========================================================
// 4. BATTERY CONFIGURATION
// Assumes single-cell 3.7V lithium-ion battery
// =========================================================

const float BATTERY_LOW = 3.30;
const float BATTERY_CRITICAL = 3.00;
const float BATTERY_OVER = 4.20;

const float BATTERY_LOW_CLEAR = 3.40;
const float BATTERY_CRITICAL_CLEAR = 3.20;
const float BATTERY_OVER_CLEAR = 4.18;

const float BATTERY_CAPACITY_MAH = 2600.0;
const float BATTERY_NOMINAL_V = 3.70;

const float R1 = 10000.0;
const float R2 = 10000.0;

const float BATTERY_CALIBRATION = 1.0;

// =========================================================
// 5. TEMPERATURE CONFIGURATION
// =========================================================

const float TEMP_WARNING = 40.0;
const float TEMP_DANGER = 50.0;

const float TEMP_WARNING_CLEAR = 38.0;
const float TEMP_DANGER_CLEAR = 48.0;

const float RAPID_HEATING_LIMIT = 2.0;

// =========================================================
// 6. SOLAR CONFIGURATION
// =========================================================

const float SHUNT_RESISTANCE = 0.1;

const float REVERSE_CURRENT_LIMIT = -10.0;

const float INA_MAX_VOLTAGE = 26.0;

// Set actual panel limits if known.
// Zero disables optional panel-specific limits.

const float PANEL_MAX_VOLTAGE = 0.0;
const float PANEL_MAX_CURRENT_MA = 0.0;
const float PANEL_RATED_POWER_W = 0.0;

const float LOW_SOLAR_POWER_W = 0.10;

const float SUNLIGHT_HOURS = 4.0;

// =========================================================
// 7. LIGHT SENSOR CONFIGURATION
// LDR connected from ADC node to GND.
// Fixed resistor connected from 3.3V to ADC node.
// =========================================================

const float LDR_SUPPLY = 3.30;
const float LDR_RESISTOR = 10000.0;

const float LDR_R10 = 50000.0;
const float LDR_GAMMA = 0.7;

const float DARK_LUX = 100.0;
const float BRIGHT_LUX = 10000.0;

// =========================================================
// 8. TIMING CONFIGURATION
// =========================================================

const unsigned long SAMPLE_INTERVAL = 2000;
const unsigned long SMART_INTERVAL = 30000;
const unsigned long RECOVERY_INTERVAL = 5000;
const unsigned long HISTORY_INTERVAL = 5000;

const unsigned long BUZZER_ON_TIME = 30000;
const unsigned long BUZZER_OFF_TIME = 60000;

const unsigned long AUTO_SLEEP_TIME = 60000;
const unsigned long SLEEP_COUNTDOWN = 3000;

const unsigned long MAINTENANCE_DELAY = 300000;

const unsigned long STORAGE_INTERVAL = 300000;

const uint32_t WAKE_SECONDS = 30;

// =========================================================
// 9. SENSOR VARIABLES
// =========================================================

float temperature = NAN;

float solarVoltage = NAN;
float busVoltage = NAN;
float shuntVoltage = NAN;
float solarCurrent = NAN;
float solarPower = NAN;

float batteryVoltage = NAN;
float batteryPercentage = NAN;

float ldrVoltage = NAN;
float ldrResistance = NAN;
float lightLux = NAN;
float irradiance = NAN;

float sensorHealth = 0;

bool oledOK = false;
bool inaOK = false;
bool powerOK = false;
bool temperatureOK = false;
bool temperatureReady = false;
bool batteryOK = false;
bool ldrOK = false;

bool solarAvailable = false;
bool solarActive = false;

bool batteryLow = false;
bool batteryCritical = false;
bool batteryOver = false;

bool tempWarning = false;
bool tempDanger = false;

bool reverseCurrent = false;
bool solarOverVoltage = false;
bool solarOverCurrent = false;
bool inaRangeError = false;

bool nightMode = false;
bool oledDimmed = false;

uint8_t oledAddress = 0x3C;

// =========================================================
// 10. SYSTEM TIMERS
// =========================================================

unsigned long lastSample = 0;
unsigned long lastDisplay = 0;
unsigned long lastScreen = 0;
unsigned long lastRecovery = 0;
unsigned long lastSmart = 0;
unsigned long lastHistory = 0;
unsigned long lastStorage = 0;
unsigned long lastHeartbeat = 0;

unsigned long lastWiFiRetry = 0;
unsigned long lastWiFiGood = 0;
unsigned long lastDashboard = 0;

unsigned long temperatureStarted = 0;
unsigned long lastTemperature = 0;

bool temperaturePending = false;

bool dashboardSeen = false;
bool dashboardStarted = false;
bool previousWiFi = false;

// =========================================================
// 11. STATISTICS
// =========================================================

struct Stats {

  float minimum = INFINITY;
  float maximum = -INFINITY;

  double sum = 0;
  uint32_t count = 0;

  void add(float value) {

    if (!isfinite(value)) return;

    if (value < minimum) minimum = value;
    if (value > maximum) maximum = value;

    sum += value;
    count++;
  }

  float average() const {

    if (!count) return NAN;

    return sum / count;
  }
};

Stats tempStats;
Stats batteryStats;
Stats voltageStats;
Stats currentStats;
Stats powerStats;
Stats lightStats;

uint32_t sampleCount = 0;
uint32_t sensorRecoveries = 0;
uint32_t wifiConnections = 0;
uint32_t wifiDisconnects = 0;
uint32_t dashboardRequests = 0;
unsigned long wifiConnectedSince = 0;
unsigned long longestWiFiSession = 0;

uint32_t maxLoopUS = 0;
uint32_t maxSampleUS = 0;
uint32_t minimumHeap = UINT32_MAX;

// =========================================================
// 12. RETAINED ENERGY AND SLEEP DATA
// =========================================================

RTC_DATA_ATTR uint32_t rtcSignature = 0;

RTC_DATA_ATTR double totalEnergyWh = 0;
RTC_DATA_ATTR float peakPowerW = 0;

RTC_DATA_ATTR uint32_t wakeCount = 0;
RTC_DATA_ATTR uint32_t timerWakeCount = 0;
RTC_DATA_ATTR uint32_t buttonWakeCount = 0;

RTC_DATA_ATTR uint32_t sleepEntries = 0;
RTC_DATA_ATTR uint32_t alarmCycles = 0;
RTC_DATA_ATTR uint32_t alarmAcknowledgements = 0;

RTC_DATA_ATTR uint64_t timerSleepSeconds = 0;
RTC_DATA_ATTR uint64_t awakeSeconds = 0;

RTC_DATA_ATTR bool autoSleepEnabled = true;

double sessionEnergyWh = 0;

float previousPower = 0;
bool previousPowerValid = false;

unsigned long lastEnergyTime = 0;

bool storageOK = false;

String wakeReason = "POWER ON";

// =========================================================
// 13. INTELLIGENT MONITORING VARIABLES
// =========================================================

float previousBattery = NAN;
float previousTemperature = NAN;
float previousSolarPower = NAN;
float previousLux = NAN;

float batteryRate = NAN;
float temperatureRate = NAN;
float powerRate = NAN;
float lightRate = NAN;

float estimatedDailyEnergy = NAN;

unsigned long previousSmartTime = 0;

bool rapidHeating = false;
bool rapidBatteryDrop = false;
bool maintenanceAdvisory = false;

bool maintenanceTracking = false;

unsigned long maintenanceStarted = 0;

uint32_t heatingEvents = 0;
uint32_t batteryDropEvents = 0;
uint32_t maintenanceEvents = 0;

String recommendation = "INITIALIZING";

// =========================================================
// 14. FAULT DEFINITIONS
// =========================================================

enum FaultID {

  BATTERY_OVER_FAULT,
  TEMP_DANGER_FAULT,
  TEMP_SENSOR_FAULT,
  TEMP_WARNING_FAULT,
  BATTERY_LOW_FAULT,
  BATTERY_CRITICAL_FAULT,
  REVERSE_CURRENT_FAULT,
  INA_FAULT,
  LDR_FAULT,
  BATTERY_SENSOR_FAULT,
  WIFI_FAULT,
  N8N_FAULT,
  OLED_FAULT,
  SOLAR_VOLTAGE_FAULT,
  SOLAR_CURRENT_FAULT,
  INA_RANGE_FAULT,
  RAPID_HEATING_FAULT,
  RAPID_BATTERY_DROP_FAULT,
  MAINTENANCE_FAULT,

  FAULT_COUNT
};

const char* faultNames[FAULT_COUNT] = {

  "battery_overvoltage",
  "temperature_danger",
  "temperature_sensor_error",
  "temperature_warning",
  "battery_low",
  "battery_critical",
  "reverse_current",
  "ina219_error",
  "ldr_error",
  "battery_sensor_error",
  "wifi_disconnected",
  "n8n_error",
  "oled_error",
  "solar_overvoltage",
  "solar_overcurrent",
  "ina219_range_error",
  "rapid_heating",
  "rapid_battery_drop",
  "solar_maintenance"
};

const char* faultTitles[FAULT_COUNT] = {

  "BATTERY OVERVOLTAGE",
  "HIGH TEMP DANGER",
  "TEMP SENSOR ERROR",
  "HIGH TEMPERATURE",
  "LOW BATTERY",
  "BATTERY CRITICAL",
  "REVERSE CURRENT",
  "INA219 ERROR",
  "LDR ERROR",
  "BATTERY SENSOR ERROR",
  "WIFI DISCONNECTED",
  "N8N ERROR",
  "OLED ERROR",
  "SOLAR OVERVOLTAGE",
  "SOLAR OVERCURRENT",
  "INA219 RANGE ERROR",
  "RAPID HEATING",
  "RAPID BATTERY DROP",
  "CHECK SOLAR PANEL"
};

const uint32_t CRITICAL_MASK =

  (1UL << BATTERY_OVER_FAULT) |
  (1UL << TEMP_DANGER_FAULT) |
  (1UL << TEMP_SENSOR_FAULT) |
  (1UL << BATTERY_CRITICAL_FAULT) |
  (1UL << BATTERY_SENSOR_FAULT) |
  (1UL << SOLAR_VOLTAGE_FAULT) |
  (1UL << SOLAR_CURRENT_FAULT) |
  (1UL << INA_RANGE_FAULT);

const uint32_t NETWORK_MASK =

  (1UL << WIFI_FAULT) |
  (1UL << N8N_FAULT);

uint32_t activeFaults = 0;
uint32_t previousFaults = 0;
uint32_t previousAlarmFaults = 0;

uint32_t faultStarted[FAULT_COUNT] = {};
uint32_t faultOccurrences[FAULT_COUNT] = {};
uint32_t faultRecoveries[FAULT_COUNT] = {};

uint32_t warningEvents = 0;
uint32_t dangerEvents = 0;
uint32_t recoveryEvents = 0;

bool wifiFault = false;
bool n8nFault = false;

// =========================================================
// 15. ALARM VARIABLES
// =========================================================

enum AlarmPhase {

  ALARM_IDLE,
  ALARM_ON,
  ALARM_OFF
};

AlarmPhase alarmPhase = ALARM_IDLE;

bool buzzerState = false;
bool alarmAcknowledged = false;

bool greenState = false;
bool yellowState = false;
bool redState = false;

unsigned long alarmStarted = 0;

uint8_t screenIndex = 0;

bool autoRotate = true;

bool alarmDisplayOverride = false;

unsigned long alarmDisplayStarted = 0;

// =========================================================
// 16. DEEP SLEEP VARIABLES
// =========================================================

bool sleepPending = false;
bool automaticSleepRequest = false;

bool idleTracking = false;

unsigned long idleStarted = 0;
unsigned long sleepRequested = 0;

// =========================================================
// 17. BUTTON STRUCTURE
// =========================================================

struct Button {

  int pin;

  bool raw = HIGH;
  bool stable = HIGH;

  bool pressed = false;
  bool released = false;

  bool handled = false;

  unsigned long changed = 0;
  unsigned long pressedAt = 0;

  Button(int p) : pin(p) {}

  void begin() {

    pinMode(pin, INPUT_PULLUP);

    raw = digitalRead(pin);
    stable = raw;

    handled = stable == LOW;

    changed = millis();
    pressedAt = millis();
  }

  void update() {

    pressed = false;
    released = false;

    bool value = digitalRead(pin);

    if (value != raw) {

      raw = value;
      changed = millis();
    }

    if (raw != stable &&
        millis() - changed >= 40) {

      stable = raw;

      if (stable == LOW) {

        pressed = true;
        pressedAt = millis();
        handled = false;
      }

      else {

        released = true;
      }
    }
  }
};

Button sw1(SLEEP_BUTTON);
Button sw2(WAKE_BUTTON);

uint8_t tapCount = 0;
unsigned long lastTap = 0;

// =========================================================
// 18. HISTORY STORAGE
// =========================================================

const uint16_t HISTORY_SIZE = 180;
const uint16_t FAULT_HISTORY_SIZE = 64;

struct HistoryRecord {

  uint32_t time;

  float temperature;
  float battery;
  float voltage;
  float current;
  float power;
  float lux;
  float energy;

  uint32_t faults;
};

HistoryRecord history[HISTORY_SIZE];

uint16_t historyHead = 0;
uint16_t historyCount = 0;

struct FaultRecord {

  uint32_t time;
  uint8_t id;
  bool recovered;

  float temperature;
  float battery;
};

FaultRecord faultHistory[FAULT_HISTORY_SIZE];

uint16_t faultHead = 0;
uint16_t faultCount = 0;

// =========================================================
// 19. NOTIFICATION QUEUE
// =========================================================

struct AlertJob {

  char event[80];
  char payload[1800];
  char url[200];

  uint8_t attempts;
  uint32_t retryAt;
};

struct AlertResult {

  AlertJob job;
  int code;
};

const uint8_t ALERT_QUEUE_SIZE = 16;

AlertJob pendingAlerts[ALERT_QUEUE_SIZE];

uint8_t alertCount = 0;

QueueHandle_t workerQueue = nullptr;
QueueHandle_t resultQueue = nullptr;

bool workerReady = false;
bool workerBusy = false;

uint32_t alertsAccepted = 0;
uint32_t alertsFailed = 0;
uint32_t alertsDropped = 0;

int lastHTTPCode = 0;

String n8nStatus = "STARTING";

// =========================================================
// 20. SELF TEST VARIABLES
// =========================================================

bool selfTestActive = false;

uint8_t selfTestStep = 0;

unsigned long selfTestStarted = 0;

// =========================================================
// 21. GENERAL HELPERS
// =========================================================

String number(float value, int decimals = 2) {

  if (!isfinite(value)) return "--";

  return String(value, decimals);
}

String jsonNumber(double value, int decimals = 3) {

  if (!isfinite(value)) return "null";

  return String(value, decimals);
}

String onOff(bool value) {

  return value ? "ON" : "OFF";
}

String jsonBool(bool value) {

  return value ? "true" : "false";
}

String okError(bool value) {

  return value ? "OK" : "ERROR";
}

bool wifiConnected() {

  return WiFi.status() == WL_CONNECTED;
}

bool criticalAlarm() {

  return (activeFaults & CRITICAL_MASK) != 0;
}

uint32_t audibleFaults() {

  // Network failures remain visible but do not
  // continuously activate the physical buzzer.

  return activeFaults & ~NETWORK_MASK;
}

String systemStatus() {

  if (criticalAlarm()) return "DANGER";

  if (activeFaults) return "WARNING";

  if (!temperatureReady) return "STARTING";

  return "NORMAL";
}

String wifiQuality() {

  if (!wifiConnected()) return "OFFLINE";

  int rssi = WiFi.RSSI();

  if (rssi >= -50) return "EXCELLENT";
  if (rssi >= -65) return "GOOD";
  if (rssi >= -75) return "FAIR";

  return "WEAK";
}

bool dashboardActive() {

  return dashboardSeen &&
         wifiConnected() &&
         millis() - lastDashboard < 15000;
}

String uptime() {

  unsigned long seconds = millis() / 1000;

  char buffer[32];

  snprintf(
    buffer,
    sizeof(buffer),
    "%02lu:%02lu:%02lu",
    seconds / 3600,
    (seconds / 60) % 60,
    seconds % 60
  );

  return String(buffer);
}

uint32_t remainingTime(
  unsigned long started,
  unsigned long duration
) {

  unsigned long elapsed = millis() - started;

  if (elapsed >= duration) return 0;

  return (duration - elapsed + 999) / 1000;
}

uint32_t buzzerRemaining() {

  if (alarmPhase == ALARM_ON) {

    return remainingTime(
      alarmStarted,
      BUZZER_ON_TIME
    );
  }

  if (alarmPhase == ALARM_OFF) {

    return remainingTime(
      alarmStarted,
      BUZZER_OFF_TIME
    );
  }

  return 0;
}

String buzzerMode() {

  if (alarmPhase == ALARM_ON)
    return "SOUNDING";

  if (alarmPhase == ALARM_OFF) {

    return alarmAcknowledged ?
      "ACKNOWLEDGED" : "SILENT";
  }

  return "IDLE";
}

String batteryStatus() {

  if (batteryOver) return "OVERVOLTAGE";
  if (batteryCritical) return "CRITICAL";
  if (!batteryOK) return "SENSOR ERROR";
  if (batteryLow) return "LOW BATTERY";
  if (rapidBatteryDrop) return "RAPID DROP";

  if (batteryPercentage >= 95)
    return "NEAR FULL";

  return "NORMAL";
}

String solarStatus() {

  if (!powerOK) return "SENSOR ERROR";
  if (reverseCurrent) return "REVERSE CURRENT";
  if (solarOverVoltage) return "OVERVOLTAGE";
  if (solarOverCurrent) return "OVERCURRENT";
  if (!solarAvailable) return "NO INPUT";
  if (maintenanceAdvisory) return "CHECK PANEL";

  return solarActive ? "ACTIVE" : "IDLE";
}

float remainingCapacity() {

  if (!batteryOK) return NAN;

  return BATTERY_CAPACITY_MAH *
         batteryPercentage / 100.0;
}

float remainingBatteryEnergy() {

  return remainingCapacity() *
         BATTERY_NOMINAL_V / 1000.0;
}

// =========================================================
// 22. LED AND BUZZER CONTROL
// =========================================================

void setLEDs(bool green, bool yellow, bool red) {

  greenState = green;
  yellowState = yellow;
  redState = red;

  digitalWrite(GREEN_LED, green);
  digitalWrite(YELLOW_LED, yellow);
  digitalWrite(RED_LED, red);
}

void setBuzzer(bool enabled) {

  buzzerState = enabled;

  digitalWrite(
    BUZZER_PIN,
    enabled ? HIGH : LOW
  );
}

// =========================================================
// 23. I2C SENSOR DETECTION
// =========================================================

bool i2cPresent(uint8_t address) {

  Wire.beginTransmission(address);

  return Wire.endTransmission() == 0;
}

void scanI2C() {

  Serial.println("\n===== I2C SCANNER =====");

  int count = 0;

  for (int address = 1; address < 127; address++) {

    if (i2cPresent(address)) {

      Serial.printf(
        "Device detected: 0x%02X\n",
        address
      );

      count++;
    }
  }

  Serial.printf("Total devices: %d\n", count);
}

bool readINARegister(
  uint8_t reg,
  uint16_t &value
) {

  Wire.beginTransmission(0x40);
  Wire.write(reg);

  if (Wire.endTransmission(false) != 0)
    return false;

  if (Wire.requestFrom(
        (uint8_t)0x40,
        (uint8_t)2
      ) != 2) {

    return false;
  }

  value = ((uint16_t)Wire.read() << 8);
  value |= (uint8_t)Wire.read();

  return true;
}

// =========================================================
// 24. OLED INITIALIZATION
// =========================================================

void initializeOLED() {

  oledOK = false;

  if (i2cPresent(0x3C))
    oledAddress = 0x3C;

  else if (i2cPresent(0x3D))
    oledAddress = 0x3D;

  else
    return;

  oledOK = display.begin(
    SSD1306_SWITCHCAPVCC,
    oledAddress,
    true,
    false
  );

  if (oledOK) {

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false);

    display.ssd1306_command(
      SSD1306_DISPLAYON
    );

    display.display();

    oledDimmed = false;
  }
}

// =========================================================
// 25. ADC NOISE REDUCTION
// =========================================================

float readADCVoltage(int pin) {

  uint32_t total = 0;

  analogReadMilliVolts(pin);

  for (int i = 0; i < 32; i++) {

    total += analogReadMilliVolts(pin);
  }

  return total / 32000.0f;
}

// =========================================================
// 26. NON-BLOCKING TEMPERATURE MONITORING
// =========================================================

void startTemperature() {

  ds18b20.requestTemperatures();

  temperatureStarted = millis();
  temperaturePending = true;
}

void serviceTemperature() {

  unsigned long now = millis();

  if (temperaturePending &&
      now - temperatureStarted >= 800) {

    float value = ds18b20.getTempCByIndex(0);

    temperaturePending = false;
    temperatureReady = true;
    lastTemperature = now;

    temperatureOK =

      isfinite(value) &&
      value != DEVICE_DISCONNECTED_C &&
      value >= -55 &&
      value <= 125;

    temperature =

      temperatureOK ? value : NAN;

    if (temperatureOK) {

      tempStats.add(temperature);

      tempDanger =

        temperature >= TEMP_DANGER ||

        (tempDanger &&
         temperature >= TEMP_DANGER_CLEAR);

      tempWarning =

        temperature >= TEMP_WARNING ||

        (tempWarning &&
         temperature >= TEMP_WARNING_CLEAR);
    }
  }

  if (!temperaturePending &&
      now - lastTemperature >= 1200) {

    if (!temperatureOK) {

      ds18b20.begin();
      ds18b20.setResolution(12);
      ds18b20.setWaitForConversion(false);
    }

    startTemperature();
  }

  if (temperatureReady &&
      now - lastTemperature > 6000) {

    temperatureOK = false;
    temperature = NAN;
  }
}

// =========================================================
// 27. BATTERY MONITORING
// =========================================================

void readBattery() {

  float adcVoltage =
    readADCVoltage(BATTERY_PIN);

  batteryVoltage =

    adcVoltage *
    ((R1 + R2) / R2) *
    BATTERY_CALIBRATION;

  bool readable =

    isfinite(batteryVoltage) &&
    batteryVoltage >= 0.10;

  batteryOK =

    readable &&
    batteryVoltage >= 2.50 &&
    batteryVoltage <= 4.35;

  batteryPercentage = NAN;

  if (!readable) return;

  batteryOver =

    batteryVoltage > BATTERY_OVER ||

    (batteryOver &&
     batteryVoltage >= BATTERY_OVER_CLEAR);

  batteryCritical =

    batteryVoltage < BATTERY_CRITICAL ||

    (batteryCritical &&
     batteryVoltage < BATTERY_CRITICAL_CLEAR);

  batteryLow =

    batteryVoltage < BATTERY_LOW ||

    (batteryLow &&
     batteryVoltage < BATTERY_LOW_CLEAR);

  if (!batteryOK) return;

  batteryPercentage = constrain(

    (batteryVoltage - 3.0f) /
    1.2f * 100.0f,

    0.0f,
    100.0f
  );

  batteryStats.add(batteryVoltage);
}

// =========================================================
// 28. LDR LIGHT MONITORING
// =========================================================

void readLight() {

  ldrVoltage = readADCVoltage(LDR_PIN);

  lightLux = NAN;
  ldrResistance = NAN;
  irradiance = NAN;

  ldrOK =

    isfinite(ldrVoltage) &&
    ldrVoltage > 0.005 &&
    ldrVoltage < LDR_SUPPLY - 0.005;

  if (!ldrOK) return;

  ldrResistance =

    LDR_RESISTOR *
    ldrVoltage /
    (LDR_SUPPLY - ldrVoltage);

  lightLux =

    10.0f *
    powf(
      LDR_R10 / ldrResistance,
      1.0f / LDR_GAMMA
    );

  // Approximate conversion only.

  irradiance = lightLux / 120.0f;

  ldrOK =

    isfinite(lightLux) &&
    lightLux >= 0;

  if (!ldrOK) return;

  lightStats.add(lightLux);

  if (lightLux < DARK_LUX)
    nightMode = true;

  else if (lightLux > DARK_LUX * 1.5f)
    nightMode = false;
}

// =========================================================
// 29. INA219 SOLAR MONITORING
// =========================================================

void readSolar() {

  powerOK = false;

  solarAvailable = false;
  solarActive = false;

  solarVoltage = NAN;
  busVoltage = NAN;
  shuntVoltage = NAN;
  solarCurrent = NAN;
  solarPower = NAN;

  if (!i2cPresent(0x40)) {

    inaOK = false;
    return;
  }

  if (!inaOK)
    inaOK = ina219.begin(&Wire);

  if (!inaOK) return;

  uint16_t busRaw = 0;
  uint16_t shuntRaw = 0;

  if (!readINARegister(0x02, busRaw) ||
      !readINARegister(0x01, shuntRaw)) {

    inaOK = false;
    return;
  }

  inaRangeError =

    (busRaw & 0x01) != 0 ||

    abs((int)(int16_t)shuntRaw) >= 31990;

  if (inaRangeError) return;

  busVoltage = (busRaw >> 3) * 0.004f;

  shuntVoltage =

    (int16_t)shuntRaw * 0.01f;

  solarVoltage =

    busVoltage + shuntVoltage / 1000.0f;

  // mV / ohms = mA

  solarCurrent =

    shuntVoltage / SHUNT_RESISTANCE;

  // V * mA = mW

  solarPower = solarVoltage * solarCurrent;

  powerOK =

    isfinite(solarVoltage) &&
    isfinite(solarCurrent) &&
    isfinite(solarPower);

  if (!powerOK) return;

  float voltageLimit = INA_MAX_VOLTAGE;

  if (PANEL_MAX_VOLTAGE > 0) {

    voltageLimit = fminf(
      voltageLimit,
      PANEL_MAX_VOLTAGE
    );
  }

  solarOverVoltage =

    solarVoltage >= voltageLimit ||

    (solarOverVoltage &&
     solarVoltage > voltageLimit * 0.95f);

  if (PANEL_MAX_CURRENT_MA > 0) {

    solarOverCurrent =

      fabsf(solarCurrent) >
      PANEL_MAX_CURRENT_MA ||

      (solarOverCurrent &&
       fabsf(solarCurrent) >
       PANEL_MAX_CURRENT_MA * 0.95f);
  }

  reverseCurrent =

    solarCurrent < REVERSE_CURRENT_LIMIT ||

    (reverseCurrent && solarCurrent < -5.0);

  solarAvailable = solarVoltage >= 0.5;

  solarActive =

    solarAvailable &&
    solarCurrent > 10 &&
    solarPower > 10;

  voltageStats.add(solarVoltage);
  currentStats.add(solarCurrent);
  powerStats.add(solarPower / 1000.0);

  if (solarPower / 1000.0 > peakPowerW) {

    peakPowerW = solarPower / 1000.0;
  }
}

// =========================================================
// 30. ENERGY GENERATION CALCULATION
// =========================================================

void updateEnergy() {

  unsigned long now = millis();

  unsigned long elapsed = now - lastEnergyTime;

  lastEnergyTime = now;

  bool valid = powerOK && solarAvailable;

  float watts =

    valid ? fmaxf(0, solarPower / 1000.0) : 0;

  if (valid &&
      previousPowerValid &&
      elapsed <= SAMPLE_INTERVAL * 3) {

    double energy =

      (previousPower + watts) / 2.0 *
      elapsed / 3600000.0;

    sessionEnergyWh += energy;
    totalEnergyWh += energy;
  }

  previousPower = watts;
  previousPowerValid = valid;
}

// =========================================================
// 31. COMPLETE SENSOR MEASUREMENTS
// =========================================================

void readMeasurements() {

  unsigned long started = micros();

  readBattery();
  readLight();
  readSolar();

  updateEnergy();

  sampleCount++;

  unsigned long elapsed = micros() - started;

  if (elapsed > maxSampleUS)
    maxSampleUS = elapsed;
}

// =========================================================
// 32. AUTOMATIC SENSOR RECOVERY
// =========================================================

void serviceSensorRecovery() {

  if (millis() - lastRecovery <
      RECOVERY_INTERVAL) return;

  lastRecovery = millis();

  if (oledOK && !i2cPresent(oledAddress)) {

    oledOK = false;
  }

  if (!oledOK) {

    initializeOLED();

    if (oledOK) {

      sensorRecoveries++;

      Serial.println("OLED RECOVERED");
    }
  }

  if (!inaOK && i2cPresent(0x40)) {

    inaOK = ina219.begin(&Wire);

    if (inaOK) {

      sensorRecoveries++;

      Serial.println("INA219 RECOVERED");
    }
  }
}

// =========================================================
// 33. SMART TREND ANALYSIS
// =========================================================

float calculateRate(
  float current,
  float previous,
  float minutes
) {

  if (!isfinite(current) ||
      !isfinite(previous) ||
      minutes <= 0) {

    return NAN;
  }

  return (current - previous) / minutes;
}

void serviceIntelligence() {

  uint8_t healthy = 0;

  if (temperatureOK) healthy++;
  if (batteryOK) healthy++;
  if (powerOK) healthy++;
  if (ldrOK) healthy++;
  if (oledOK) healthy++;

  sensorHealth = healthy * 20.0;

  unsigned long now = millis();

  if (now - lastSmart < SMART_INTERVAL)
    return;

  lastSmart = now;

  float currentBattery =

    batteryOK ? batteryVoltage : NAN;

  float currentTemperature =

    temperatureOK ? temperature : NAN;

  float currentPower =

    powerOK ? solarPower / 1000.0 : NAN;

  float currentLight =

    ldrOK ? lightLux : NAN;

  if (previousSmartTime) {

    float minutes =

      (now - previousSmartTime) / 60000.0;

    batteryRate = calculateRate(

      currentBattery,
      previousBattery,
      minutes
    );

    temperatureRate = calculateRate(

      currentTemperature,
      previousTemperature,
      minutes
    );

    powerRate = calculateRate(

      currentPower,
      previousSolarPower,
      minutes
    );

    lightRate = calculateRate(

      currentLight,
      previousLux,
      minutes
    );
  }

  previousBattery = currentBattery;
  previousTemperature = currentTemperature;
  previousSolarPower = currentPower;
  previousLux = currentLight;

  previousSmartTime = now;

  bool oldHeating = rapidHeating;
  bool oldDrop = rapidBatteryDrop;

  rapidHeating =

    isfinite(temperatureRate) &&
    temperatureRate > RAPID_HEATING_LIMIT;

  rapidBatteryDrop =

    isfinite(batteryRate) &&
    batteryRate < -0.15;

  if (rapidHeating && !oldHeating)
    heatingEvents++;

  if (rapidBatteryDrop && !oldDrop)
    batteryDropEvents++;

  if (isfinite(powerStats.average())) {

    estimatedDailyEnergy =

      fmaxf(0, powerStats.average()) *
      SUNLIGHT_HOURS;
  }
}

// =========================================================
// 34. SOLAR MAINTENANCE DETECTION
// =========================================================

void serviceMaintenance() {

  bool lowOutput =

    powerOK &&
    ldrOK &&
    batteryOK &&
    solarAvailable &&
    !batteryOver &&
    !reverseCurrent &&
    batteryPercentage < 90 &&
    lightLux >= BRIGHT_LUX &&
    solarPower >= 0 &&
    solarPower / 1000.0 < LOW_SOLAR_POWER_W;

  if (lowOutput) {

    if (!maintenanceTracking) {

      maintenanceTracking = true;
      maintenanceStarted = millis();
    }

    if (!maintenanceAdvisory &&
        millis() - maintenanceStarted >=
        MAINTENANCE_DELAY) {

      maintenanceAdvisory = true;

      maintenanceEvents++;

      Serial.println(
        "ADVISORY: CHECK PANEL, WIRING AND LOAD"
      );
    }
  }

  else {

    maintenanceTracking = false;
    maintenanceAdvisory = false;
  }
}

// =========================================================
// 35. MULTIPLE FAULT MANAGEMENT
// =========================================================

void setFault(uint8_t id, bool condition) {

  if (condition)
    activeFaults |= (1UL << id);

  else
    activeFaults &= ~(1UL << id);
}

void updateFaults() {

  setFault(BATTERY_OVER_FAULT, batteryOver);

  setFault(TEMP_DANGER_FAULT, tempDanger);

  setFault(
    TEMP_SENSOR_FAULT,
    temperatureReady && !temperatureOK
  );

  setFault(
    TEMP_WARNING_FAULT,
    tempWarning && !tempDanger
  );

  setFault(
    BATTERY_LOW_FAULT,
    batteryLow && !batteryCritical
  );

  setFault(
    BATTERY_CRITICAL_FAULT,
    batteryCritical
  );

  setFault(REVERSE_CURRENT_FAULT, reverseCurrent);

  setFault(INA_FAULT, !powerOK);
  setFault(LDR_FAULT, !ldrOK);
  setFault(BATTERY_SENSOR_FAULT, !batteryOK);

  setFault(WIFI_FAULT, wifiFault);
  setFault(N8N_FAULT, n8nFault);

  setFault(OLED_FAULT, !oledOK);

  setFault(
    SOLAR_VOLTAGE_FAULT,
    solarOverVoltage
  );

  setFault(
    SOLAR_CURRENT_FAULT,
    solarOverCurrent
  );

  setFault(INA_RANGE_FAULT, inaRangeError);

  setFault(RAPID_HEATING_FAULT, rapidHeating);

  setFault(
    RAPID_BATTERY_DROP_FAULT,
    rapidBatteryDrop
  );

  setFault(
    MAINTENANCE_FAULT,
    maintenanceAdvisory
  );
}

// =========================================================
// 36. BUZZER 30 SECONDS ON / 60 SECONDS OFF
// =========================================================

void startAlarm() {

  alarmPhase = ALARM_ON;

  alarmStarted = millis();

  alarmAcknowledged = false;

  alarmCycles++;

  setBuzzer(true);

  alarmDisplayOverride = true;
  alarmDisplayStarted = millis();


}

void silenceAlarm() {

  if (!audibleFaults()) return;

  setBuzzer(false);

  alarmPhase = ALARM_OFF;

  alarmStarted = millis();

  alarmAcknowledged = true;

  alarmAcknowledgements++;

  alarmDisplayOverride = false;

  screenIndex = 0;
  lastScreen = millis();

  Serial.println("ALARM ACKNOWLEDGED");
  Serial.println("BUZZER MUTED FOR 60 SECONDS");
}

void serviceAlarm() {

  unsigned long now = millis();

  uint32_t audible = audibleFaults();

  uint32_t newFaults =

    audible & ~previousAlarmFaults;

  previousAlarmFaults = audible;

  if (activeFaults) {

    selfTestActive = false;

    if (criticalAlarm())
      setLEDs(false, false, true);

    else
      setLEDs(false, true, false);
  }

  else if (!selfTestActive) {

    setLEDs(
      temperatureReady,
      false,
      false
    );
  }

  if (!audible) {

    alarmPhase = ALARM_IDLE;

    alarmAcknowledged = false;

    alarmDisplayOverride = false;

    if (!selfTestActive)
      setBuzzer(false);

    return;
  }

  if (newFaults ||
      alarmPhase == ALARM_IDLE) {

    startAlarm();
  }

  if (alarmPhase == ALARM_ON &&
      now - alarmStarted >= BUZZER_ON_TIME) {

    setBuzzer(false);

    alarmPhase = ALARM_OFF;

    alarmStarted = now;

    alarmDisplayOverride = false;

    screenIndex = 0;
    lastScreen = now;


  }

  if (alarmPhase == ALARM_OFF &&
      now - alarmStarted >= BUZZER_OFF_TIME) {

    startAlarm();
  }
}

// =========================================================
// 37. INTELLIGENT RECOMMENDATIONS
// =========================================================

void updateRecommendation() {

  if (batteryOver)
    recommendation = "CHECK CHARGER";

  else if (tempDanger)
    recommendation = "CHECK OVERHEATING";

  else if (batteryCritical)
    recommendation = "BATTERY CRITICAL";

  else if (criticalAlarm())
    recommendation = "CHECK CRITICAL FAULT";

  else if (sensorHealth < 100)
    recommendation = "CHECK SENSORS";

  else if (rapidHeating)
    recommendation = "TEMP RISING FAST";

  else if (rapidBatteryDrop)
    recommendation = "CHECK BATTERY LOAD";

  else if (maintenanceAdvisory)
    recommendation = "INSPECT SOLAR PANEL";

  else if (batteryLow)
    recommendation = "RECHARGE BATTERY";

  else if (activeFaults)
    recommendation = "CHECK WARNINGS";

  else if (nightMode)
    recommendation = "POWER SAVING";

  else if (!solarAvailable)
    recommendation = "NO SOLAR INPUT";

  else
    recommendation = "SYSTEM NORMAL";
}

// =========================================================
// 38. JSON API
// =========================================================

String buildJSON() {

  String j = "{";

  j.reserve(3500);

  j += "\"temperature_c\":" +
       jsonNumber(temperature) + ",";

  j += "\"battery_voltage\":" +
       jsonNumber(batteryVoltage) + ",";

  j += "\"battery_percentage\":" +
       jsonNumber(batteryPercentage) + ",";

  j += "\"voltage_v\":" +
       jsonNumber(solarVoltage) + ",";

  j += "\"current_ma\":" +
       jsonNumber(solarCurrent) + ",";

  j += "\"power_mw\":" +
       jsonNumber(solarPower) + ",";

  j += "\"power_w\":" +
       jsonNumber(solarPower / 1000.0) + ",";

  j += "\"light_lux\":" +
       jsonNumber(lightLux) + ",";

  j += "\"irradiance_wm2\":" +
       jsonNumber(irradiance) + ",";

  j += "\"energy_wh\":" +
       jsonNumber(sessionEnergyWh, 6) + ",";

  j += "\"total_energy_wh\":" +
       jsonNumber(totalEnergyWh, 6) + ",";

  j += "\"peak_power_w\":" +
       jsonNumber(peakPowerW) + ",";

  j += "\"sensor_health\":" +
       jsonNumber(sensorHealth) + ",";

  j += "\"battery_rate\":" +
       jsonNumber(batteryRate) + ",";

  j += "\"temperature_rate\":" +
       jsonNumber(temperatureRate) + ",";

  j += "\"power_rate\":" +
       jsonNumber(powerRate) + ",";

  j += "\"light_rate\":" +
       jsonNumber(lightRate) + ",";

  j += "\"estimated_daily_wh\":" +
       jsonNumber(estimatedDailyEnergy) + ",";

  j += "\"remaining_capacity_mah\":" +
       jsonNumber(remainingCapacity()) + ",";

  j += "\"remaining_battery_wh\":" +
       jsonNumber(remainingBatteryEnergy()) + ",";

  j += "\"night_mode\":" +
       jsonBool(nightMode && ldrOK) + ",";

  j += "\"rapid_heating\":" +
       jsonBool(rapidHeating) + ",";

  j += "\"rapid_battery_drop\":" +
       jsonBool(rapidBatteryDrop) + ",";

  j += "\"maintenance\":" +
       jsonBool(maintenanceAdvisory) + ",";

  j += "\"buzzer\":" +
       jsonBool(buzzerState) + ",";

  j += "\"buzzer_mode\":\"" +
       buzzerMode() + "\",";

  j += "\"buzzer_remaining\":" +
       String(buzzerRemaining()) + ",";

  j += "\"alarm_cycles\":" +
       String(alarmCycles) + ",";

  j += "\"alarm_acknowledgements\":" +
       String(alarmAcknowledgements) + ",";

  j += "\"green_led\":" +
       jsonBool(greenState) + ",";

  j += "\"yellow_led\":" +
       jsonBool(yellowState) + ",";

  j += "\"red_led\":" +
       jsonBool(redState) + ",";

  j += "\"auto_sleep_enabled\":" +
       jsonBool(autoSleepEnabled) + ",";

  j += "\"sleep_entries\":" +
       String(sleepEntries) + ",";

  j += "\"sleep_remaining\":" +
       String(
         idleTracking ?
         remainingTime(idleStarted, AUTO_SLEEP_TIME) :
         0
       ) + ",";

  j += "\"wake_count\":" +
       String(wakeCount) + ",";

  j += "\"timer_wake_count\":" +
       String(timerWakeCount) + ",";

  j += "\"button_wake_count\":" +
       String(buttonWakeCount) + ",";

  j += "\"fault_mask\":" +
       String(activeFaults) + ",";

  j += "\"warning_events\":" +
       String(warningEvents) + ",";

  j += "\"danger_events\":" +
       String(dangerEvents) + ",";

  j += "\"recovery_events\":" +
       String(recoveryEvents) + ",";

  j += "\"free_heap\":" +
       String(ESP.getFreeHeap()) + ",";

  j += "\"sample_count\":" +
       String(sampleCount) + ",";

  j += "\"alerts_accepted\":" +
       String(alertsAccepted) + ",";

  j += "\"alerts_failed\":" +
       String(alertsFailed) + ",";

  j += "\"status\":\"" +
       systemStatus() + "\",";

  j += "\"battery_status\":\"" +
       batteryStatus() + "\",";

  j += "\"solar_status\":\"" +
       solarStatus() + "\",";

  j += "\"recommendation\":\"" +
       recommendation + "\",";

  j += "\"wifi\":\"" +
       wifiQuality() + "\",";

  j += "\"n8n\":\"" +
       n8nStatus + "\",";

  j += "\"ip_address\":\"" + (wifiConnected() ? WiFi.localIP().toString() : String("")) + "\",";
  j += "\"wifi_rssi_dbm\":" + (wifiConnected() ? String(WiFi.RSSI()) : String("null")) + ",";
  j += "\"wifi_disconnects\":" + String(wifiDisconnects) + ",";
  j += "\"wifi_connections\":" + String(wifiConnections) + ",";
  j += "\"dashboard_requests\":" + String(dashboardRequests) + ",";
  j += "\"dashboard_active\":" + jsonBool(dashboardActive()) + ",";
  j += "\"oled_page\":" + String(screenIndex + 1) + ",";
  j += "\"uptime_seconds\":" +
       String(millis() / 1000);

  j += "}";

  return j;
}

// =========================================================
// 39. BACKGROUND N8N NOTIFICATION WORKER
// =========================================================

void notificationWorker(void* parameter) {

  AlertJob job;

  for (;;) {

    if (xQueueReceive(
          workerQueue,
          &job,
          portMAX_DELAY
        ) != pdTRUE) {

      continue;
    }

    AlertResult result;

    result.job = job;
    result.code = -1;

    if (WiFi.status() == WL_CONNECTED) {

      WiFiClient client;
      HTTPClient http;

      http.setConnectTimeout(3000);
      http.setTimeout(5000);

      if (http.begin(client, job.url)) {

        http.addHeader(
          "Content-Type",
          "application/json"
        );

        result.code = http.POST(

          (uint8_t*)job.payload,
          strlen(job.payload)
        );

        http.end();
      }
    }

    xQueueSend(
      resultQueue,
      &result,
      portMAX_DELAY
    );
  }
}

void initializeNotifications() {

  if (!N8N_ENABLED) {

    n8nStatus = "DISABLED";
    return;
  }

  workerQueue = xQueueCreate(
    1,
    sizeof(AlertJob)
  );

  resultQueue = xQueueCreate(
    1,
    sizeof(AlertResult)
  );

  if (!workerQueue || !resultQueue) {

    n8nFault = true;

    n8nStatus = "QUEUE ERROR";

    return;
  }

  workerReady =

    xTaskCreate(
      notificationWorker,
      "SolarAlerts",
      12288,
      nullptr,
      1,
      nullptr
    ) == pdPASS;

  n8nFault = !workerReady;

  n8nStatus =

    workerReady ? "READY" : "WORKER ERROR";
}

String webhookURL() {

  if (USE_HOTSPOT_GATEWAY &&
      wifiConnected()) {

    IPAddress gateway = WiFi.gatewayIP();

    if (gateway != IPAddress(0,0,0,0)) {

      return

        String("http://") +
        gateway.toString() +
        ":5678/webhook/solar-alert";
    }
  }

  return String(N8N_URL);
}

// =========================================================
// 40. EMAIL / SMS / VOICE CALL PAYLOAD
// =========================================================

void queueAlert(
  String event,
  String severity,
  bool recovered
) {

  if (!N8N_ENABLED) return;

  if (!workerReady ||
      alertCount >= ALERT_QUEUE_SIZE) {

    alertsDropped++;
    n8nFault = true;

    return;
  }

  bool danger =

    severity == "DANGER" && !recovered;

  String payload = "{";

  payload.reserve(1800);

  payload += "\"device\":\"ESP32\",";
  payload += "\"source\":\"solar_monitor\",";

  payload += "\"event_type\":\"" +
             event + "\",";

  payload += "\"level\":\"" +
             severity + "\",";

  payload += "\"condition_cleared\":" +
             jsonBool(recovered) + ",";

  payload += "\"email_requested\":" +
             jsonBool(ENABLE_EMAIL) + ",";

  payload += "\"sms_requested\":" +
             jsonBool(ENABLE_SMS && danger) + ",";

  payload += "\"voice_call_requested\":" +

             jsonBool(
               ENABLE_VOICE_CALL && danger
             ) + ",";

  payload += "\"temperature_c\":" +
             jsonNumber(temperature) + ",";

  payload += "\"battery_voltage\":" +
             jsonNumber(batteryVoltage) + ",";

  payload += "\"battery_percentage\":" +
             jsonNumber(batteryPercentage) + ",";

  payload += "\"voltage_v\":" +
             jsonNumber(solarVoltage) + ",";

  payload += "\"current_ma\":" +
             jsonNumber(solarCurrent) + ",";

  payload += "\"power_mw\":" +
             jsonNumber(solarPower) + ",";

  payload += "\"light_lux\":" +
             jsonNumber(lightLux) + ",";

  payload += "\"energy_wh\":" +
             jsonNumber(totalEnergyWh, 6) + ",";

  payload += "\"sensor_health\":" +
             jsonNumber(sensorHealth) + ",";

  payload += "\"recommendation\":\"" +
             recommendation + "\",";

  payload += "\"message\":\"" +
             event + "\"";

  payload += "}";

  AlertJob job = {};

  if (payload.length() >= sizeof(job.payload)) {

    alertsDropped++;
    n8nFault = true;

    return;
  }

  event.toCharArray(
    job.event,
    sizeof(job.event)
  );

  payload.toCharArray(
    job.payload,
    sizeof(job.payload)
  );

  job.attempts = 0;
  job.retryAt = millis();

  pendingAlerts[alertCount++] = job;

  n8nStatus = "QUEUED";
}

// =========================================================
// 41. FAULT HISTORY AND AUTOMATIC ALERTS
// =========================================================

void observeFaults() {

  uint32_t changed =

    activeFaults ^ previousFaults;

  if (!changed) return;

  for (uint8_t i = 0; i < FAULT_COUNT; i++) {

    uint32_t bit = 1UL << i;

    if (!(changed & bit)) continue;

    bool recovered = !(activeFaults & bit);

    if (recovered) {

      recoveryEvents++;
      faultRecoveries[i]++;
    }

    else {

      faultOccurrences[i]++;
      faultStarted[i] = millis();

      if (CRITICAL_MASK & bit)
        dangerEvents++;

      else
        warningEvents++;
    }

    FaultRecord &r = faultHistory[faultHead];

    r.time = millis() / 1000;
    r.id = i;
    r.recovered = recovered;

    r.temperature = temperature;
    r.battery = batteryVoltage;

    faultHead =

      (faultHead + 1) % FAULT_HISTORY_SIZE;

    if (faultCount < FAULT_HISTORY_SIZE)
      faultCount++;

    Serial.print("FAULT: ");
    Serial.print(faultTitles[i]);

    Serial.println(

      recovered ? " CLEARED" : " ACTIVE"
    );

    // Avoid recursive n8n error notifications.

    if (i == N8N_FAULT) continue;

    String event = faultNames[i];

    if (recovered)
      event += "_recovery";

    String severity =

      recovered ? "NORMAL" :

      (CRITICAL_MASK & bit) ?
      "DANGER" : "WARNING";

    queueAlert(
      event,
      severity,
      recovered
    );
  }

  previousFaults = activeFaults;
}

// =========================================================
// 42. AUTOMATIC NOTIFICATION RETRY
// =========================================================

void serviceNotifications() {

  if (!workerReady) return;

  AlertResult result;

  if (workerBusy &&

      xQueueReceive(
        resultQueue,
        &result,
        0
      ) == pdTRUE) {

    workerBusy = false;

    lastHTTPCode = result.code;

    if (result.code >= 200 &&
        result.code < 300) {

      alertsAccepted++;

      n8nFault = false;

      n8nStatus = "ACCEPTED";

      Serial.println("N8N WEBHOOK ACCEPTED");
    }

    else {

      alertsFailed++;

      n8nFault = true;

      if (result.job.attempts < 3 &&
          alertCount < ALERT_QUEUE_SIZE) {

        result.job.retryAt =

          millis() + ALERT_RETRY_MS;

        pendingAlerts[alertCount++] =
          result.job;

        n8nStatus = "RETRY PENDING";
      }

      else {

        alertsDropped++;

        n8nStatus = "FAILED";
      }
    }
  }

  if (!wifiConnected() ||
      workerBusy ||
      !alertCount) {

    return;
  }

  int selected = -1;

  for (uint8_t i = 0; i < alertCount; i++) {

    if ((int32_t)(
          millis() -
          pendingAlerts[i].retryAt
        ) >= 0) {

      selected = i;
      break;
    }
  }

  if (selected < 0) return;

  AlertJob job = pendingAlerts[selected];

  String url = webhookURL();

  if (url.length() >= sizeof(job.url))
    return;

  url.toCharArray(job.url, sizeof(job.url));

  job.attempts++;

  if (xQueueSend(
        workerQueue,
        &job,
        0
      ) == pdTRUE) {

    for (int i = selected;
         i + 1 < alertCount;
         i++) {

      pendingAlerts[i] = pendingAlerts[i + 1];
    }

    alertCount--;

    workerBusy = true;

    n8nStatus = "SENDING";
  }
}

// =========================================================
// 43. PERIODIC HEARTBEAT
// =========================================================

void serviceHeartbeat() {

  if (!ENABLE_HEARTBEAT ||
      !wifiConnected()) return;

  if (millis() - lastHeartbeat >= HEARTBEAT_MS) {

    lastHeartbeat = millis();

    // Heartbeat does not request SMS or voice calls.

    queueAlert(
      "system_heartbeat",
      "INFO",
      false
    );
  }
}

// =========================================================
// 44. HISTORY RECORDING
// =========================================================

void serviceHistory() {

  if (millis() - lastHistory <
      HISTORY_INTERVAL) return;

  lastHistory = millis();

  HistoryRecord &r = history[historyHead];

  r.time = millis() / 1000;

  r.temperature = temperature;
  r.battery = batteryVoltage;
  r.voltage = solarVoltage;
  r.current = solarCurrent;
  r.power = solarPower / 1000.0;
  r.lux = lightLux;
  r.energy = sessionEnergyWh;

  r.faults = activeFaults;

  historyHead =

    (historyHead + 1) % HISTORY_SIZE;

  if (historyCount < HISTORY_SIZE)
    historyCount++;
}

// =========================================================
// 45. BUILT-IN PROFESSIONAL WEB DASHBOARD
// =========================================================

const char DASHBOARD_HTML[] PROGMEM = R"HTML(

<!DOCTYPE html>
<html>
<head>

<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>Smart Solar Energy Monitor</title>

<style>

*{box-sizing:border-box}

body{
 margin:0;
 padding:22px;
 background:#0f172a;
 color:#f1f5f9;
 font-family:Arial,sans-serif;
}

h1{font-size:28px}
h2{font-size:19px}

.subtitle{
 color:#94a3b8;
 margin-bottom:20px;
}

.grid{
 display:grid;
 grid-template-columns:
 repeat(auto-fit,minmax(170px,1fr));
 gap:14px;
}

.card{
 background:#1e293b;
 border:1px solid #334155;
 border-radius:12px;
 padding:18px;
}

.label{
 color:#94a3b8;
 font-size:13px;
}

.value{
 font-size:25px;
 font-weight:bold;
 margin-top:10px;
 color:#38bdf8;
 overflow-wrap:anywhere;
}

.status{
 padding:14px;
 border-radius:8px;
 background:#1e293b;
 margin-bottom:18px;
}

canvas{
 background:#1e293b;
 width:100%;
 height:200px;
 border-radius:10px;
}

.graphs{
 display:grid;
 grid-template-columns:
 repeat(auto-fit,minmax(280px,1fr));
 gap:18px;
}

a{
 color:#38bdf8;
 text-decoration:none;
}

footer{
 color:#94a3b8;
 margin-top:30px;
}

</style>

</head>

<body>

<h1>Intelligent Solar Energy Monitor</h1>

<div class="subtitle">
 Advanced Engineering Monitoring System
</div>

<div class="status" id="connection">
 Connecting to ESP32...
</div>

<div class="grid" id="cards"></div>

<h2>Live Engineering Graphs</h2>

<div class="graphs">

<div>
<h2>Solar Power (W)</h2>
<canvas id="power"></canvas>
</div>

<div>
<h2>Battery Voltage (V)</h2>
<canvas id="battery"></canvas>
</div>

<div>
<h2>Temperature (C)</h2>
<canvas id="temp"></canvas>
</div>

<div>
<h2>Light Intensity (estimated lux)</h2>
<canvas id="light"></canvas>
</div>

<div>
<h2>Solar Current (mA)</h2>
<canvas id="current"></canvas>
</div>

<div>
<h2>Solar Voltage (V)</h2>
<canvas id="voltage"></canvas>
</div>

</div>

<h2>Engineering Data Export</h2>

<p>
<a href="/history.csv">
Download Sensor History CSV
</a>
</p>

<p>
<a href="/fault-history.csv">
Download Fault History CSV
</a>
</p>

<p>
<a href="/api/data">View Live JSON API</a>
</p>

<p>
<a href="/api/faults">View Active Faults</a>
</p>

<footer>
Battery percentage, lux and daily energy
are estimated values.
</footer>

<script>

const fields = [

 ["Solar Voltage","voltage_v","V"],
 ["Solar Current","current_ma","mA"],
 ["Solar Power","power_w","W"],
 ["Battery Voltage","battery_voltage","V"],
 ["Battery Estimate","battery_percentage","%"],
 ["Temperature","temperature_c","C"],
 ["Light Estimate","light_lux","lux"],
 ["Irradiance Estimate","irradiance_wm2","W/m2"],
 ["Total Energy","total_energy_wh","Wh"],
 ["Peak Power","peak_power_w","W"],
 ["Daily Energy Estimate","estimated_daily_wh","Wh"],
 ["Sensor Health","sensor_health","%"],
 ["Battery Trend","battery_rate","V/min"],
 ["Temperature Trend","temperature_rate","C/min"],
 ["Power Trend","power_rate","W/min"],
 ["System Status","status",""],
 ["Battery Status","battery_status",""],
 ["Solar Status","solar_status",""],
 ["Buzzer","buzzer",""],
 ["Buzzer Mode","buzzer_mode",""],
 ["Alarm Timer","buzzer_remaining","s"],
 ["Alarm Cycles","alarm_cycles",""],
 ["Acknowledgements","alarm_acknowledgements",""],
 ["Automatic Sleep","auto_sleep_enabled",""],
 ["Sleep Entries","sleep_entries",""],
 ["Wake Count","wake_count",""],
 ["Timer Wakes","timer_wake_count",""],
 ["Button Wakes","button_wake_count",""],
 ["Night Mode","night_mode",""],
 ["Rapid Heating","rapid_heating",""],
 ["Battery Drop","rapid_battery_drop",""],
 ["Maintenance","maintenance",""],
 ["WiFi","wifi",""],
 ["n8n","n8n",""],
 ["Alerts Accepted","alerts_accepted",""],
 ["Recommendation","recommendation",""]

];

const traces = {

 power:[],
 battery:[],
 temp:[],
 light:[],
 current:[],
 voltage:[]
};

function draw(id,values){

 const canvas=document.getElementById(id);
 const ctx=canvas.getContext("2d");

 canvas.width=canvas.clientWidth;
 canvas.height=200;

 const w=canvas.width;
 const h=canvas.height;

 ctx.clearRect(0,0,w,h);

 const valid=values.filter(Number.isFinite);

 if(valid.length<2)return;

 let min=Math.min(...valid);
 let max=Math.max(...valid);

 if(min===max){

  min-=0.5;
  max+=0.5;
 }

 ctx.font="11px Arial";

 for(let i=0;i<=4;i++){

  const y=15+i*(h-40)/4;

  ctx.strokeStyle="#475569";

  ctx.beginPath();
  ctx.moveTo(58,y);
  ctx.lineTo(w-10,y);
  ctx.stroke();

  ctx.fillStyle="#cbd5e1";

  ctx.fillText(
   (max-(max-min)*i/4).toFixed(2),
   3,y+4
  );
 }

 ctx.strokeStyle="#38bdf8";
 ctx.lineWidth=2;

 ctx.beginPath();

 let drawing=false;

 values.forEach((value,index)=>{

  if(!Number.isFinite(value)){

   drawing=false;
   return;
  }

  const x=58+index*(w-70)/
   Math.max(1,values.length-1);

  const y=15+(max-value)/
   (max-min)*(h-40);

  if(!drawing){

   ctx.moveTo(x,y);
   drawing=true;
  }

  else{

   ctx.lineTo(x,y);
  }

 });

 ctx.stroke();

 ctx.fillStyle="#94a3b8";
 ctx.fillText("Recent samples",60,h-5);
}

function append(id,value){

 traces[id].push(value);

 if(traces[id].length>90)
  traces[id].shift();

 draw(id,traces[id]);
}

async function update(){

 try{

  const response=await fetch(
   "/api/data",
   {cache:"no-store"}
  );

  if(!response.ok)
   throw Error("HTTP");

  const d=await response.json();

  document.getElementById(
   "connection"
  ).textContent=
   "LIVE - ESP32 CONNECTED | "+d.status;

  const container=
   document.getElementById("cards");

  container.innerHTML="";

  fields.forEach(([label,key,unit])=>{

   let value=d[key];

   if(value===null||value===undefined)
    value="Unavailable";

   else if(typeof value==="number")
    value=value.toFixed(2);

   else if(typeof value==="boolean")
    value=value?"ON":"OFF";

   const card=document.createElement("div");

   card.className="card";

   const title=document.createElement("div");

   title.className="label";
   title.textContent=label;

   const reading=document.createElement("div");

   reading.className="value";
   reading.textContent=value+" "+unit;

   if(value==="DANGER")
    reading.style.color="#ef4444";

   if(value==="WARNING")
    reading.style.color="#eab308";

   if(value==="NORMAL")
    reading.style.color="#22c55e";

   card.append(title,reading);

   container.append(card);

  });

  append("power",d.power_w);
  append("battery",d.battery_voltage);
  append("temp",d.temperature_c);
  append("light",d.light_lux);
  append("current",d.current_ma);
  append("voltage",d.voltage_v);

 }catch(error){

  document.getElementById(
   "connection"
  ).textContent=
   "OFFLINE / ESP32 SLEEPING";

  Object.keys(traces).forEach(
   id=>append(id,null)
  );

 }finally{

  setTimeout(update,2000);
 }
}

update();

</script>

</body>
</html>

)HTML";

// =========================================================
// 46. WEB SERVER AND CSV EXPORT
// =========================================================

void markDashboard() {
  dashboardRequests++;

  dashboardSeen = true;

  lastDashboard = millis();
}

void sendLiveJSON() {

  markDashboard();

  server.sendHeader(
    "Access-Control-Allow-Origin",
    "*"
  );

  server.sendHeader(
    "Cache-Control",
    "no-store"
  );

  server.send(
    200,
    "application/json",
    buildJSON()
  );
}

void setupDashboard() {

  server.on("/", HTTP_GET, []() {

    markDashboard();

    server.send_P(
      200,
      "text/html",
      DASHBOARD_HTML
    );
  });

  server.on(
    "/api",
    HTTP_GET,
    sendLiveJSON
  );

  server.on(
    "/api/data",
    HTTP_GET,
    sendLiveJSON
  );

  server.on(
    "/api/diagnostics",
    HTTP_GET,
    sendLiveJSON
  );

  server.on("/api/faults", HTTP_GET, []() {

    markDashboard();

    String json = "[";

    for (uint8_t i = 0; i < FAULT_COUNT; i++) {

      if (!(activeFaults & (1UL << i)))
        continue;

      if (json.length() > 1)
        json += ",";

      json += "\"";
      json += faultNames[i];
      json += "\"";
    }

    json += "]";

    server.send(
      200,
      "application/json",
      json
    );
  });

  server.on("/history.csv", HTTP_GET, []() {

    markDashboard();

    String csv =

      "uptime_s,temperature_c,battery_v,"
      "solar_v,current_ma,power_w,"
      "estimated_lux,energy_wh,fault_mask\n";

    for (uint16_t i = 0;
         i < historyCount;
         i++) {

      uint16_t index =

        (historyHead + HISTORY_SIZE -
         historyCount + i) % HISTORY_SIZE;

      HistoryRecord &r = history[index];

      csv += String(r.time) + ",";
      csv += number(r.temperature) + ",";
      csv += number(r.battery,3) + ",";
      csv += number(r.voltage,3) + ",";
      csv += number(r.current) + ",";
      csv += number(r.power,4) + ",";
      csv += number(r.lux) + ",";
      csv += number(r.energy,6) + ",";
      csv += String(r.faults) + "\n";
    }

    server.sendHeader(

      "Content-Disposition",

      "attachment; filename=solar_history.csv"
    );

    server.send(200,"text/csv",csv);
  });

  server.on("/fault-history.csv", HTTP_GET, []() {

    markDashboard();

    String csv =

      "uptime_s,event,state,"
      "temperature_c,battery_v\n";

    for (uint16_t i = 0;
         i < faultCount;
         i++) {

      uint16_t index =

        (faultHead + FAULT_HISTORY_SIZE -
         faultCount + i) % FAULT_HISTORY_SIZE;

      FaultRecord &r = faultHistory[index];

      csv += String(r.time) + ",";
      csv += faultNames[r.id];
      csv += ",";

      csv += r.recovered ?
        "RECOVERED," : "ACTIVE,";

      csv += number(r.temperature) + ",";
      csv += number(r.battery,3) + "\n";
    }

    server.sendHeader(

      "Content-Disposition",

      "attachment; filename=fault_history.csv"
    );

    server.send(200,"text/csv",csv);
  });

  server.on("/health", HTTP_GET, []() {
    markDashboard();
    server.sendHeader("Cache-Control", "no-store");
    String health = "{\"status\":\"" + systemStatus() + "\",\"sensor_health\":" + jsonNumber(sensorHealth) + ",\"fault_mask\":" + String(activeFaults) + "}";
    server.send(200, "application/json", health);
  });
  server.onNotFound([]() {
    server.send(404, "text/plain", "Not found. Open / for dashboard or /health for diagnostics.");
  });
  server.begin();

  dashboardStarted = true;
}

// =========================================================
// 47. AUTOMATIC WIFI RECONNECTION
// =========================================================

void serviceWiFi() {

  unsigned long now = millis();

  bool connected = wifiConnected();

  if (connected) {

    lastWiFiGood = now;

    wifiFault = false;

    if (!previousWiFi) {

      wifiConnections++;
      wifiConnectedSince = now;

      Serial.println("WIFI CONNECTED");



      Serial.println(
        "n8n URL: " + webhookURL()
      );

      if (!dashboardStarted)
        setupDashboard();

      queueAlert(
        "system_online",
        "INFO",
        false
      );
    }

    if (dashboardStarted)
      server.handleClient();
  }

  else {

    wifiFault =

      now - lastWiFiGood >= WIFI_RETRY_MS;

    if (now - lastWiFiRetry >= WIFI_RETRY_MS) {

      lastWiFiRetry = now;

      WiFi.reconnect();


    }
  }

  if (!connected && previousWiFi) {
    wifiDisconnects++;
    unsigned long duration = now - wifiConnectedSince;
    if (duration > longestWiFiSession) longestWiFiSession = duration;
  }
  previousWiFi = connected;
}

// =========================================================
// 48. OLED DISPLAY HELPERS
// =========================================================

void rowText(int y, String text) {

  display.setTextSize(1);

  display.setCursor(0,y);

  if (text.length() > 21)
    text = text.substring(0,21);

  display.print(text);
}

void heading(String title) {

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);

  rowText(0,title);

  display.drawFastHLine(
    0,10,128,SSD1306_WHITE
  );
}

// Default third argument is included directly.
// No separate correction is required.

void dataRow(
  uint8_t index,
  String label,
  String value = ""
) {

  rowText(
    13 + index * 10,
    label + value
  );
}

void nextScreen() {

  screenIndex =

    (screenIndex + 1) % TOTAL_SCREENS;

  lastScreen = millis();
}

void previousScreen() {

  screenIndex =

    (screenIndex + TOTAL_SCREENS - 1) %
    TOTAL_SCREENS;

  lastScreen = millis();
}

// =========================================================
// 49. ALL 15 OLED DISPLAY SCREENS
// =========================================================

void renderScreen() {
  if (!oledOK) return;
  switch (screenIndex) {
    case 0:
      heading("01/15 LIVE MONITOR");
      dataRow(0,"T:",number(temperature,1)+"C B:"+number(batteryVoltage,2)+"V");
      dataRow(1,"Solar: ",number(solarVoltage,2)+"V");
      dataRow(2,"Current: ",number(solarCurrent,1)+"mA");
      dataRow(3,"Power: ",number(solarPower/1000,3)+"W");
      dataRow(4,wifiConnected()?WiFi.localIP().toString():systemStatus());
      break;
    case 1:
      heading("02/15 BATTERY");
      dataRow(0,"Voltage: ",number(batteryVoltage,3)+"V");
      dataRow(1,"SOC est: ",number(batteryPercentage,1)+"%");
      dataRow(2,"mAh est: ",number(remainingCapacity(),0));
      dataRow(3,batteryStatus());
      display.drawRect(0,54,126,9,SSD1306_WHITE);
      if (batteryOK && isfinite(batteryPercentage)) display.fillRect(2,56,(int)(122*constrain(batteryPercentage,0.0f,100.0f)/100),5,SSD1306_WHITE);
      break;
    case 2:
      heading("03/15 SOLAR INPUT");
      dataRow(0,"Input: ",number(solarVoltage,3)+"V");
      dataRow(1,"Bus: ",number(busVoltage,3)+"V");
      dataRow(2,"Shunt: ",number(shuntVoltage,2)+"mV");
      dataRow(3,"Current: ",number(solarCurrent,1)+"mA");
      dataRow(4,solarStatus());
      break;
    case 3:
      heading("04/15 TEMPERATURE");
      dataRow(0,"Now: ",number(temperature,2)+"C");
      dataRow(1,"Min: ",number(tempStats.minimum));
      dataRow(2,"Max: ",number(tempStats.maximum));
      dataRow(3,"Avg: ",number(tempStats.average()));
      dataRow(4,"C/min: ",number(temperatureRate,2));
      break;
    case 4:
      heading("05/15 LIGHT MONITOR");
      dataRow(0,"Lux est: ",number(lightLux,1));
      dataRow(1,"W/m2 est: ",number(irradiance,1));
      dataRow(2,"LDR V: ",number(ldrVoltage,3));
      dataRow(3,"Ohms: ",number(ldrResistance,0));
      dataRow(4,ldrOK?(nightMode?"NIGHT":"DAY"):"ERROR");
      break;
    case 5:
      heading("06/15 ENERGY");
      dataRow(0,"Session Wh: ",String(sessionEnergyWh,4));
      dataRow(1,"Total Wh: ",String(totalEnergyWh,4));
      dataRow(2,"Peak W: ",number(peakPowerW,3));
      dataRow(3,"Daily est: ",number(estimatedDailyEnergy,2));
      dataRow(4,"Awake readings only");
      break;
    case 6:
      heading("07/15 BATTERY ANALYSIS");
      dataRow(0,"V/min: ",number(batteryRate,3));
      dataRow(1,"Wh est: ",number(remainingBatteryEnergy(),2));
      dataRow(2,"Rapid drop: ",onOff(rapidBatteryDrop));
      dataRow(3,"Drop events: ",String(batteryDropEvents));
      dataRow(4,batteryStatus());
      break;
    case 7:
      heading("08/15 SOLAR PERFORMANCE");
      dataRow(0,"Now W: ",number(solarPower/1000,3));
      dataRow(1,"Avg W: ",number(powerStats.average(),3));
      dataRow(2,"Peak W: ",number(peakPowerW,3));
      dataRow(3,"W/min: ",number(powerRate,3));
      dataRow(4,maintenanceAdvisory?"CHECK PANEL / LOAD":"NO ADVISORY");
      break;
    case 8:
      heading("09/15 SENSOR HEALTH");
      dataRow(0,"INA219: ",okError(powerOK));
      dataRow(1,"DS18B20: ",okError(temperatureOK));
      dataRow(2,"Battery: ",okError(batteryOK));
      dataRow(3,"LDR: ",okError(ldrOK));
      dataRow(4,"Health: ",number(sensorHealth,0)+"%");
      break;
    case 9:
      heading("10/15 WARNINGS");
      dataRow(0,systemStatus());
      dataRow(1,"Active: ",String(__builtin_popcount(activeFaults)));
      dataRow(2,"Danger events: ",String(dangerEvents));
      dataRow(3,"Cleared: ",String(recoveryEvents));
      dataRow(4,recommendation);
      break;
    case 10:
      heading("11/15 ALARM");
      dataRow(0,buzzerMode());
      dataRow(1,"Remaining: ",String(buzzerRemaining())+"s");
      dataRow(2,"Cycles: ",String(alarmCycles));
      dataRow(3,"Muted: ",String(alarmAcknowledgements));
      dataRow(4,"SW2: Silence");
      break;
    case 11:
      heading("12/15 POWER SAVE");
      dataRow(0,"Auto sleep: ",onOff(autoSleepEnabled));
      dataRow(1,"Sleep in: ",idleTracking?String(remainingTime(idleStarted,AUTO_SLEEP_TIME))+"s":"WAITING");
      dataRow(2,"Wake total: ",String(wakeCount));
      dataRow(3,"Timer/Button: ",String(timerWakeCount)+"/"+String(buttonWakeCount));
      dataRow(4,"SW1: Sleep; wake 30s");
      break;
    case 12:
      heading("13/15 NETWORK");
      dataRow(0,wifiQuality());
      dataRow(1,wifiConnected()?WiFi.localIP().toString():"NO IP");
      dataRow(2,"RSSI: ",wifiConnected()?String(WiFi.RSSI())+" dBm":"--");
      dataRow(3,"Web: ",dashboardActive()?"ACTIVE":"INACTIVE");
      dataRow(4,"Link up/down: ",String(wifiConnections)+"/"+String(wifiDisconnects));
      break;
    case 13:
      heading("14/15 N8N ALERTS");
      dataRow(0,n8nStatus);
      dataRow(1,"Accepted: ",String(alertsAccepted));
      dataRow(2,"Failed: ",String(alertsFailed));
      dataRow(3,"Pending: ",String(alertCount));
      dataRow(4,"HTTP: ",String(lastHTTPCode));
      break;
    case 14:
      heading("15/15 DIAGNOSTICS");
      dataRow(0,"Uptime: ",uptime());
      dataRow(1,"Heap: ",String(ESP.getFreeHeap()));
      dataRow(2,"Samples: ",String(sampleCount));
      dataRow(3,"Recovered: ",String(sensorRecoveries));
      dataRow(4,"Web req: ",String(dashboardRequests));
      break;
  }
  display.display();
}

// =========================================================
// 50. OLED WARNING AND DISPLAY MANAGEMENT
// =========================================================

void serviceDisplay() {

  if (!oledOK) return;

  unsigned long now = millis();

  bool dim =

    ldrOK &&
    nightMode &&
    !activeFaults &&
    !sleepPending;

  if (dim != oledDimmed) {

    oledDimmed = dim;

    display.dim(dim);
  }

  if (now - lastDisplay < DISPLAY_INTERVAL)
    return;

  lastDisplay = now;

  if (sleepPending) {

    heading("DEEP SLEEP REQUEST");

    dataRow(0,"Remaining: ",String(
      remainingTime(
        sleepRequested,
        SLEEP_COUNTDOWN
      )
    )+"s");

    dataRow(2,"SW2: Cancel");

    dataRow(3,"Timer wake: 30s");

    dataRow(4,"SW2: Manual wake");

    display.display();

    return;
  }

  if (alarmDisplayOverride &&
      audibleFaults() &&
      buzzerState) {

    // Alternate warning and live sensor display
    // every five seconds while the buzzer sounds.

    if (((now - alarmDisplayStarted)/5000)%2 == 0) {

      heading(
        criticalAlarm() ?
        "CRITICAL WARNING":"SYSTEM WARNING"
      );

      uint8_t line = 0;

      for (uint8_t i = 0;
           i < FAULT_COUNT && line < 3;
           i++) {

        if (audibleFaults() & (1UL << i)) {

          dataRow(line++,faultTitles[i]);
        }
      }

      dataRow(3,"Buzzer: ",String(
        buzzerRemaining()
      )+"s");

      dataRow(4,"SW2: Silence");

      display.display();

      return;
    }

    uint8_t savedScreen = screenIndex;

    screenIndex = 0;

    renderScreen();

    screenIndex = savedScreen;

    return;
  }

  if (autoRotate &&
      now - lastScreen >= SCREEN_INTERVAL) {

    nextScreen();
  }

  renderScreen();
}

// =========================================================
// 51. PERSISTENT ENERGY STORAGE
// =========================================================

void saveEnergy() {

  if (!storageOK) return;

  double savedEnergy = preferences.getDouble("energy", -1.0);
  float savedPeak = preferences.getFloat("peak", -1.0f);
  if (savedEnergy < 0 || fabs(totalEnergyWh - savedEnergy) >= 0.0001)
    preferences.putDouble("energy", totalEnergyWh);
  if (savedPeak < 0 || fabsf(peakPowerW - savedPeak) >= 0.0001f)
    preferences.putFloat("peak", peakPowerW);

  lastStorage = millis();
}

void serviceStorage() {

  if (millis() - lastStorage >=
      STORAGE_INTERVAL) {

    saveEnergy();
  }
}

// =========================================================
// 52. DEEP SLEEP SAFETY CONDITIONS
// =========================================================

String sleepBlockReason() {

  if (!temperatureReady)
    return "SENSORS STARTING";

  if (!temperatureOK ||
      !batteryOK ||
      !powerOK ||
      !ldrOK) {

    return "SENSOR ERROR";
  }

  if (activeFaults)
    return "ACTIVE FAULT";

  if (solarAvailable)
    return "SOLAR INPUT ACTIVE";

  if (workerBusy || alertCount)
    return "ALERTS PENDING";

  if (selfTestActive)
    return "SELF TEST ACTIVE";

  return "";
}

void requestSleep(bool automatic) {

  String reason = sleepBlockReason();

  if (reason.length()) {

    Serial.println("SLEEP BLOCKED: "+reason);

    return;
  }

  sleepPending = true;

  automaticSleepRequest = automatic;

  sleepRequested = millis();

  Serial.println("DEEP SLEEP REQUESTED");
}

void cancelSleep() {

  sleepPending = false;

  automaticSleepRequest = false;

  idleTracking = false;

  Serial.println("DEEP SLEEP CANCELLED");
}

// =========================================================
// 53. DEEP SLEEP AND WAKE-UP CONFIGURATION
// =========================================================

void enterDeepSleep() {

  String reason = sleepBlockReason();

  if (reason.length()) {

    Serial.println("SLEEP BLOCKED: "+reason);

    cancelSleep();

    return;
  }

  if (digitalRead(WAKE_BUTTON) == LOW ||
      digitalRead(SLEEP_BUTTON) == LOW) {

    cancelSleep();

    return;
  }

  esp_err_t timerResult =

    esp_sleep_enable_timer_wakeup(

      (uint64_t)WAKE_SECONDS *
      1000000ULL
    );

  esp_err_t buttonResult =

    esp_sleep_enable_ext0_wakeup(

      GPIO_NUM_15,
      0
    );

  if (timerResult != ESP_OK ||
      buttonResult != ESP_OK) {

    Serial.println("WAKE CONFIGURATION ERROR");

    cancelSleep();

    return;
  }

  rtc_gpio_pullup_en(GPIO_NUM_15);

  rtc_gpio_pulldown_dis(GPIO_NUM_15);

  setBuzzer(false);

  setLEDs(false,false,false);

  sleepEntries++;

  awakeSeconds += millis()/1000;

  // RTC memory retains energy across deep sleep.
  // Periodic flash saves limit unnecessary writes.

  if (millis() - lastStorage >= STORAGE_INTERVAL)
    saveEnergy();

  if (oledOK) {

    heading("DEEP SLEEP ACTIVE");

    dataRow(0,"Power saving mode");

    dataRow(2,"Timer wake: 30s");

    dataRow(3,"SW2: Wake up");

    display.display();

    delay(300);

    display.ssd1306_command(
      SSD1306_DISPLAYOFF
    );
  }

  Serial.println("ENTERING DEEP SLEEP");

  Serial.flush();

  WiFi.disconnect(false);

  WiFi.mode(WIFI_OFF);

  esp_deep_sleep_start();
}

// =========================================================
// 54. AUTOMATIC DEEP SLEEP MANAGEMENT
// =========================================================

void serviceAutoSleep() {

  bool eligible =

    autoSleepEnabled &&
    !sleepPending &&
    !dashboardActive() &&
    autoRotate &&
    sleepBlockReason().length() == 0 &&
    digitalRead(SLEEP_BUTTON) == HIGH &&
    digitalRead(WAKE_BUTTON) == HIGH;

  if (!eligible) {

    idleTracking = false;

    return;
  }

  if (!idleTracking) {

    idleTracking = true;

    idleStarted = millis();
  }

  if (millis() - idleStarted >= AUTO_SLEEP_TIME) {

    idleTracking = false;

    requestSleep(true);
  }
}

void serviceSleepRequest() {

  if (!sleepPending) return;

  if (sleepBlockReason().length()) {

    cancelSleep();

    return;
  }

  // Cancel automatic sleep if a dashboard
  // becomes active during the countdown.

  if (automaticSleepRequest &&
      (dashboardActive() || digitalRead(WAKE_BUTTON) == LOW || digitalRead(SLEEP_BUTTON) == LOW)) {

    cancelSleep();

    return;
  }

  if (millis() - sleepRequested >= SLEEP_COUNTDOWN) {

    enterDeepSleep();
  }
}

// =========================================================
// 55. WAKE-UP DIAGNOSTICS
// =========================================================

void checkWakeReason() {

  esp_sleep_wakeup_cause_t reason =

    esp_sleep_get_wakeup_cause();

  if (reason == ESP_SLEEP_WAKEUP_TIMER) {

    wakeCount++;
    timerWakeCount++;

    timerSleepSeconds += WAKE_SECONDS;

    wakeReason = "TIMER";
  }

  else if (reason == ESP_SLEEP_WAKEUP_EXT0) {

    wakeCount++;
    buttonWakeCount++;

    wakeReason = "BUTTON";
  }

  else {

    wakeReason = "RESET / POWER";
  }

  rtc_gpio_deinit(GPIO_NUM_15);

  Serial.println("WAKE REASON: "+wakeReason);
}

// =========================================================
// 56. MULTIFUNCTION BUTTONS
// =========================================================

void serviceButtons() {

  sw1.update();
  sw2.update();

  if (sw1.pressed) {

    idleTracking = false;

    if (sleepPending)
      cancelSleep();

    else
      requestSleep(false);
  }

  if (sw2.pressed) {

    idleTracking = false;

    if (sleepPending) {

      cancelSleep();

      sw2.handled = true;
      tapCount = 0;
    }

    else if (audibleFaults() && buzzerState) {

      silenceAlarm();

      sw2.handled = true;
      tapCount = 0;
    }
  }

  if (sw2.stable == LOW &&
      !sw2.handled &&
      millis() - sw2.pressedAt >= 1200) {

    sw2.handled = true;

    tapCount = 0;

    autoRotate = !autoRotate;

    Serial.println(
      "AUTO ROTATION: "+onOff(autoRotate)
    );
  }

  if (sw2.released && !sw2.handled) {

    tapCount++;

    lastTap = millis();
  }

  if (tapCount &&
      sw2.stable == HIGH &&
      millis() - lastTap >= 350) {

    if (tapCount == 1) {

      nextScreen();
    }

    else if (tapCount == 2) {

      previousScreen();
    }

    else {

      screenIndex = 0;

      lastScreen = millis();
    }

    tapCount = 0;
  }
}

// =========================================================
// 57. HARDWARE SELF TEST
// =========================================================

void startSelfTest() {

  if (activeFaults) {

    Serial.println(
      "SELF TEST BLOCKED: ACTIVE FAULT"
    );

    return;
  }

  selfTestActive = true;

  selfTestStep = 0;

  selfTestStarted = millis();

  setLEDs(true,false,false);

  setBuzzer(false);

  Serial.println("HARDWARE SELF TEST STARTED");
}

void serviceSelfTest() {

  if (!selfTestActive) return;

  if (activeFaults) {

    selfTestActive = false;

    return;
  }

  if (millis() - selfTestStarted < 500)
    return;

  selfTestStarted = millis();

  selfTestStep++;

  switch (selfTestStep) {

    case 1:

      setLEDs(false,true,false);
      break;

    case 2:

      setLEDs(false,false,true);
      break;

    case 3:

      setLEDs(false,false,false);
      setBuzzer(true);
      break;

    default:

      setBuzzer(false);

      selfTestActive = false;

      Serial.println("SELF TEST COMPLETE");

      break;
  }
}

// =========================================================
// 58. SERIAL MONITOR LIVE READINGS
// =========================================================

void printReadings() {

  Serial.println();

  Serial.println(
    "=================================="
  );

  Serial.println(
    " SMART SOLAR MONITOR - LIVE DATA"
  );

  Serial.println(
    "=================================="
  );

  Serial.println(
    "Temperature: "+
    number(temperature,2)+" C"
  );

  Serial.println(
    "Battery voltage: "+
    number(batteryVoltage,3)+" V"
  );

  Serial.println(
    "Battery estimate: "+
    number(batteryPercentage,1)+" %"
  );

  Serial.println(
    "Solar voltage: "+
    number(solarVoltage,3)+" V"
  );

  Serial.println(
    "Solar current: "+
    number(solarCurrent,2)+" mA"
  );

  Serial.println(
    "Solar power: "+
    number(solarPower/1000,4)+" W"
  );

  Serial.println(
    "Light estimate: "+
    number(lightLux,1)+" lux"
  );

  Serial.println(
    "Irradiance estimate: "+
    number(irradiance,1)+" W/m2"
  );

  Serial.println(
    "Total energy: "+
    String(totalEnergyWh,6)+" Wh"
  );

  Serial.println(
    "Sensor health: "+
    number(sensorHealth,0)+" %"
  );

  Serial.println(
    "System status: "+systemStatus()
  );

  Serial.println(
    "Buzzer: "+onOff(buzzerState)
  );

  Serial.println(
    "Buzzer timer: "+
    String(buzzerRemaining())+" s"
  );

  Serial.println(
    "WiFi: "+wifiQuality()
  );

  Serial.println(
    "n8n: "+n8nStatus
  );

  Serial.println(
    "Recommendation: "+recommendation
  );
}

// =========================================================
// 59. ACTIVE FAULT REPORT
// =========================================================

void printFaults() {

  Serial.println("\n===== ACTIVE FAULTS =====");

  if (!activeFaults) {

    Serial.println("NO ACTIVE FAULTS");

    return;
  }

  for (uint8_t i = 0; i < FAULT_COUNT; i++) {

    if (activeFaults & (1UL << i)) {

      Serial.print(faultTitles[i]);

      Serial.print(" | Duration: ");

      Serial.print(
        (millis()-faultStarted[i])/1000
      );

      Serial.println(" seconds");
    }
  }
}

// =========================================================
// 60. FAULT HISTORY REPORT
// =========================================================

void printFaultHistory() {

  Serial.println("\n===== FAULT HISTORY =====");

  for (uint16_t i = 0;
       i < faultCount;
       i++) {

    uint16_t index =

      (faultHead + FAULT_HISTORY_SIZE -
       faultCount + i) % FAULT_HISTORY_SIZE;

    FaultRecord &r = faultHistory[index];

    Serial.print(r.time);
    Serial.print("s | ");

    Serial.print(faultTitles[r.id]);

    Serial.print(" | ");

    Serial.print(

      r.recovered ? "RECOVERED":"ACTIVE"
    );

    Serial.print(" | Temp: ");

    Serial.print(number(r.temperature));

    Serial.print(" | Battery: ");

    Serial.println(number(r.battery));
  }
}

// =========================================================
// 61. ADVANCED ENGINEERING REPORT
// =========================================================

void printEngineeringReport() {

  printReadings();

  Serial.println(
    "\n===== ENGINEERING STATISTICS ====="
  );

  Serial.println(
    "Temperature minimum: "+
    number(tempStats.minimum)
  );

  Serial.println(
    "Temperature maximum: "+
    number(tempStats.maximum)
  );

  Serial.println(
    "Temperature average: "+
    number(tempStats.average())
  );

  Serial.println(
    "Battery minimum: "+
    number(batteryStats.minimum,3)
  );

  Serial.println(
    "Battery maximum: "+
    number(batteryStats.maximum,3)
  );

  Serial.println(
    "Battery trend V/min: "+
    number(batteryRate,4)
  );

  Serial.println(
    "Temperature trend C/min: "+
    number(temperatureRate,3)
  );

  Serial.println(
    "Power trend W/min: "+
    number(powerRate,4)
  );

  Serial.println(
    "Light trend lux/min: "+
    number(lightRate,2)
  );

  Serial.println(
    "Peak solar power W: "+
    number(peakPowerW,3)
  );

  Serial.println(
    "Estimated daily energy Wh: "+
    number(estimatedDailyEnergy,3)
  );

  Serial.println(
    "Rapid heating events: "+
    String(heatingEvents)
  );

  Serial.println(
    "Battery drop events: "+
    String(batteryDropEvents)
  );

  Serial.println(
    "Maintenance events: "+
    String(maintenanceEvents)
  );

  Serial.println(
    "Warning events: "+
    String(warningEvents)
  );

  Serial.println(
    "Danger events: "+
    String(dangerEvents)
  );

  Serial.println(
    "Recovery events: "+
    String(recoveryEvents)
  );

  Serial.println(
    "Sensor recoveries: "+
    String(sensorRecoveries)
  );

  Serial.println(
    "Alarm cycles: "+
    String(alarmCycles)
  );

  Serial.println(
    "Alarm acknowledgements: "+
    String(alarmAcknowledgements)
  );

  Serial.println(
    "Automatic sleep: "+
    onOff(autoSleepEnabled)
  );

  Serial.println(
    "Sleep entries: "+
    String(sleepEntries)
  );

  Serial.println(
    "Timer wakes: "+
    String(timerWakeCount)
  );

  Serial.println(
    "Button wakes: "+
    String(buttonWakeCount)
  );

  Serial.println(
    "Estimated timer sleep seconds: "+
    String((double)timerSleepSeconds,0)
  );

  Serial.println(
    "Total awake seconds: "+
    String(
      (double)awakeSeconds +
      millis()/1000.0,0
    )
  );

  Serial.println(
    "WiFi connections: "+
    String(wifiConnections)
  );

  Serial.println(
    "Alerts accepted: "+
    String(alertsAccepted)
  );

  Serial.println(
    "Alerts failed: "+
    String(alertsFailed)
  );

  Serial.println(
    "Alerts dropped: "+
    String(alertsDropped)
  );

  Serial.println(
    "Free heap: "+
    String(ESP.getFreeHeap())
  );

  Serial.println(
    "Minimum heap: "+
    String(minimumHeap)
  );

  Serial.println(
    "Maximum loop us: "+
    String(maxLoopUS)
  );

  Serial.println(
    "Maximum sample us: "+
    String(maxSampleUS)
  );

  Serial.println(
    "Uptime: "+uptime()
  );

  String reason = sleepBlockReason();

  Serial.println(

    reason.length() ?

    "Sleep blocked: "+reason :

    "Sleep available"
  );

  Serial.println(
    "=================================="
  );
}

// =========================================================
// 62. SERIAL COMMAND MENU
// =========================================================

void printMenu() {

  Serial.println("\n===== COMMAND MENU =====");

  Serial.println("H - Help");
  Serial.println("P - Live readings");
  Serial.println("E - Engineering report");
  Serial.println("X - JSON diagnostics");

  Serial.println("I - I2C scanner");

  Serial.println("F - Active faults");
  Serial.println("G - Fault history");

  Serial.println("M - Silence buzzer");

  Serial.println("D - Request deep sleep");
  Serial.println("C - Cancel deep sleep");
  Serial.println("B - Sleep block reason");
  Serial.println("O - Toggle auto sleep");

  Serial.println("T - Hardware self test");

  Serial.println("N - Next OLED page");
  Serial.println("V - Previous OLED page");
  Serial.println("Z - Live OLED page");
  Serial.println("A - Toggle OLED rotation");

  Serial.println("S - Save energy data");

  Serial.println("J - Test n8n email request");

  Serial.println("================================");
}

// =========================================================
// 63. SERIAL COMMAND PROCESSING
// =========================================================

void serviceSerial() {

  if (!Serial.available()) return;

  char command = toupper(Serial.read());

  switch (command) {

    case 'H':

      printMenu();
      break;

    case 'P':

      printReadings();
      break;

    case 'E':

      printEngineeringReport();
      break;

    case 'X':

      Serial.println(buildJSON());
      break;

    case 'I':

      scanI2C();
      break;

    case 'F':

      printFaults();
      break;

    case 'G':

      printFaultHistory();
      break;

    case 'M':

      silenceAlarm();
      break;

    case 'D':

      requestSleep(false);
      break;

    case 'C':

      cancelSleep();
      break;

    case 'B': {

      String reason = sleepBlockReason();

      Serial.println(

        reason.length() ?

        "SLEEP BLOCKED: "+reason :

        "SLEEP AVAILABLE"
      );

      break;
    }

    case 'O':

      autoSleepEnabled = !autoSleepEnabled;

      idleTracking = false;

      if (!autoSleepEnabled &&
          automaticSleepRequest) {

        cancelSleep();
      }

      Serial.println(
        "AUTO SLEEP: "+onOff(autoSleepEnabled)
      );

      break;

    case 'T':

      startSelfTest();
      break;

    case 'N':

      nextScreen();
      break;

    case 'V':

      previousScreen();
      break;

    case 'Z':

      screenIndex = 0;
      lastScreen = millis();
      break;

    case 'A':

      autoRotate = !autoRotate;

      Serial.println(
        "AUTO ROTATION: "+onOff(autoRotate)
      );

      break;

    case 'S':

      saveEnergy();

      Serial.println("ENERGY SAVE REQUESTED");

      break;

    case 'J':

      queueAlert(
        "manual_test_notification",
        "INFO",
        false
      );

      Serial.println("N8N TEST QUEUED");

      break;
  }
}

// =========================================================
// 64. SYSTEM SETUP
// =========================================================

void startupPage(const char* stage, const String& detail, uint8_t progress) {
  if (!oledOK) return;
  heading("SMART SOLAR MONITOR");
  dataRow(0,"Initializing...");
  dataRow(1,stage);
  dataRow(2,detail);
  display.drawRect(0,52,126,10,SSD1306_WHITE);
  display.fillRect(2,54,122*progress/100,6,SSD1306_WHITE);
  display.display();
}

void serviceIPAddress() {
  static unsigned long last = 0;
  static bool connected = false;
  static IPAddress old(0,0,0,0);
  if (!wifiConnected()) { connected=false; return; }
  IPAddress ip=WiFi.localIP();
  if (ip==IPAddress(0,0,0,0)) return;
  if (!connected || ip!=old || millis()-last>=5000) {
    connected=true; old=ip; last=millis();
    Serial.print("Dashboard IP: http://"); Serial.println(ip);
  }
}

void setup() {

  Serial.begin(115200);

  delay(200);

  Serial.println();

  Serial.println(
    "=================================="
  );

  Serial.println(
    " INTELLIGENT SOLAR ENERGY MONITOR"
  );

  Serial.println(
    " FINAL ADVANCED ENGINEERING EDITION"
  );

  Serial.println(
    "=================================="
  );

  // Output configuration

  pinMode(GREEN_LED,OUTPUT);
  pinMode(YELLOW_LED,OUTPUT);
  pinMode(RED_LED,OUTPUT);
  pinMode(BUZZER_PIN,OUTPUT);

  setLEDs(false,false,false);

  setBuzzer(false);

  // Restore retained data

  storageOK = preferences.begin(
    "solar-monitor",
    false
  );

  if (rtcSignature != 0x534F4C52 ||
      esp_sleep_get_wakeup_cause() ==
      ESP_SLEEP_WAKEUP_UNDEFINED) {

    rtcSignature = 0x534F4C52;

    wakeCount = 0;
    timerWakeCount = 0;
    buttonWakeCount = 0;

    sleepEntries = 0;
    alarmCycles = 0;
    alarmAcknowledgements = 0;

    timerSleepSeconds = 0;
    awakeSeconds = 0;

    autoSleepEnabled = true;

    totalEnergyWh = 0;
    peakPowerW = 0;

    if (storageOK) {

      totalEnergyWh = preferences.getDouble(
        "energy",0
      );

      peakPowerW = preferences.getFloat(
        "peak",0
      );
    }
  }

  checkWakeReason();

  // Push buttons

  sw1.begin();
  sw2.begin();

  // ADC configuration

  analogReadResolution(12);

  analogSetPinAttenuation(
    BATTERY_PIN,
    ADC_11db
  );

  analogSetPinAttenuation(
    LDR_PIN,
    ADC_11db
  );

  // I2C configuration

  Wire.begin(SDA_PIN,SCL_PIN);

  Wire.setClock(100000);

  Wire.setTimeOut(50);

  scanI2C();

  // OLED initialization

  initializeOLED();

  startupPage("POWER ON", "Initializing system", 10);
  delay(700);
  startupPage("HARDWARE CHECK", "Checking sensors", 20);
  delay(500);

  // INA219 initialization

  inaOK =

    i2cPresent(0x40) &&
    ina219.begin(&Wire);

  Serial.println(
    "INA219: "+okError(inaOK)
  );

  startupPage("SENSOR CHECK", String("INA219: ")+okError(inaOK), 45);
  delay(500);
  // DS18B20 initialization

  ds18b20.begin();

  ds18b20.setResolution(12);

  ds18b20.setWaitForConversion(false);

  startTemperature();

  startupPage("NETWORK SETUP", "Connecting WiFi", 70);
  delay(500);
  // WiFi configuration

  WiFi.mode(WIFI_STA);

  WiFi.setAutoReconnect(true);

  WiFi.begin(
    WIFI_SSID,
    WIFI_PASSWORD
  );

  lastWiFiGood = millis();

  lastWiFiRetry = millis();

  // n8n worker initialization

  initializeNotifications();

  // Initial measurements

  lastEnergyTime = millis();

  readMeasurements();

  lastSample = millis();

  lastScreen = millis();

  lastStorage = millis();

  lastHeartbeat = millis();

  updateFaults();

  updateRecommendation();

  serviceAlarm();

  observeFaults();

  startupPage("MONITOR STARTED", "WiFi may be pending", 100);
  delay(500);
  Serial.println("SYSTEM INITIALIZED");
}

// =========================================================
// 65. MAIN PROGRAM LOOP
// =========================================================

void loop() {

  unsigned long loopStarted = micros();

  // Temperature conversion and monitoring

  serviceTemperature();

  // Electrical sensor measurements



  if (millis() - lastSample >= SAMPLE_INTERVAL) {

    lastSample = millis();

    readMeasurements();


  }

  // Automatic sensor recovery

  serviceSensorRecovery();

  // WiFi and n8n

  serviceWiFi();

  serviceNotifications();

  serviceHeartbeat();

  // Advanced intelligent monitoring

  serviceIntelligence();

  serviceMaintenance();

  // Fault management

  updateFaults();

  updateRecommendation();

  serviceAlarm();

  observeFaults();

  // Sensor history and persistent storage

  serviceHistory();

  serviceStorage();

  // Button operation

  serviceButtons();

  // Automatic and manual deep sleep

  serviceAutoSleep();

  serviceSleepRequest();

  // OLED management

  serviceDisplay();

  // Hardware diagnostics

  serviceSelfTest();

  // Serial monitor commands

  serviceSerial();

  // Engineering performance statistics

  uint32_t heap = ESP.getFreeHeap();

  if (heap < minimumHeap)
    minimumHeap = heap;

  serviceIPAddress();

  delay(5);

  unsigned long elapsed = micros() - loopStarted;

  if (elapsed > maxLoopUS)
    maxLoopUS = elapsed;
}

// =========================================================
// END OF COMPLETE FINAL ADVANCED SOLAR MONITOR PROGRAM
// =========================================================
