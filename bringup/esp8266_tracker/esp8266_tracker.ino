// ── Yugo ESP8266 GPS Tracker (production) ──────────────────
// NEO-6M GPS -> ESP8266 (NodeMCU) -> WiFi -> MQTT -> Yugo backend
// Libraries: TinyGPSPlus, PubSubClient.
// Wiring: NEO TX -> D2 (GPIO4), VCC -> VIN/3V3, GND -> GND.
// Board: NodeMCU 1.0 (ESP-12E).  Serial Monitor: 115200.
//
// Credentials live in secrets.h (copy secrets.example.h -> secrets.h, gitignored).
// Before positions are accepted, assign this bus to a route once:
//   POST /api/v1/tracking/buses/<BUS_ID>/assign?routeId=<uuid>

#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>
#include "secrets.h"

// ===== Non-secret config =====
const char* BUS_ID    = "BUS-001";               // one per device; must be route-assigned
const char* MQTT_HOST = "mqtt.yugoo.online";     // Yugo broker (DNS grey-clouded -> server, 1883 forwarded)
const int   MQTT_PORT = 1883;
const unsigned long PUBLISH_MS = 5000;           // publish every 5s
// =============================

#define GPS_RX 4   // D2 = NEO TX
#define GPS_TX 5   // D1 (unused)

SoftwareSerial gpsSerial(GPS_RX, GPS_TX);
TinyGPSPlus gps;
WiFiClient net;
PubSubClient mqtt(net);
char topic[64];
unsigned long lastPub = 0;

void connectWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.printf("[WiFi] connecting to %s", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { Serial.print("."); delay(500); }
  Serial.printf(" OK, IP=%s\n", WiFi.localIP().toString().c_str());
}

void connectMqtt() {
  int tries = 0;
  while (!mqtt.connected()) {
    Serial.print("[MQTT] connecting...");
    String cid = String("yugo-") + BUS_ID + "-" + String(ESP.getChipId(), HEX);
    if (mqtt.connect(cid.c_str(), MQTT_USER, MQTT_PASS)) {
      Serial.println(" OK");
      return;
    }
    Serial.printf(" failed rc=%d, retry 3s\n", mqtt.state());
    delay(3000);
    if (++tries >= 5) return;   // give the loop a turn (feeds GPS/WiFi), retries next cycle
  }
}

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600);
  snprintf(topic, sizeof(topic), "yugo/tracking/bus/%s/position", BUS_ID);
  connectWifi();
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setKeepAlive(60);
  mqtt.setBufferSize(384);
  Serial.printf("[BOOT] broker=%s:%d topic=%s\n", MQTT_HOST, MQTT_PORT, topic);
}

void loop() {
  while (gpsSerial.available()) gps.encode(gpsSerial.read());
  connectWifi();
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();

  if (millis() - lastPub < PUBLISH_MS) return;
  lastPub = millis();

  if (!gps.location.isValid()) { Serial.println("[GPS] no fix yet"); return; }
  if (!mqtt.connected())       { Serial.println("[MQTT] not connected, skip"); return; }

  char ts[25] = "";
  if (gps.date.isValid() && gps.time.isValid())
    snprintf(ts, sizeof(ts), "%04d-%02d-%02dT%02d:%02d:%02dZ",
      gps.date.year(), gps.date.month(), gps.date.day(),
      gps.time.hour(), gps.time.minute(), gps.time.second());

  char payload[256];
  snprintf(payload, sizeof(payload),
    "{\"schema\":\"yugo.tracking.position.v1\",\"busId\":\"%s\",\"ts\":\"%s\","
    "\"lat\":%.6f,\"lon\":%.6f,\"speedMps\":%.2f,\"headingDeg\":%d,\"hdop\":%.1f,\"sats\":%d}",
    BUS_ID, ts, gps.location.lat(), gps.location.lng(),
    gps.speed.mps(), (int)gps.course.deg(),
    gps.hdop.isValid() ? gps.hdop.hdop() : 99.9, gps.satellites.value());

  bool ok = mqtt.publish(topic, payload);
  Serial.printf("[PUB %s] %s\n", ok ? "OK" : "FAIL", payload);
}
