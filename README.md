# yugo-tracker-firmware

GPS tracker firmware that reports bus positions to the Yugo backend.

![ESP32](https://img.shields.io/badge/ESP32-firmware-E7352C?logo=espressif&logoColor=white)
![ESP8266](https://img.shields.io/badge/ESP8266-bring--up-E7352C?logo=espressif&logoColor=white)
![Arduino](https://img.shields.io/badge/Arduino-framework-00979D?logo=arduino&logoColor=white)
![PlatformIO](https://img.shields.io/badge/PlatformIO-build-F5822A?logo=platformio&logoColor=white)
![MQTT](https://img.shields.io/badge/MQTT-telemetry-660066?logo=mqtt&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green)

A device on each bus reads a NEO-6M GPS module and sends position data to [yugo-tracking](https://github.com/yugo-org/yugo-tracking). The repository contains two implementations:

| Path | Board | Uplink | Transport |
|---|---|---|---|
| `src/` | ESP32 | SIM800L cellular | MQTT |
| `bringup/esp8266_tracker/` | ESP8266 (NodeMCU) | WiFi | HTTPS POST |

```mermaid
flowchart LR
    GPS[NEO-6M] --> E32[ESP32 + SIM800L]
    GPS2[NEO-6M] --> E82[ESP8266]
    E32 -->|MQTT position and health| B[MQTT broker]
    B --> T[yugo-tracking]
    E82 -->|POST /api/v1/tracking/positions| T
```

[Yugo overview](https://github.com/yugo-org) · [Architecture](https://github.com/yugo-org#architecture) · [Run the platform](https://github.com/yugo-org/yugo-infra)

## Features

- Position every 5 s; the ESP32 build also sends health every 60 s.
- The ESP32 build skips fixes with fewer than 4 satellites or HDOP above 3.0.
- MQTT and network reconnect handling.
- GitHub Actions build of the ESP32 firmware.

## Hardware (ESP32 build)

ESP32 dev board, SIM800L, NEO-6M, a 1000 µF capacitor across the SIM800L supply, a SIM with data, and a USB power bank.

| ESP32 | Connects to |
|---|---|
| GPIO16 (RX) | NEO-6M TX |
| GPIO17 (TX) | NEO-6M RX |
| GPIO5 (RX) | SIM800L TX |
| GPIO4 (TX) | SIM800L RX |
| 3.3V, GND | NEO-6M VCC, GND |
| 5V, GND | SIM800L VCC, GND |

The SIM800L draws current spikes of up to 2 A, so keep the capacitor close to the module.

## Getting started

Requires [PlatformIO](https://platformio.org/).

```bash
git clone https://github.com/yugo-org/yugo-tracker-firmware.git
cd yugo-tracker-firmware
cp src/config.example.h src/config.h     # then edit
pio run --target upload
pio device monitor
```

Settings in `src/config.h` (gitignored):

| Define | Example | Purpose |
|---|---|---|
| `BUS_ID` | `BUS-001` | Unique per device |
| `APN`, `APN_USER`, `APN_PASS` | `web`, empty, empty | Carrier APN |
| `MQTT_HOST`, `MQTT_PORT` | `your.server.ip`, `1883` | Broker |
| `MQTT_USER`, `MQTT_PASS` | `your_user`, `your_password` | Broker login |

### ESP8266 variant

Copy `bringup/esp8266_tracker/secrets.example.h` to `secrets.h`, fill in the WiFi details and device key, set `BUS_ID` and `INGEST_URL` in the sketch, and flash it from the Arduino IDE (library: TinyGPSPlus). Wire NEO-6M TX to D2. The other sketches in `bringup/` are step-by-step hardware checks.

### Assign the bus to a route

An admin assigns each device once: `POST /api/v1/tracking/buses/{busId}/assign?routeId={uuid}`.

## MQTT topics

| Topic | Payload fields |
|---|---|
| `yugo/tracking/bus/{busId}/position` | `schema`, `busId`, `ts`, `lat`, `lon`, `speedMps`, `headingDeg`, `hdop`, `sats`, `battMv` |
| `yugo/tracking/bus/{busId}/health` | `schema`, `busId`, `ts`, `battMv`, `rssi`, `gpsLock`, `satellites`, `firmwareVersion` |

`battMv` is a fixed 5000 (USB powered).

## Part of Yugo

A smart public transit platform for Kathmandu. See [yugo-org](https://github.com/yugo-org). To test the backend without hardware, use [yugo-simulator](https://github.com/yugo-org/yugo-simulator).

## License

[MIT](LICENSE)
