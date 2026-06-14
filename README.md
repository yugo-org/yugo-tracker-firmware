# yugo-tracker

ESP32 firmware for the Yugo GPS tracking device. Publishes real-time bus positions
to the Yugo backend via MQTT over cellular (SIM800L).

Powered by a USB power bank — no hardwiring to bus required.

---

## How It Fits

```
ESP32 + SIM800L + NEO-6M  (this repo)
        │
        │  MQTT over Ncell cellular
        ▼
Mosquitto broker (VPS)
        │
        ▼
yugo-tracking Spring service
        │
        ▼
DB + WebSocket → passenger app
```

---

## Hardware Required

| Component | Qty | Cost (NPR) | Purpose |
|---|---|---|---|
| ESP32 Dev Board (38-pin) | 1 | ~900 | Main MCU — runs all firmware |
| SIM800L module | 1 | ~700 | Cellular data — MQTT over Ncell |
| NEO-6M GPS module | 1 | ~800 | Lat, lon, speed, heading, satellites |
| 1000µF 16V capacitor | 1 | ~25 | Absorbs SIM800L 2A spikes — prevents resets |
| Prototype PCB + jumper wires | 1 set | ~150 | Connects components |
| Plastic enclosure (~10×7×4cm) | 1 | ~175 | Protects circuit |
| Ncell SIM card | 1 | ~400 | Data connectivity |
| USB power bank (10,000mAh+) | 1 | already have | Powers everything |
| **Total per device** | | **~3,155 NPR** | |

Monthly data cost: ~200 NPR/device (Ncell 500MB)

All components available at New Road / Maitidevi electronics shops or Daraz.

---

## Power Setup

Everything runs from a single USB power bank:

```
USB Power Bank
      │
      └── USB cable → ESP32 USB port
                            │
                            ├── 5V pin  ──────→ SIM800L VCC
                            │                   (+ 1000µF cap across VCC/GND)
                            ├── GND     ──────→ SIM800L GND
                            │
                            ├── 3.3V    ──────→ NEO-6M VCC
                            └── GND     ──────→ NEO-6M GND
```

A 10,000mAh power bank gives ~20 hours. A 20,000mAh bank gives ~40 hours.

---

## Wiring

```
ESP32 GPIO4  (UART1 TX) ──→ SIM800L RX
ESP32 GPIO5  (UART1 RX) ──→ SIM800L TX
ESP32 5V                ──→ SIM800L VCC  (+ 1000µF cap across VCC/GND)
ESP32 GND               ──→ SIM800L GND

ESP32 GPIO16 (UART2 RX) ──→ NEO-6M TX
ESP32 GPIO17 (UART2 TX) ──→ NEO-6M RX
ESP32 3.3V              ──→ NEO-6M VCC
ESP32 GND               ──→ NEO-6M GND
```

Critical: SIM800L must be powered from ESP32 5V pin, not 3.3V.
It draws up to 2A during transmission. The 1000µF cap is mandatory.

---

## Project Setup

### 1. Install PlatformIO

```bash
# Option A — VS Code extension (recommended)
# Install "PlatformIO IDE" extension in VS Code

# Option B — CLI
pip install platformio
```

### 2. Clone the repo

```bash
git clone https://github.com/your-org/yugo-tracker.git
cd yugo-tracker
```

### 3. Configure the device

Open src/config.h and set:

```cpp
#define BUS_ID    "BUS-001"          // unique per device
#define MQTT_HOST "your.domain.com"  // your VPS domain
#define MQTT_USER "yugo_tracker"
#define MQTT_PASS "your_mqtt_password"
```

This is the only file that changes per bus unit.

### 4. Build

```bash
pio run
```

### 5. Flash to ESP32

Connect ESP32 via USB to your laptop:

```bash
pio run --target upload
```

### 6. Monitor serial output

```bash
pio device monitor
```

Expected output on first boot:
```
=== Yugo Tracker ===
Bus ID: BUS-001
Firmware: 1.0.0
====================
[GPS] Initialized on UART2
[SIM] Restarting modem...
[SIM] Modem: SIM800 R14.18
[SIM] Waiting for network... OK
[SIM] Connecting GPRS... OK
[SIM] IP: 100.64.x.x
[MQTT] Position topic: yugo/tracking/bus/BUS-001/position
[MQTT] Connecting... OK
[BOOT] Complete — entering main loop
[MQTT] Position published: {"schema":"yugo.tracking.position.v1",...}
```

---

## Deploying to a New Bus

1. Edit src/config.h — change BUS_ID only
2. Flash: pio run --target upload
3. Register in yugo-tracking admin API:
   ```
   POST /api/v1/tracking/admin/buses/BUS-002/assign?routeId={uuid}
   Header: X-User-Role: ADMIN
   ```
4. Plug power bank into device, place in bus with GPS antenna facing sky

---

## MQTT Payload Schemas

### Position — every 5 seconds
Topic: yugo/tracking/bus/{busId}/position

```json
{
  "schema": "yugo.tracking.position.v1",
  "busId": "BUS-001",
  "ts": "2026-06-13T10:30:00Z",
  "lat": 27.7172453,
  "lon": 85.3240123,
  "speedMps": 8.3,
  "headingDeg": 145,
  "hdop": 1.2,
  "sats": 9,
  "battMv": 5000
}
```

battMv: 5000 = USB/power bank powered.

### Health — every 60 seconds
Topic: yugo/tracking/bus/{busId}/health

```json
{
  "schema": "yugo.tracking.health.v1",
  "busId": "BUS-001",
  "ts": "2026-06-13T10:30:00Z",
  "battMv": 5000,
  "rssi": -65,
  "gpsLock": true,
  "satellites": 9,
  "firmwareVersion": "1.0.0"
}
```

---

## Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| SIM800L keeps resetting | Insufficient power | Check 1000µF cap, use 5V not 3.3V |
| No GPS fix | Cold start or indoors | Wait 2-5 min outdoors, antenna faces sky |
| MQTT connect fails | Wrong host or credentials | Check config.h, check Mosquitto VPS logs |
| GPRS hangs | Wrong APN | Ncell: internet — NTC: ntcnet |
| Positions not in backend | Bus not assigned | Run admin assign API first |

---

## Related Repos

| Repo | Purpose |
|---|---|
| yugo | Spring Boot microservices backend |
| yugo-tracker | This repo — ESP32 firmware |
| yugo-tracker-sim | Python simulator — test backend without hardware |