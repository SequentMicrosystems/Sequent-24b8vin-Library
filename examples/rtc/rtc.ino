/*
  Real time clock example for Sequent Microsystems Eight 24-Bit Analog Inputs DAQ HAT
    -->https://github.com/SequentMicrosystems/Sequent-24b8vin-Library

  Sets the card RTC once, then prints the date and time every second.
  See the inputs example for the wiring options.
*/
#include <SM_24B8VIN.h>

SM_24B8VIN card(0);

void print2(uint8_t v) {
  if (v < 10) {
    Serial.print('0');
  }
  Serial.print(v);
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Eight 24-Bit Analog Inputs card NOT detected!");
    return;
  }
  // year 26 = 2026; set your own date and time here
  if (card.writeRTC(26, 1, 15, 12, 30, 0)) {
    Serial.println("RTC set");
  }
}

void loop() {
  uint8_t y, mo, d, h, mi, s;

  if (card.isAlive() && card.readRTC(&y, &mo, &d, &h, &mi, &s)) {
    print2(mo);
    Serial.print('/');
    print2(d);
    Serial.print('/');
    print2(y);
    Serial.print(' ');
    print2(h);
    Serial.print(':');
    print2(mi);
    Serial.print(':');
    print2(s);
    Serial.println();
  }
  delay(1000);
}
