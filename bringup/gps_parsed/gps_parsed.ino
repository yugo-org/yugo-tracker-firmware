// ── Yugo bring-up #2: PARSED GPS ───────────────────────────
// Purpose: confirm a real FIX and read lat/lon/sats/HDOP.
// Requires library: TinyGPSPlus  (Library Manager -> "TinyGPSPlus").
//
// Same wiring as gps_raw. Take it near a window / outside.
// "sats" rises as it finds satellites; you get a fix at ~4+.
// Until fix: lat/lon show INVALID — that's normal, wait.

#include <TinyGPSPlus.h>

#define GPS_RX 16
#define GPS_TX 17

TinyGPSPlus gps;
unsigned long lastPrint = 0;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);
  Serial.println("\n[GPS PARSED] waiting for fix (need open sky)...");
}

void loop() {
  while (Serial2.available()) gps.encode(Serial2.read());

  if (millis() - lastPrint >= 2000) {
    lastPrint = millis();
    Serial.printf("sats=%d  hdop=%.1f  ",
      gps.satellites.isValid() ? gps.satellites.value() : 0,
      gps.hdop.isValid() ? gps.hdop.hdop() : 99.9);

    if (gps.location.isValid()) {
      Serial.printf("lat=%.6f lon=%.6f  alt=%.0fm  speed=%.1fkmph\n",
        gps.location.lat(), gps.location.lng(),
        gps.altitude.meters(), gps.speed.kmph());
    } else {
      Serial.println("location=INVALID (no fix yet)");
    }

    if (gps.charsProcessed() < 10) {
      Serial.println("  !! no GPS data — check wiring: NEO TX -> GPIO16, baud 9600, VCC/GND");
    }
  }
}
