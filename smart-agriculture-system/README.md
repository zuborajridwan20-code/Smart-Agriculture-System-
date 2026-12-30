<div align="center">

<img src="assets/project-banner.svg" alt="Smart Agriculture System" width="100%" />

# SMART AGRICULTURE SYSTEM

**Automated irrigation · Environmental sensing · Wi-Fi telemetry**

A practical Arduino-based agriculture project that monitors soil moisture and weather conditions, then controls a water pump automatically.

[System Overview](#system-overview) · [Hardware](#hardware) · [Setup](#getting-started) · [Documentation](#documentation)

</div>

---

## System Overview

The system reads soil moisture, rainfall, temperature, and humidity. Based on the soil-moisture threshold and rain detection, the Arduino Uno decides whether irrigation is needed and switches the water pump through a relay. An ESP-12F receives sensor information over serial communication for Wi-Fi telemetry.

### What it does

- Monitors soil moisture using an analog sensor.
- Detects rainfall with an FC-37 rain sensor.
- Measures temperature and humidity with a DHT11.
- Shows live readings and pump status on a 16×2 I2C LCD.
- Starts irrigation when the soil is dry and rain is not detected.
- Sends a JSON telemetry line to the ESP-12F.

## System Architecture

```text
  Soil Moisture ─┐
  Rain Sensor ───┤
  DHT11 ─────────┼──> Arduino Uno ───> Relay ───> 12V Water Pump
  16×2 LCD <─────┤         │
                 │         └── Serial JSON ───> ESP-12F ───> Wi-Fi
                 └───────────────────────────────────────────
```

## Hardware

| Component | Purpose |
|---|---|
| Arduino Uno | Main controller and irrigation logic |
| ESP-12F | Wi-Fi telemetry module |
| Soil moisture sensor | Measures soil moisture level |
| FC-37 rain sensor | Detects rainfall |
| DHT11 | Measures temperature and humidity |
| 16×2 I2C LCD | Displays readings and pump state |
| 5V relay module | Switches the pump circuit |
| 12V DC water pump | Supplies water to the plant |
| 5V / 12V adapters | Separate logic and pump power sources |

### Hardware reference

<div align="center">

<img src="diagrams/full_system_wiring_diagram.jpg" alt="Full system wiring diagram" width="88%" />

*Complete system wiring reference*

</div>

<details>
<summary><strong>More wiring and power references</strong></summary>

**Power arrangement**

<img src="diagrams/full_system_with_5v_adapter.jpg" alt="System with 5V adapter" width="88%" />

**ESP-12F breadboard power guide**

<img src="diagrams/esp12f_breadboard_power_guide.jpg" alt="ESP-12F breadboard power guide" width="88%" />

**Required hardware items**

<img src="hardware_images/esp12f_needed_items.jpg" alt="Required ESP-12F items" width="88%" />

</details>

## Getting Started

### 1. Prepare the hardware

Collect the components listed in [`docs/BOM.csv`](docs/BOM.csv). Connect the sensors, LCD, relay, and ESP-12F according to the [wiring guide](docs/WIRING_GUIDE.md).

### 2. Install Arduino libraries

Install these libraries from the Arduino IDE Library Manager:

- `LiquidCrystal_I2C`
- `DHT sensor library` (Adafruit)
- `Adafruit Unified Sensor` (if requested by the DHT library)

`Wire` and `SoftwareSerial` are included with the Arduino environment. The ESP-12F sketch also requires the ESP8266 board package and `ESP8266WiFi`.

### 3. Upload the Arduino Uno sketch

Open `code/arduino_uno_irrigation/arduino_uno_irrigation.ino`, select **Arduino Uno** and the correct port, then upload.

### 4. Configure the ESP-12F

Open `code/esp12f_telemetry/esp12f_telemetry.ino`. Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with your Wi-Fi credentials, select the correct ESP8266 board and port, then upload.

### 5. Test the system

Power the logic and pump circuits using the wiring guide. Test the sensors and relay with the pump safely disconnected first. Check the LCD and Serial Monitor before connecting the water pump.

## Pin Configuration

| Device | Arduino Uno pin |
|---|---|
| Soil moisture sensor AO | A0 |
| FC-37 rain sensor AO | A1 |
| DHT11 data | D2 |
| Relay input | D7 |
| LCD SDA / SCL | A4 / A5 |
| ESP-12F serial return / receive | D11 / D10 |

The Uno D10-to-ESP-12F RX connection uses a 1kΩ / 2kΩ voltage divider as documented in the wiring guide. The ESP-12F sketch uses software-serial pins D6 (RX) and D5 (TX).

## Irrigation Logic

The current sketch uses a moisture threshold of **40%**. The pump is switched on only when the soil moisture reading is below that threshold and rain is not detected.

```cpp
bool pumpOn = (!isRaining && moisturePct < MOISTURE_THRESHOLD);
```

Sensor calibration may be required for different soil types and sensor modules. See [`docs/CALIBRATION_AND_TESTING.md`](docs/CALIBRATION_AND_TESTING.md).

## Telemetry Format

The Arduino Uno sends one JSON-formatted line every five seconds. Example:

```json
{"temp":28,"hum":65,"moisture":42,"rain":0,"pump":0}
```

| Field | Meaning |
|---|---|
| `temp` | Temperature in °C |
| `hum` | Relative humidity in % |
| `moisture` | Estimated soil moisture in % |
| `rain` | `1` when rain is detected, otherwise `0` |
| `pump` | `1` when the pump is on, otherwise `0` |

The ESP-12F sketch currently reads and prints incoming telemetry to its serial output. A cloud dashboard or remote data service is not included in this repository.

## Repository Structure

```text
smart-agriculture-system/
├── assets/
│   └── project-banner.svg
├── code/
│   ├── arduino_uno_irrigation/
│   │   └── arduino_uno_irrigation.ino
│   └── esp12f_telemetry/
│       └── esp12f_telemetry.ino
├── diagrams/
│   ├── esp12f_breadboard_power_guide.jpg
│   ├── full_system_wiring_diagram.jpg
│   └── full_system_with_5v_adapter.jpg
├── docs/
│   ├── BOM.csv
│   ├── CALIBRATION_AND_TESTING.md
│   └── WIRING_GUIDE.md
├── hardware_images/
│   └── esp12f_needed_items.jpg
├── .gitignore
├── LICENSE
└── README.md
```

## Documentation

- [Wiring Guide](docs/WIRING_GUIDE.md) — pin connections and power arrangement.
- [Bill of Materials](docs/BOM.csv) — component list and quantities.
- [Calibration & Testing](docs/CALIBRATION_AND_TESTING.md) — sensor setup and safe test procedure.

## Safety Notes

- Keep water away from exposed electronics and power adapters.
- Use a suitable relay and power supply rated for the pump's voltage and current.
- Keep the pump's 12V supply wiring separate from the low-voltage sensor signal wiring.
- Confirm the relay's active-HIGH or active-LOW behavior before operating the pump.
- Do not power the pump from the Arduino 5V pin.
- Verify the common-ground arrangement and voltage-divider wiring before powering the ESP-12F.

## Project Status

This repository contains the Arduino control sketch, ESP-12F serial telemetry sketch, wiring references, and component list. Hardware behavior depends on correct wiring, sensor calibration, and the relay module used.

---

<div align="center">

**SMART AGRICULTURE SYSTEM**  
*Smarter irrigation through simple embedded technology.*

</div>
