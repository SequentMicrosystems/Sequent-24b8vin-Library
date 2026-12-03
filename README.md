# Sequent-24b8vin-Library
Arduino library for Sequent Microsystems [Eight 24-Bit Analog Inputs DAQ 8-Layer Stackable HAT for Raspberry Pi](https://sequentmicrosystems.com/products/eight-24-bit-analog-inputs-daq-8-layer-stackable-hat-for-raspberry-pi)

The register map and behaviour are ported from the card's Raspberry Pi driver, [24b8vin-rpi](https://github.com/SequentMicrosystems/24b8vin-rpi).

## Install
### Library manager
Go to **Tools**>>**Manage Libraries..** menu and search for *SM_24B8VIN* and click install
### Manual install
To download click <>Code > [Download ZIP](https://github.com/SequentMicrosystems/Sequent-24b8vin-Library/archive/refs/heads/main.zip) button from the main [page](https://github.com/SequentMicrosystems/Sequent-24b8vin-Library), rename the uncompressed folder to "SM_24B8VIN"
and copy to the libraries subdirectory of your sketchbook directory ("This PC > Documents > Arduino > libraries" for a Windows PC
 or "Home > arduino > libraries" on Linux PC). Now launch the Arduino environment. If you open the Sketch > Include Library menu, you should see SM_24B8VIN inside.
 The library will be compiled with sketches that use it. Open an arduino sketch, go to File > Examples > SM_24B8VIN > and choose your example to run.

## Usage
There are three ways to control the Eight 24-Bit Analog Inputs DAQ HAT from the Arduino environment.

### Method 1: Using any Arduino controller
You can use this method with any Arduino card with an I2C port by connecting I2C-SDA, I2C-SCL, +5V and GND, as shown in the following table.

| SIGNAL | PIN# |CONN| PIN# | SIGNAL|
|---|---|---|---|---|
| | --1 | O - O | 2-- |  +5V |
| I2C-SDA | --3| O - O | 4-- |  +5V |
| I2C-SCL |-- 5|O - O| 6--|  GND |
|  |-- 7|O - O| 8--||
| GND |-- 9|O - O|10--||
| |--11|O - O|12--||
| |--13|O - O|14--| GND|
| |--15|O - O|16--||
||--17|O - O|18--||
||--19|O - O|20--|  GND|
||--21|O - O|22--||
||--23|O - O|24--||
|GND |--25|O - O|26--||
||--27|O - O|28--||
||--29|O - O|30--|  GND|
||--31|O - O|32--||
||--33|O - O|34--|  GND|
||--35|O - O|36--||
||--37|O - O|38--||
|GND |--39|O - O|40--||

### Method 2: Using the SM Arduino Raspberry Pi Replacement Kit
Sequent Microsystems [Arduino Uno, Nano, Teensy, Feather or ESP32 Raspberry Pi Replacement Kit](https://sequentmicrosystems.com/products/raspberry-pi-replacement-card) is an inexpensive adapter which can be used to control any of our HATs using Uno, Nano, Teensy, Feather or ESP32. Plug the Eight 24-Bit Analog Inputs DAQ HAT into the 40 pin connector of the adapter and write your Arduino software.

### Method 3: Using the SM ESP32-Pi Raspberry Pi Alternative Card
ESP32-Pi is a Raspberry Pi alternate solution that can directly control the Eight 24-Bit Analog Inputs DAQ HAT.
In your sketchbook set the board type to DOIT ESP32 DEVKIT V1: Tool >> Board >> ESP32 Arduino >> DOIT ESP32 DEVKIT V1

If you start the I2C bus yourself (for example `Wire.begin(sda, scl)` on an ESP32), call `card.begin(false)` so the library does not restart it.

## Examples
- **inputs**: set the gain and sample rate, read the eight inputs, drive the LEDs.
- **logging**: save a burst of samples into the card FIFO on a threshold and read them back.
- **rtc**: set and read the card real time clock.
- **watchdog**: set and reload the card watchdog, read diagnostics.

## Functions prototypes
Channel and LED numbers are 1..8 as printed on the card. Bitmaps use bit 0 for LED 1.

```C++
SM_24B8VIN(uint8_t stack = 0, TwoWire *wire = &Wire); // stack level from the DIP switches [0..7]
bool begin(bool initWire = true);  // detect the card, returns true if found
bool isAlive();                    // card detected by begin()

// Analog inputs
bool readVoltage(uint8_t channel, float *volts);
bool writeGain(uint8_t channel, uint8_t gain); // 0..7 = +/-24, 12, 6, 3, 1.5, 0.75, 0.37, 0.18 V full scale
int readGain(uint8_t channel);     // gain code, -1 on error
bool writeSampleRate(uint8_t code);// 0..5 = 250, 500, 1000, 2000, 4000, 8000 samples/s
long readSampleRate();             // Hz, -1 on error

// Sample logging into the card FIFO
bool writeSaveConfig(uint8_t channel, uint16_t samples, float threshold); // samples 100..6000, threshold in volts
bool readSaveConfig(uint8_t *channel, uint16_t *samples, float *threshold);
bool saveStart(bool immediate);    // true: start now, false: start when the input reaches the threshold
int readSaveStatus();              // SM_24B8VIN_SAVE_IDLE / _CHECKING_THRESHOLD / _SAVING, -1 on error
long readFifoLevel();              // samples saved and not read yet, -1 on error
bool readFifo(float *volts);       // oldest sample, advances to the next one

// General purpose LEDs
bool writeLed(uint8_t led, bool val);
bool writeLed(uint8_t val);        // all LEDs as a bitmap
bool readLed(uint8_t led);
int readLed();                     // bitmap, -1 on error

// Real time clock (year 0..99 = 2000..2099)
bool readRTC(uint8_t *year, uint8_t *month, uint8_t *day, uint8_t *hour, uint8_t *minute, uint8_t *second);
bool writeRTC(uint8_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, uint8_t second);

// Calibration (two points; a wrong value miscalibrates the card)
bool calibVoltage(uint8_t channel, float value); // value applied to the input, volts
bool calibVoltageReset(uint8_t channel);         // back to the factory calibration
int readCalibStatus();             // SM_24B8VIN_CALIB_IN_PROGRESS / _DONE / _ERROR, -1 on error

// Board info and diagnostics
bool readFirmwareVersion(uint8_t *major, uint8_t *minor);
int readCpuTemperature();          // degrees Celsius
float readPowerVoltage();          // power source, volts

// Watchdog (all periods in seconds)
bool wdtReload();
bool wdtSetPeriod(uint16_t period);
long wdtGetPeriod();
bool wdtSetInitPeriod(uint16_t period);
long wdtGetInitPeriod();
bool wdtSetOffPeriod(uint32_t period);
long wdtGetOffPeriod();
long wdtGetResetCount();
bool wdtClearResetCount();

// RS485 port (Modbus RTU slave): mode 0 = disabled (writes the defaults), 1 = Modbus RTU;
// baud 1200..115200; address offset 1..254 (added to the stack level); parity 0 = none, 1/2 = parity on
bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits, uint8_t parity, uint8_t address);
bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits, uint8_t *parity, uint8_t *address);
```
