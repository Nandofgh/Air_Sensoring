# Air_Sensoring — IIoT Moist Air Thermodynamic Monitoring System

![Platform](https://img.shields.io/badge/Platform-ESP32-blue.svg)
![Framework](https://img.shields.io/badge/Framework-Arduino%20%7C%20FreeRTOS-00979D.svg)
![Build](https://img.shields.io/badge/Build-PlatformIO-orange.svg)
![Protocol](https://img.shields.io/badge/Protocol-MQTT%20%7C%20I2C-brightgreen.svg)
![Standard](https://img.shields.io/badge/Thermodynamics-ASHRAE%20%7C%20IAPWS--IF97-lightgrey.svg)

An Industrial Internet of Things (IIoT) embedded telemetry system built on the **ESP32 DevKit V1** using **FreeRTOS** and **PlatformIO**. The firmware acquires real-time ambient conditions from a **Bosch BME280** sensor, computes psychrometric and thermodynamic properties of moist air using high-precision **ASHRAE** correlations, renders live diagnostics on an **SSD1306 OLED display**, and streams structured JSON payloads via **MQTT** to a **Node-RED** dashboard.

---

## Key Features

* **Dual-Core FreeRTOS Architecture:** Isolates real-time sensor acquisition and display rendering on **Core 1** from blocking Wi-Fi/MQTT network operations on **Core 0**.
* **High-Precision Psychrometrics:** Implements the full **Hyland–Wexler** saturation vapor pressure correlation and **ASHRAE Handbook — Fundamentals** polynomial equations of state rather than low-accuracy linear approximations.
* **Hardware-Level Noise Suppression:** Configures the BME280 with 16x pressure oversampling (`SAMPLING_X16`) and an internal digital IIR filter (`FILTER_X16`) for stable indoor and industrial measurements.
* **Resilient IIoT Telemetry:** Automatic Wi-Fi and MQTT broker reconnection loop publishing JSON data every `500 ms` (`def_Sensor_Rate`) to topic `esp32/thermo/data`.
* **Local Edge Visualization:** Real-time readout of Dry-Bulb Temperature ($T$), Barometric Pressure ($P$), and Relative Humidity ($\phi$) on a 128x64 I2C OLED display.

---

## System & FreeRTOS Architecture

The firmware splits execution across both Xtensa LX6 cores of the ESP32 to guarantee deterministic sampling:

| Task Name | Core | Priority | Stack Size | Period | Responsibility |
| :--- | :---: | :---: | :---: | :---: | :--- |
| `Task_Sensor_Drive` | **Core 1** | `2` | 3072 B | 500 ms | Reads BME280 over I2C, executes `ThermoCalc()`, and outputs serial telemetry. |
| `Task_OLED_Drive` | **Core 1** | `1` | 3072 B | 500 ms | Formats measurement strings and updates the SSD1306 OLED screen. |
| `vTaskMQTTTransmitter` | **Core 0** | `2` | 4096 B | 500 ms | Maintains Wi-Fi/MQTT connectivity and publishes JSON payloads to the broker. |

---

## Hardware Wiring & Pinout

Both peripherals share the ESP32 hardware **I2C bus** at **3.3V logic** without address conflicts (`BME280` at `0x76` and `SSD1306` at `0x3C`).

### Pin-to-Pin Connections

| Signal / Function | ESP32 DevKit V1 Pin | BME280 Pin | SSD1306 OLED Pin |
| :--- | :--- | :--- | :--- |
| **Power (+3.3V DC)** | `3V3` | `VCC / VIN` | `VCC / VDD` |
| **Ground (0V)** | `GND` | `GND` | `GND` |
| **I2C Data (SDA)** | `D21` (`GPIO 21`) | `SDA / SDI` | `SDA` |
| **I2C Clock (SCL)** | `D22` (`GPIO 22`) | `SCL / SCK` | `SCL` |
| **Status LED** | `D2` (`GPIO 2`) | — | — |

### Schematic Overview

```text
  ESP32 DevKit V1                Shared 3.3V / I2C Bus             Peripherals
 +---------------+                                            +-------------------+
 |           3V3 |-----+------------------------------------->| VCC  BME280       |
 |           GND |---+ | +----------------------------------->| GND  (Addr: 0x76) |
 |     D21 (SDA) |-+ | | | +--------------------------------->| SDA               |
 |     D22 (SCL) |-+---+ | | +------------------------------->| SCL               |
 +---------------+ | | | | | |                                +-------------------+
                   | | | | | |
                   | | | | | |                                +-------------------+
                   | | | | | +------------------------------->| SCL  SSD1306 OLED |
                   | | | | +--------------------------------->| SDA  (Addr: 0x3C) |
                   | | | +----------------------------------->| GND  (128x64 px)  |
                   | | +------------------------------------->| VCC               |
                   | |                                        +-------------------+
```

> **Note:** For 6-pin BME280 breakout boards, tie `SDO` to `GND` to select I2C address `0x76` (tying `SDO` to `3.3V` selects `0x77`).

---

## Thermodynamic & Psychrometric Model

Given measured dry-bulb temperature $T$ ($^\circ	ext{C}$), absolute atmospheric pressure $P$ ($	ext{kPa}$), and relative humidity $\phi$ ($\%$), `ThermoCalc()` computes:

1. **Saturation Vapor Pressure ($P_{w,	ext{sat}}$) — Hyland–Wexler / ASHRAE Correlation:**
   $$\ln(P_{ws}) = rac{C_8}{T_K} + C_9 + C_{10}T_K + C_{11}T_K^2 + C_{12}T_K^3 + C_{13}\ln(T_K)$$
   where $T_K = T + 273.15$ and $P_{w,	ext{sat}} = e^{\ln(P_{ws})} / 1000	ext{ [kPa]}$.

2. **Water Vapor Partial Pressure ($P_w$) & Humidity Ratio ($W$):**
   $$P_w = P_{w,	ext{sat}} \cdot rac{\phi}{100}, \qquad W = 0.62198 \cdot rac{P_w}{P - P_w}	ext{ [kg}_w/	ext{kg}_{da}	ext{]}$$

3. **Moist Air Specific Enthalpy ($h$) — NIST / ASHRAE Polynomials:**
   $$h_{da} = 1.0044\,T + 1.258	imes 10^{-5}\,T^2 + 4.67	imes 10^{-7}\,T^3$$
   $$h_w = 2501.3 + 1.822\,T + 6.31	imes 10^{-5}\,T^2$$
   $$h = h_{da} + W \cdot h_w	ext{ [kJ/kg}_{da}	ext{]}$$

4. **Moist Air Density ($
ho$) — Ideal Gas Mixture Law:**
   $$
ho = rac{P - P_w}{R_d T_K} + rac{P_w}{R_v T_K}	ext{ [kg/m}^3	ext{]}$$
   with $R_d = 287.058	ext{ J/(kg}\cdot	ext{K)}$ and $R_v = 461.495	ext{ J/(kg}\cdot	ext{K)}$.

---

## Experimental Validation

Firmware outputs were benchmarked against reference thermodynamic tables (**IAPWS-IF97** and **ASHRAE Handbook — Fundamentals**) at $T = 28.88\,^\circ	ext{C}$, $P = 91.34	ext{ kPa}$, and $\phi = 58.07\%$:

| Thermodynamic Property | Firmware Output | IAPWS / ASHRAE Reference | Absolute Difference | Relative Error |
| :--- | :---: | :---: | :---: | :---: |
| **Saturation Vapor Pressure ($P_{w,	ext{sat}}$)** | `3.98 kPa` | `3.9788 kPa` | `0.0012 kPa` | **0.030%** |
| **Specific Enthalpy ($h$)** | `70.27 kJ/kg` | `70.2273 kJ/kg` | `0.0427 kJ/kg` | **0.061%** |
| **Moist Air Density ($
ho$)** | `1.04 kg/m³` | `1.0365 kg/m³` | `0.0035 kg/m³` | **0.335%** |

*(All relative errors remain under **0.35%**, with deviations primarily attributable to 2-decimal-place display rounding `%.2f`.)*

---

## Repository Structure

```text
Air_Sensoring/
├── include/
│   ├── BME280.h          # BME280 sensor declarations and I2C address (0x76)
│   ├── global_vars.h     # Shared structs, pin mappings, and Wi-Fi/MQTT config
│   ├── main.h            # Master header file
│   ├── MQTT.h            # MQTT client task declarations
│   ├── OLED_I2C.h        # SSD1306 display driver interface
│   ├── pinout.h          # Complete ESP32 DevKit V1 hardware pinout reference
│   └── Thermo_Air.h      # Thermodynamic calculation prototypes
├── src/
│   ├── BME280.cpp        # Sensor initialization, oversampling, and IIR filter setup
│   ├── main.cpp          # FreeRTOS dual-core task creation and serial logging
│   ├── MQTT.cpp          # Wi-Fi/MQTT reconnection handler and JSON publisher
│   ├── OLED_I2C.cpp      # Static and scrolling OLED rendering routines
│   └── Thermo_Air.cpp    # ASHRAE / Hyland-Wexler psychrometric equations
├── platformio.ini        # PlatformIO project configuration and library dependencies
└── README.md             # Project documentation
```

---

## Getting Started

### 1. Prerequisites
* **VS Code** with the **PlatformIO IDE** extension installed.
* **ESP32 DevKit V1** development board, **BME280** sensor module, and **SSD1306 128x64 I2C OLED** display.
* An active **MQTT Broker** (e.g., Eclipse Mosquitto) and **Node-RED** instance (`http://localhost:1880`).

### 2. Configure Network Credentials
Open `include/global_vars.h` and update your Wi-Fi and MQTT broker parameters before flashing:

```cpp
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"
#define MQTT_BROKER     "192.168.1.100" // Broker IPv4 address
#define MQTT_PORT       1883
#define MQTT_TOPIC_DATA "esp32/thermo/data"
```

> **Security Tip:** Avoid committing real network passwords to public repositories.

### 3. Build & Flash
1. Connect the ESP32 via USB.
2. Open the project folder in VS Code.
3. Click **PlatformIO: Upload** (or run `pio run --target upload` in the terminal).
4. Open the **Serial Monitor** at `115200 baud` to verify sensor initialization and live thermodynamic readings.

---

## MQTT Telemetry Payload

The ESP32 publishes a JSON object every `500 ms` to the topic `esp32/thermo/data`:

```json
{
  "temp": 28.88,
  "press": 91.34,
  "hum": 58.07,
  "enthalpy": 70.27,
  "density": 1.04,
  "PWsat": 3.98
}
```
## Disclaimer
`README.md`, [`hardware_wiring_diagram.txt`](./hardware_wiring_diagram.txt), and [`thermodynamic_validation_report.txt`](./thermodynamic_validation_report.txt) were generated by Gemini at my request.
