// ── ESP8266 GPS baud scanner ───────────────────────────────
// Garbage on serial = wrong baud. This tries the common ones
// and tells you which gives clean $GP.. text.
// Wiring: NEO TX -> D5(GPIO14), VCC->3V3 (try VIN/5V if all garbage), GND->GND
// Serial Monitor: 115200 baud.

#include <SoftwareSerial.h>

SoftwareSerial gpsSerial(14, 12);   // RX=D5(GPIO14), TX=D6(GPIO12)
long bauds[] = {9600, 38400, 57600, 115200, 4800};

void setup() {
  Serial.begin(115200);
  delay(400);
  Serial.println("\n\n[GPS BAUD SCAN] testing each baud for 2.5s...");

  for (unsigned i = 0; i < sizeof(bauds)/sizeof(bauds[0]); i++) {
    gpsSerial.begin(bauds[i]);
    unsigned long t = millis();
    int dollars = 0;
    String sample = "";
    while (millis() - t < 2500) {
      while (gpsSerial.available()) {
        char c = gpsSerial.read();
        if (c == '$') dollars++;
        if (sample.length() < 70 && c >= 32 && c < 127) sample += c;
      }
    }
    gpsSerial.end();
    Serial.printf("baud %6ld  ->  '$' count = %2d   sample: %s\n",
                  bauds[i], dollars, sample.c_str());
  }
  Serial.println("\n>>> The baud with a HIGH '$' count and readable 'GPGGA/GPRMC' text is correct.");
  Serial.println(">>> Tell me that number.");
}

void loop() {}
