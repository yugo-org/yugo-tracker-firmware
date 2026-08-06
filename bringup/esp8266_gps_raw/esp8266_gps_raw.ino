// ── Yugo bring-up (ESP8266): RAW GPS ───────────────────────
// Board: NodeMCU 1.0 (ESP-12E).  Serial Monitor: 115200.
// ESP8266 has one hardware UART (used by USB), so the GPS
// goes on SoftwareSerial.
//
// Wiring (NEO-6M  ->  NodeMCU):
//   NEO VCC -> 3V3        (GY-NEO6MV2 has a regulator; use VIN/5V if flaky)
//   NEO GND -> GND
//   NEO TX  -> D5 (GPIO14)   <- this carries GPS data into the ESP
//   NEO RX  -> D6 (GPIO12)   (not needed just to read)
//
// Expect: $GPGGA, $GPRMC, $GPGSV ... lines streaming.
// NEO red LED blinks only AFTER a satellite fix (open sky, 30s–min).

#include <SoftwareSerial.h>

SoftwareSerial gpsSerial(4, 5);     // (RX=D2/GPIO4  <- NEO TX here, TX=D1/GPIO5 unused)

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600);            // NEO-6M default baud
  Serial.println("\n[GPS RAW] listening... expect $GP.. sentences");
}

void loop() {
  while (gpsSerial.available()) {
    Serial.write(gpsSerial.read());
  }
}
