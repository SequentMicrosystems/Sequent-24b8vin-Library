/*
  Watchdog and diagnostics example for Sequent Microsystems Eight 24-Bit Analog Inputs DAQ HAT
    -->https://github.com/SequentMicrosystems/Sequent-24b8vin-Library

  The card has a watchdog timer. If it is not reloaded within the period, the card
  cuts the power it supplies to the host for the "off period", then restores it.
  This example sets the watchdog period, reloads it regularly and prints the
  card diagnostics. See the inputs example for the wiring options.
*/
#include <SM_24B8VIN.h>

SM_24B8VIN card(0);

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Eight 24-Bit Analog Inputs card NOT detected!");
    return;
  }
  Serial.print("Power source: ");
  Serial.print(card.readPowerVoltage());
  Serial.print(" V, CPU temperature: ");
  Serial.print(card.readCpuTemperature());
  Serial.println(" C");

  card.wdtSetPeriod(30);   // reload at least every 30 s
  Serial.print("Watchdog period: ");
  Serial.print(card.wdtGetPeriod());
  Serial.print(" s, off period: ");
  Serial.print(card.wdtGetOffPeriod());
  Serial.print(" s, resets so far: ");
  Serial.println(card.wdtGetResetCount());
}

void loop() {
  if (card.isAlive()) {
    card.wdtReload();
  }
  delay(10000);
}
