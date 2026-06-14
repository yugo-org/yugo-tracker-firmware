# yugo-tracker

ESP32 firmware for the Yugo GPS tracking device. Publishes real-time bus positions
to the Yugo backend via MQTT over cellular (SIM800L).

---

## How It Fits

```
ESP32 + SIM800L + NEO-6M (this repo)
        │
        │  MQTT over Ncell cellular
        ▼
Mosquitto broker (VPS port 8883)
        │
        ▼
yugo-tracking Spring service (github.com/your-org/yugo)
```

---

## Hardware Required

| Component | Spec |
|---|---|
| ESP32 Dev Board | 38-pin |
| SIM800L | GSM cellular module |
| NEO-6M | GPS module with ceramic antenna |
| LiPo battery | 3.7V 3000mAh |
| TP4056 | LiPo charger module (with protection) |
| Buck converter | LM2596, 12V→5V |
| Capacitor | 1000µF 16V (for SIM800L) |
| Resistors | 2× 10kΩ (voltage divider) |

---

## Wiring

```
Bus 12V → Buck Converter → TP4056 → LiPo
LiPo → ESP32 VIN
LiPo → SIM800L VCC (direct, with 1000µF cap across VCC/GND)

ESP32 GPIO4  → SIM800L RX
ESP32 GPIO5  → SIM800L TX
ESP32 GPIO16 → NEO-6M TX (GPS)
ESP32 GPIO17 → NEO-6M RX (GPS)
ESP32 GPIO34 → Voltage divider midpoint
               (3.3V → 10kΩ → GPIO34 → 10kΩ → GND)
```

**Critical:** SIM800L must be powered directly from LiPo, not from ESP32 3.3V.
It draws up to 2A during transmission. The 1000µF cap prevents brown-out resets.

---

## Setup

### 1. Install PlatformIO

```bash
pip install platformio
# or install PlatformIO IDE extension in VS Code
```

### 2. Configure the device

Edit `src/config.h`:

```cpp
#define BUS_ID    "BUS-001"   // unique per device, matches bus_assignments table
#define MQTT_HOST "your.domain.com"
#define MQTT_USER "yugo_tracker"
#define MQTT_PASS "your_mqtt_password"
```

### 3. Build and flash

```bash
pio run                        # compile only
pio run --target upload        # compile + flash to ESP32
pio device monitor             # open serial monitor
```

---

## MQTT Payload Schemas

### Position (every 5 seconds)
Topic: `yugo/tracking/bus/{busId}/position`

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
  "battMv": 3850
}
```

### Health (every 60 seconds)
Topic: `yugo/tracking/bus/{busId}/health`

```json
{
  "schema": "yugo.tracking.health.v1",
  "busId": "BUS-001",
  "ts": "2026-06-13T10:30:00Z",
  "battMv": 3850,
  "rssi": -65,
  "gpsLock": true,
  "satellites": 9,
  "firmwareVersion": "1.0.0"
}
```

---

## Deploying to a New Bus

1. Edit `src/config.h` — change `BUS_ID` only
2. Flash: `pio run --target upload`
3. Register in yugo-tracking admin API:
   ```
   POST /api/v1/tracking/admin/buses/BUS-002/assign?routeId={uuid}
   ```
4. Install device in bus — GPS antenna facing sky

---

## Serial Monitor Output (normal operation)

```
=== Yugo Tracker ===
Bus ID: BUS-001
Firmware: 1.0.0
====================
[BAT] Battery monitor initialized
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
[HEALTH] Battery: 3850mV (72%)
```

---

## Troubleshooting

| Symptom | Likely cause | Fix |
|---|---|---|
| SIM800L keeps resetting | Insufficient power | Add 1000µF cap, power from LiPo directly |
| No GPS fix indoors | Weak signal | Move antenna outdoors or to window |
| MQTT connect fails | Wrong host/credentials | Check config.h, check Mosquitto logs |
| `No GPS fix` in serial | Cold start | Wait 2–5 minutes outdoors for first fix |
| GPRS connect hangs | Wrong APN | Ncell: `internet`, NTC: `ntcnet` |