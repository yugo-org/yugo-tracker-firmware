// ── Yugo ESP8266 GPS Tracker (HTTP ingest) ─────────────────
// NEO-6M GPS -> ESP8266 (NodeMCU) -> WiFi -> HTTPS POST -> Yugo gateway
// Reports over 443 (works through NAT); no MQTT broker needed on this network.
// Libraries: TinyGPSPlus.  (ESP8266WiFi/HTTPClient are built in.)
// Wiring: NEO TX -> D2 (GPIO4), VCC -> VIN/3V3, GND -> GND.
// Board: NodeMCU 1.0 (ESP-12E).  Serial Monitor: 115200.
//
// Credentials in secrets.h (copy secrets.example.h -> secrets.h; gitignored).
// The bus must be route-assigned once (admin):
//   POST /api/v1/tracking/buses/<BUS_ID>/assign?routeId=<uuid>

#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>
#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>
#include "secrets.h"

// ===== config =====
const char* BUS_ID     = "BUS-001";
const char* INGEST_URL = "https://api.yugoo.online/api/v1/tracking/positions";
const unsigned long PUBLISH_MS = 5000;
// ==================

#define GPS_RX 4   // D2 = NEO TX
#define GPS_TX 5   // D1 (unused)

SoftwareSerial gpsSerial(GPS_RX, GPS_TX);
TinyGPSPlus gps;
WiFiClientSecure net;
unsigned long lastPub = 0;

void connectWifi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.printf("[WiFi] connecting to %s", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) { Serial.print("."); delay(500); }
  Serial.printf(" OK, IP=%s\n", WiFi.localIP().toString().c_str());
}

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600);
  connectWifi();
  net.setInsecure();               // TLS on, skip cert pinning (pilot)
  Serial.printf("[BOOT] posting to %s as %s\n", INGEST_URL, BUS_ID);
}

void loop() {
  while (gpsSerial.available()) gps.encode(gpsSerial.read());
  connectWifi();

  if (millis() - lastPub < PUBLISH_MS) return;
  lastPub = millis();
  if (!gps.location.isValid()) { Serial.println("[GPS] no fix yet"); return; }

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

  HTTPClient http;
  http.begin(net, INGEST_URL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("X-Device-Key", DEVICE_KEY);
  int code = http.POST((uint8_t*)payload, strlen(payload));
  http.end();
  Serial.printf("[POST %d] %s\n", code, payload);   // 202 = accepted
}
