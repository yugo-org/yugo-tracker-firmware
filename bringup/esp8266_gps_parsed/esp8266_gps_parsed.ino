// ── ESP8266 GPS PARSED (TinyGPSPlus) ───────────────────────
// Library needed: "TinyGPSPlus" (Library Manager).
// Wiring: NEO TX -> D2 (GPIO4), VCC->VIN/3V3, GND->GND.
// Serial Monitor: 115200.

#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>

SoftwareSerial gpsSerial(4, 5);   // RX=D2/GPIO4 (NEO TX), TX=D1/GPIO5 unused
TinyGPSPlus gps;
unsigned long lastPrint = 0;

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600);
  Serial.println("\n[GPS PARSED] decoding...");
}

void loop() {
  while (gpsSerial.available()) gps.encode(gpsSerial.read());

  if (millis() - lastPrint >= 2000) {
    lastPrint = millis();
    Serial.printf("sats=%d  hdop=%.2f  ",
      gps.satellites.isValid() ? gps.satellites.value() : 0,
      gps.hdop.isValid() ? gps.hdop.hdop() : 99.9);
    if (gps.location.isValid()) {
      Serial.printf("lat=%.6f  lon=%.6f  speed=%.1f km/h  time=%02d:%02d:%02d UTC\n",
        gps.location.lat(), gps.location.lng(), gps.speed.kmph(),
        gps.time.hour(), gps.time.minute(), gps.time.second());
    } else {
      Serial.println("no fix yet");
    }
  }
}
