/*!
 * @file SM_24B8VIN.h
 *
 * Designed specifically to work with the Sequent Microsystems
 * Eight 24-Bit Analog Inputs DAQ 8-Layer Stackable HAT for Raspberry Pi
 *
 * ----> https://sequentmicrosystems.com/products/eight-24-bit-analog-inputs-daq-8-layer-stackable-hat-for-raspberry-pi
 *
 *   This card uses I2C to communicate.
 *   Register map and behaviour ported from the 24b8vin-rpi driver:
 *   https://github.com/SequentMicrosystems/24b8vin-rpi
 *
 *   Written for Sequent Microsystems
 *
 *   Software License Agreement (MIT License)
 *
 *  Copyright (c) 2026, Sequent Microsystems
 *
 */
#ifndef __SM_24B8VIN__
#define __SM_24B8VIN__

#include <Arduino.h>
#include <Wire.h>

#define SM_24B8VIN_U_IN_CH_NO 8
#define SM_24B8VIN_LED_CH_NO 8
#define SM_24B8VIN_ANALOG_VAL_SIZE 4
#define SM_24B8VIN_MODBUS_SETTINGS_SIZE_B 5

#define SM_24B8VIN_SLAVE_OWN_ADDRESS_BASE 0x31

#define SM_24B8VIN_VOLT_TO_MILIVOLT 1000

#define SM_24B8VIN_CALIBRATION_KEY 0xaa
#define SM_24B8VIN_RESET_CALIBRATION_KEY 0x55
#define SM_24B8VIN_WDT_RESET_SIGNATURE 0xca
#define SM_24B8VIN_WDT_RESET_COUNT_SIGNATURE 0xbe
#define SM_24B8VIN_WDT_MAX_OFF_INTERVAL_S (1UL << 20)

// Calibration status, see readCalibStatus()
#define SM_24B8VIN_CALIB_IN_PROGRESS 0
#define SM_24B8VIN_CALIB_DONE 1
#define SM_24B8VIN_CALIB_ERROR 2

// Calibration channel codes
#define SM_24B8VIN_CALIB_CH_NONE 0
#define SM_24B8VIN_CALIB_U_IN_CH1 1

// Gain codes, see writeGain(): full scale of the input
#define SM_24B8VIN_GAIN_24V 0   // +/-24V
#define SM_24B8VIN_GAIN_12V 1   // +/-12V
#define SM_24B8VIN_GAIN_6V 2    // +/-6V
#define SM_24B8VIN_GAIN_3V 3    // +/-3V
#define SM_24B8VIN_GAIN_1V5 4   // +/-1.5V
#define SM_24B8VIN_GAIN_0V75 5  // +/-0.75V
#define SM_24B8VIN_GAIN_0V37 6  // +/-0.37V
#define SM_24B8VIN_GAIN_0V18 7  // +/-0.18V

// Sample rate codes, see writeSampleRate()
#define SM_24B8VIN_SR_250 0     // 250 samples/s
#define SM_24B8VIN_SR_500 1     // 500 samples/s
#define SM_24B8VIN_SR_1K 2      // 1000 samples/s
#define SM_24B8VIN_SR_2K 3      // 2000 samples/s
#define SM_24B8VIN_SR_4K 4      // 4000 samples/s
#define SM_24B8VIN_SR_8K 5      // 8000 samples/s

// Save samples commands
#define SM_24B8VIN_SS_CMD_NONE 0
#define SM_24B8VIN_SS_CMD_START_SAVE 1
#define SM_24B8VIN_SS_CMD_START_LOOK_FOR_TH 2

// Save samples status, see readSaveStatus()
#define SM_24B8VIN_SAVE_IDLE 0
#define SM_24B8VIN_SAVE_CHECKING_THRESHOLD 1
#define SM_24B8VIN_SAVE_SAVING 2

#define SM_24B8VIN_SAVE_MIN_SAMPLES 100
#define SM_24B8VIN_SAVE_MAX_SAMPLES 6000

enum
{
	SM_24B8VIN_I2C_MEM_LEDS, // 8X leds
	SM_24B8VIN_I2C_MEM_LED_SET,
	SM_24B8VIN_I2C_MEM_LED_CLR,

	SM_24B8VIN_I2C_U_IN_VAL1_ADD, //8x floating point values expressed in Volts

	SM_24B8VIN_I2C_GAIN_CH1 = SM_24B8VIN_I2C_U_IN_VAL1_ADD
		+ SM_24B8VIN_U_IN_CH_NO * SM_24B8VIN_ANALOG_VAL_SIZE, // 8x gain codes [0..7]

	SM_24B8VIN_I2C_MEM_SR_SEL = SM_24B8VIN_I2C_GAIN_CH1 + SM_24B8VIN_U_IN_CH_NO, // sample rate code [0..5]

	SM_24B8VIN_I2C_MEM_DIAG_TEMPERATURE_ADD,
	SM_24B8VIN_I2C_MEM_DIAG_RASP_V_ADD,
	SM_24B8VIN_I2C_MEM_DIAG_RASP_V,
	SM_24B8VIN_I2C_MEM_DIAG_RASP_V1,

	SM_24B8VIN_I2C_RTC_YEAR_ADD,
	SM_24B8VIN_I2C_RTC_MONTH_ADD,
	SM_24B8VIN_I2C_RTC_DAY_ADD,
	SM_24B8VIN_I2C_RTC_HOUR_ADD,
	SM_24B8VIN_I2C_RTC_MINUTE_ADD,
	SM_24B8VIN_I2C_RTC_SECOND_ADD,
	SM_24B8VIN_I2C_RTC_SET_YEAR_ADD,
	SM_24B8VIN_I2C_RTC_SET_MONTH_ADD,
	SM_24B8VIN_I2C_RTC_SET_DAY_ADD,
	SM_24B8VIN_I2C_RTC_SET_HOUR_ADD,
	SM_24B8VIN_I2C_RTC_SET_MINUTE_ADD,
	SM_24B8VIN_I2C_RTC_SET_SECOND_ADD,
	SM_24B8VIN_I2C_RTC_CMD_ADD,

	SM_24B8VIN_I2C_MEM_WDT_RESET_ADD,
	SM_24B8VIN_I2C_MEM_WDT_INTERVAL_SET_ADD,
	SM_24B8VIN_I2C_MEM_WDT_INTERVAL_GET_ADD = SM_24B8VIN_I2C_MEM_WDT_INTERVAL_SET_ADD + 2,
	SM_24B8VIN_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD = SM_24B8VIN_I2C_MEM_WDT_INTERVAL_GET_ADD + 2,
	SM_24B8VIN_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD = SM_24B8VIN_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD + 2,
	SM_24B8VIN_I2C_MEM_WDT_RESET_COUNT_ADD = SM_24B8VIN_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD + 2,
	SM_24B8VIN_I2C_MEM_WDT_CLEAR_RESET_COUNT_ADD = SM_24B8VIN_I2C_MEM_WDT_RESET_COUNT_ADD + 2,
	SM_24B8VIN_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD,
	SM_24B8VIN_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD = SM_24B8VIN_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD + 4,
	SM_24B8VIN_I2C_MEM_BUTTON = SM_24B8VIN_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD + 4,

	SM_24B8VIN_I2C_MODBUS_SETINGS_ADD,

	SM_24B8VIN_I2C_MEM_CALIB_VALUE = SM_24B8VIN_I2C_MODBUS_SETINGS_ADD + SM_24B8VIN_MODBUS_SETTINGS_SIZE_B,
	SM_24B8VIN_I2C_MEM_CALIB_CHANNEL = SM_24B8VIN_I2C_MEM_CALIB_VALUE + 4,
	SM_24B8VIN_I2C_MEM_CALIB_KEY, //set calib point -> 0xaa; reset calibration on the channel -> 0x55
	SM_24B8VIN_I2C_MEM_CALIB_STATUS,
	SM_24B8VIN_I2C_MEM_CLOCK_SET,
	SM_24B8VIN_I2C_MEM_SYNC_SOURCE,
	SM_24B8VIN_I2C_MEM_SYNC_CMD,

	SM_24B8VIN_I2C_MEM_SAVE_CH,
	SM_24B8VIN_I2C_MEM_SAVE_N_SMAPLES,
	SM_24B8VIN_I2C_MEM_SAVE_THRESHOLD = SM_24B8VIN_I2C_MEM_SAVE_N_SMAPLES + 2,
	SM_24B8VIN_I2C_MEM_SAVE_STATUS = SM_24B8VIN_I2C_MEM_SAVE_THRESHOLD + 4,
	SM_24B8VIN_I2C_MEM_SAVE_CMD,

	SM_24B8VIN_I2C_MEM_SAVE_FIFO,
	SM_24B8VIN_I2C_MEM_SAVE_FIFO_LEVEL = SM_24B8VIN_I2C_MEM_SAVE_FIFO + 4,
	SM_24B8VIN_I2C_MEM_SAVE_FIFO_STATUS = SM_24B8VIN_I2C_MEM_SAVE_FIFO_LEVEL + 2,

	SM_24B8VIN_I2C_MEM_UPDATE_ADD = 0xaa,

	SM_24B8VIN_I2C_MEM_REVISION_HW_MAJOR_ADD = 251,
	SM_24B8VIN_I2C_MEM_REVISION_HW_MINOR_ADD,
	SM_24B8VIN_I2C_MEM_REVISION_MAJOR_ADD,
	SM_24B8VIN_I2C_MEM_REVISION_MINOR_ADD,
	SM_24B8VIN_SLAVE_BUFF_SIZE = 255,
};

/*!
 * @brief SM_24B8VIN class
 */
class SM_24B8VIN
{
public:
	/*!
	 * @brief Class constructor.
	 * @param stack - stack level set from the DIP switches on the card [0..7]
	 * @param wire - I2C bus to use (default Wire)
	 */
	SM_24B8VIN(uint8_t stack = 0, TwoWire *wire = &Wire);

	/*!
	 * @brief Check card presence (reads the firmware version register).
	 * @param initWire - call wire->begin() first; pass false if you already
	 *        started the bus yourself (e.g. Wire.begin(sda, scl) on ESP32)
	 * @return Returns true if the card is detected
	 */
	bool begin(bool initWire = true);

	/*!
	 * @brief Return card existence status
	 * @return Returns true if the card is present
	 */
	bool isAlive();

	/*!
	 * @brief Read one analog input
	 * @param channel - input channel 1..8 as printed on the card
	 * @param volts - pointer to store the input voltage in volts
	 * @return Returns true if successful
	 */
	bool readVoltage(uint8_t channel, float *volts);

	/*!
	 * @brief Set the gain (full scale) of one input
	 * @param channel - input channel 1..8
	 * @param gain - gain code [0..7]: 0: +/-24V, 1: +/-12V, 2: +/-6V, 3: +/-3V,
	 *        4: +/-1.5V, 5: +/-0.75V, 6: +/-0.37V, 7: +/-0.18V
	 *        (SM_24B8VIN_GAIN_24V .. SM_24B8VIN_GAIN_0V18)
	 * @return Returns true if successful
	 */
	bool writeGain(uint8_t channel, uint8_t gain);

	/*!
	 * @brief Read the gain code of one input
	 * @param channel - input channel 1..8
	 * @return gain code [0..7] (see writeGain()) or -1 on error
	 */
	int readGain(uint8_t channel);

	/*!
	 * @brief Set the ADC sample rate (all channels)
	 * @param code - [0..5]: 0: 250Hz, 1: 500Hz, 2: 1kHz, 3: 2kHz, 4: 4kHz, 5: 8kHz
	 *        (SM_24B8VIN_SR_250 .. SM_24B8VIN_SR_8K)
	 * @return Returns true if successful
	 */
	bool writeSampleRate(uint8_t code);

	/*!
	 * @brief Read the ADC sample rate
	 * @return sample rate in Hz (250..8000) or -1 on error
	 */
	long readSampleRate();

	/*!
	 * @brief Turn one general purpose LED on or off
	 * @param led - LED number 1..8
	 * @param val - true: on
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t led, bool val);

	/*!
	 * @brief Write all LEDs as an 8 bits bitmap (bit0 = LED 1)
	 * @param val - the bitmap of the LEDs states
	 * @return Returns true if successful
	 */
	bool writeLed(uint8_t val);

	/*!
	 * @brief Read one LED state
	 * @param led - LED number 1..8
	 * @return true if the LED is on, false if off or on error
	 */
	bool readLed(uint8_t led);

	/*!
	 * @brief Read all LEDs as an 8 bits bitmap (bit0 = LED 1)
	 * @return the bitmap [0..255] or -1 on error
	 */
	int readLed();

	/*!
	 * @brief Read the card real time clock
	 * @param year - pointer to store the year [0..99] (2000..2099)
	 * @param month - pointer to store the month [1..12]
	 * @param day - pointer to store the day [1..31]
	 * @param hour - pointer to store the hour [0..23]
	 * @param minute - pointer to store the minute [0..59]
	 * @param second - pointer to store the second [0..59]
	 * @return Returns true if successful
	 */
	bool readRTC(uint8_t *year, uint8_t *month, uint8_t *day, uint8_t *hour,
		uint8_t *minute, uint8_t *second);

	/*!
	 * @brief Set the card real time clock
	 * @param year - [0..99] (2000..2099)
	 * @param month - [1..12]
	 * @param day - [1..31]
	 * @param hour - [0..23]
	 * @param minute - [0..59]
	 * @param second - [0..59]
	 * @return Returns true if successful
	 */
	bool writeRTC(uint8_t year, uint8_t month, uint8_t day, uint8_t hour,
		uint8_t minute, uint8_t second);

	/*!
	 * @brief Configure the on-card sample saving: channel, number of samples
	 *        and the trigger threshold used by saveStart(false)
	 * @param channel - input channel 1..8
	 * @param samples - number of samples to save [100..6000]
	 * @param threshold - trigger level in volts
	 * @return Returns true if successful
	 */
	bool writeSaveConfig(uint8_t channel, uint16_t samples, float threshold);

	/*!
	 * @brief Read the on-card sample saving configuration
	 * @param channel - pointer to store the input channel
	 * @param samples - pointer to store the number of samples
	 * @param threshold - pointer to store the trigger level in volts
	 * @return Returns true if successful
	 */
	bool readSaveConfig(uint8_t *channel, uint16_t *samples, float *threshold);

	/*!
	 * @brief Start saving samples into the card FIFO
	 * @param immediate - true: start now; false: start when the input reaches
	 *        the threshold set with writeSaveConfig()
	 * @return Returns true if successful
	 */
	bool saveStart(bool immediate);

	/*!
	 * @brief Read the sample saving status
	 * @return SM_24B8VIN_SAVE_IDLE, SM_24B8VIN_SAVE_CHECKING_THRESHOLD,
	 *         SM_24B8VIN_SAVE_SAVING, or -1 on error
	 */
	int readSaveStatus();

	/*!
	 * @brief Read the FIFO level (number of saved samples not yet read)
	 * @return number of samples or -1 on error
	 */
	long readFifoLevel();

	/*!
	 * @brief Read the oldest sample from the FIFO and advance to the next one
	 * @param volts - pointer to store the sample in volts
	 * @return Returns true if successful
	 */
	bool readFifo(float *volts);

	/*!
	 * @brief Calibrate one input. Calibration is done in two points: apply a
	 *        known voltage to the input and send that value with this function.
	 *        A wrong value miscalibrates the card; use calibVoltageReset() to
	 *        return to the factory calibration.
	 * @param channel - input channel 1..8
	 * @param value - the voltage applied to the input, in volts
	 * @return Returns true if successful
	 */
	bool calibVoltage(uint8_t channel, float value);

	/*!
	 * @brief Reset the calibration of one input
	 * @param channel - input channel 1..8
	 * @return Returns true if successful
	 */
	bool calibVoltageReset(uint8_t channel);

	/*!
	 * @brief Read the status of the last calibration operation
	 * @return SM_24B8VIN_CALIB_IN_PROGRESS, SM_24B8VIN_CALIB_DONE,
	 *         SM_24B8VIN_CALIB_ERROR, or -1 on read error
	 */
	int readCalibStatus();

	/*!
	 * @brief Read the card firmware version
	 * @param major - pointer to store the major version
	 * @param minor - pointer to store the minor version
	 * @return Returns true if successful
	 */
	bool readFirmwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Read the card CPU temperature
	 * @return temperature in degrees Celsius, -273 on error
	 */
	int readCpuTemperature();

	/*!
	 * @brief Read the card power source voltage
	 * @return voltage in volts, negative on error
	 */
	float readPowerVoltage();

	/*!
	 * @brief Reload the card watchdog timer (must be called before the period
	 *        expires); enables the watchdog if it is disabled
	 * @return Returns true if successful
	 */
	bool wdtReload();

	/*!
	 * @brief Set the watchdog period
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetPeriod();

	/*!
	 * @brief Set the watchdog initial period, loaded after power-up to give the host time to boot
	 * @param period - seconds [1..65535]
	 * @return Returns true if successful
	 */
	bool wdtSetInitPeriod(uint16_t period);

	/*!
	 * @brief Read the watchdog initial period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetInitPeriod();

	/*!
	 * @brief Set how long the power stays off when the watchdog expires
	 * @param period - seconds [1..1048576]
	 * @return Returns true if successful
	 */
	bool wdtSetOffPeriod(uint32_t period);

	/*!
	 * @brief Read the watchdog power off period
	 * @return period in seconds or -1 on error
	 */
	long wdtGetOffPeriod();

	/*!
	 * @brief Read how many times the watchdog has reset the host
	 * @return reset count or -1 on error
	 */
	long wdtGetResetCount();

	/*!
	 * @brief Clear the watchdog reset counter
	 * @return Returns true if successful
	 */
	bool wdtClearResetCount();

	/*!
	 * @brief Write the RS485 port settings (the card works as a Modbus RTU slave).
	 *        With mode 0 the port is released and the defaults are written
	 *        (38400 baud, 1 stop bit, no parity, address 1); the other
	 *        arguments are then ignored, as in the 24b8vin-rpi driver.
	 * @param mode - 0: disabled, 1: Modbus RTU
	 * @param baud - [1200..115200]
	 * @param stopBits - 1 or 2
	 * @param parity - 0: none, 1 or 2: parity enabled (the 24b8vin-rpi code
	 *        does not say which value is odd and which is even)
	 * @param address - Modbus slave address offset [1..254], added to the stack level
	 * @return Returns true if successful
	 */
	bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
		uint8_t parity, uint8_t address);

	/*!
	 * @brief Read the RS485 port settings
	 * @return Returns true if successful
	 */
	bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits,
		uint8_t *parity, uint8_t *address);

private:
	uint8_t _stack;
	uint8_t _hwAdd;
	bool _detected;
	TwoWire *_wire;
	bool calibSet(uint8_t channel, float value);
	bool calibReset(uint8_t channel);
	int writeBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int readBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int writeByte(uint8_t add, uint8_t value);
	int writeWord(uint8_t add, uint16_t value);
	int writeDWord(uint8_t add, uint32_t value);
	int readByte(uint8_t add, uint8_t *value);
	int readWord(uint8_t add, uint16_t *value);
	int readDWord(uint8_t add, uint32_t *value);
	int readFloat(uint8_t add, float *value);
};

#endif //__SM_24B8VIN__
