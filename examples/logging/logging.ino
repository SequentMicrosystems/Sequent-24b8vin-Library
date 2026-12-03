/*
  Sample logging example for Sequent Microsystems Eight 24-Bit Analog Inputs DAQ HAT
    -->https://github.com/SequentMicrosystems/Sequent-24b8vin-Library

  The card can save a burst of samples from one input into its own FIFO, starting
  either at once or when the input reaches a threshold. This example waits for
  input 1 to reach 1.5 V, saves 500 samples and prints them.
  See the inputs example for the wiring options.
*/
#include <SM_24B8VIN.h>

SM_24B8VIN card(0);

void setup() {
  uint8_t ch = 0;
  uint16_t samples = 0;
  float threshold = 0;

  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Eight 24-Bit Analog Inputs card NOT detected!");
    return;
  }
  card.writeSaveConfig(1, 500, 1.5);
  if (card.readSaveConfig(&ch, &samples, &threshold)) {
    Serial.print("Save ");
    Serial.print(samples);
    Serial.print(" samples from channel ");
    Serial.print(ch);
    Serial.print(" when the input reaches ");
    Serial.print(threshold, 3);
    Serial.println(" V");
  }
  card.saveStart(false); // false: wait for the threshold, true: start now
}

void loop() {
  float v = 0;

  if (!card.isAlive()) {
    return;
  }
  int status = card.readSaveStatus();
  long level = card.readFifoLevel();
  Serial.print("Status: ");
  Serial.print(status);
  Serial.print(", samples in FIFO: ");
  Serial.println(level);
  // read the saved samples once saving is over
  if (status == SM_24B8VIN_SAVE_IDLE && level > 0) {
    while (level-- > 0) {
      if (card.readFifo(&v)) {
        Serial.println(v, 6);
      }
    }
  }
  delay(1000);
}
