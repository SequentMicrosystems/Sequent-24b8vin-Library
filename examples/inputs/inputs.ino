/*
  Analog inputs example for Sequent Microsystems Eight 24-Bit Analog Inputs DAQ HAT
    -->https://github.com/SequentMicrosystems/Sequent-24b8vin-Library
    Requirements: Any arduino card with I2C, Eight 24-Bit Analog Inputs DAQ HAT from Sequent Microsystems

    Method 1:
      Connect I2C bus, 5V and GND from Arduino card to the Eight 24-Bit Analog Inputs DAQ HAT, pin map below
     SIGNAL  CONNECTOR    SIGNAL
      ---------------------------
           -- 1|O O| 2--  +5V
   I2C SDA -- 3|O O| 4--  +5V
   I2C SCL -- 5|O O| 6--  GND
           -- 7|O O| 8--
       GND -- 9|O O|10--
           --11|O O|12--
           --13|O O|14--  GND
           --15|O O|16--
           --17|O O|18--
           --19|O O|20--  GND
           --21|O O|22--
           --23|O O|24--
       GND --25|O O|26--
           --27|O O|28--
           --29|O O|30--  GND
           --31|O O|32--
           --33|O O|34--  GND
           --35|O O|36--
           --37|O O|38--
       GND --39|O O|40--

    Method 2:
    Use Sequent Microsystems Uno, Nano, Teensy, Feather, ESP32 Raspberry Pi Replacement Kit with your preferred arduino processor
    -->https://sequentmicrosystems.com/products/raspberry-pi-replacement-card

    Method 3:
     Use the Sequent Microsystems ESP32-Pi Raspberry Pi replacement connected directly to the Eight 24-Bit Analog Inputs card.
     Set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1
     -->https://sequentmicrosystems.com/products/esp32-pi-low-cost-replacement-for-raspberry-pi
*/
#include <SM_24B8VIN.h>

SM_24B8VIN card(0); // stack level 0 (all DIP switches off)

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (card.begin()) {
    uint8_t major = 0, minor = 0;
    Serial.print("Eight 24-Bit Analog Inputs card detected");
    if (card.readFirmwareVersion(&major, &minor)) {
      Serial.print(", firmware ");
      Serial.print(major);
      Serial.print(".");
      Serial.print(minor);
    }
    Serial.println();
  } else {
    Serial.println("Eight 24-Bit Analog Inputs card NOT detected!");
    return;
  }
  // +/-12V full scale on all inputs, 1000 samples/s
  for (uint8_t ch = 1; ch <= SM_24B8VIN_U_IN_CH_NO; ch++) {
    card.writeGain(ch, SM_24B8VIN_GAIN_12V);
  }
  card.writeSampleRate(SM_24B8VIN_SR_1K);
  Serial.print("Sample rate: ");
  Serial.print(card.readSampleRate());
  Serial.print(" Hz, gain code channel 1: ");
  Serial.println(card.readGain(1));
}

void loop() {
  float v = 0;

  if (!card.isAlive()) {
    return;
  }
  for (uint8_t ch = 1; ch <= SM_24B8VIN_U_IN_CH_NO; ch++) {
    if (card.readVoltage(ch, &v)) {
      Serial.print(v, 6);
      // light the channel LED when the input is above 1 V
      card.writeLed(ch, v > 1.0);
    } else {
      Serial.print("err");
    }
    Serial.print(ch < SM_24B8VIN_U_IN_CH_NO ? "\t" : "\n");
  }
  delay(1000);
}
