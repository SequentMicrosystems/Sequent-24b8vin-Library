#include "SM_24B8VIN.h"
#include <string.h>

#define SM_24B8VIN_OK 0

// Sample rate code to Hz, from 24b8vin-rpi analog.c SR_VAL[]
static const int srVal[6] = {250, 500, 1000, 2000, 4000, 8000};

SM_24B8VIN::SM_24B8VIN(uint8_t stack, TwoWire *wire)
{
	if (stack > 7)
		stack = 7;
	_stack = stack;
	_hwAdd = SM_24B8VIN_SLAVE_OWN_ADDRESS_BASE + stack;
	_detected = false;
	_wire = wire;
}

bool SM_24B8VIN::begin(bool initWire)
{
	uint8_t value = 0;

	if (initWire)
		_wire->begin();
	_detected = false;
	_hwAdd = SM_24B8VIN_SLAVE_OWN_ADDRESS_BASE + _stack;
	// card presence check from 24b8vin-rpi doBoardCheck()
	if (SM_24B8VIN_OK != readByte(SM_24B8VIN_I2C_MEM_REVISION_MAJOR_ADD, &value))
		return false;
	_detected = true;
	return true;
}

bool SM_24B8VIN::isAlive()
{
	return _detected;
}

bool SM_24B8VIN::readVoltage(uint8_t channel, float *volts)
{
	if (volts == NULL)
		return false;
	if (channel < 1 || channel > SM_24B8VIN_U_IN_CH_NO)
		return false;
	return SM_24B8VIN_OK
		== readFloat(SM_24B8VIN_I2C_U_IN_VAL1_ADD + SM_24B8VIN_ANALOG_VAL_SIZE * (channel - 1),
			volts);
}

bool SM_24B8VIN::writeGain(uint8_t channel, uint8_t gain)
{
	if (channel < 1 || channel > SM_24B8VIN_U_IN_CH_NO)
		return false;
	if (gain > 7)
		return false;
	return SM_24B8VIN_OK == writeByte(SM_24B8VIN_I2C_GAIN_CH1 + (channel - 1), gain);
}

int SM_24B8VIN::readGain(uint8_t channel)
{
	uint8_t val = 0;

	if (channel < 1 || channel > SM_24B8VIN_U_IN_CH_NO)
		return -1;
	if (SM_24B8VIN_OK != readByte(SM_24B8VIN_I2C_GAIN_CH1 + (channel - 1), &val))
		return -1;
	return val;
}

bool SM_24B8VIN::writeSampleRate(uint8_t code)
{
	if (code > 5)
		return false;
	return SM_24B8VIN_OK == writeByte(SM_24B8VIN_I2C_MEM_SR_SEL, code);
}

long SM_24B8VIN::readSampleRate()
{
	uint8_t val = 0;

	if (SM_24B8VIN_OK != readByte(SM_24B8VIN_I2C_MEM_SR_SEL, &val))
		return -1;
	if (val > 5)
		val = 5;
	return srVal[val];
}

bool SM_24B8VIN::writeLed(uint8_t led, bool val)
{
	if (led < 1 || led > SM_24B8VIN_LED_CH_NO)
		return false;
	if (val)
		return SM_24B8VIN_OK == writeByte(SM_24B8VIN_I2C_MEM_LED_SET, led);
	return SM_24B8VIN_OK == writeByte(SM_24B8VIN_I2C_MEM_LED_CLR, led);
}

bool SM_24B8VIN::writeLed(uint8_t val)
{
	return SM_24B8VIN_OK == writeByte(SM_24B8VIN_I2C_MEM_LEDS, val);
}

bool SM_24B8VIN::readLed(uint8_t led)
{
	uint8_t val = 0;

	if (led < 1 || led > SM_24B8VIN_LED_CH_NO)
		return false;
	if (SM_24B8VIN_OK != readByte(SM_24B8VIN_I2C_MEM_LEDS, &val))
		return false;
	return (val & (1 << (led - 1))) != 0;
}

int SM_24B8VIN::readLed()
{
	uint8_t val = 0;

	if (SM_24B8VIN_OK != readByte(SM_24B8VIN_I2C_MEM_LEDS, &val))
		return -1;
	return val;
}

bool SM_24B8VIN::readRTC(uint8_t *year, uint8_t *month, uint8_t *day,
	uint8_t *hour, uint8_t *minute, uint8_t *second)
{
	uint8_t buff[6];

	if (year == NULL || month == NULL || day == NULL || hour == NULL
		|| minute == NULL || second == NULL)
		return false;
	if (SM_24B8VIN_OK != readBuff(SM_24B8VIN_I2C_RTC_YEAR_ADD, buff, 6))
		return false;
	*year = buff[0];
	*month = buff[1];
	*day = buff[2];
	*hour = buff[3];
	*minute = buff[4];
	*second = buff[5];
	return true;
}

bool SM_24B8VIN::writeRTC(uint8_t year, uint8_t month, uint8_t day,
	uint8_t hour, uint8_t minute, uint8_t second)
{
	uint8_t buff[7];

	if (month < 1 || month > 12)
		return false;
	if (day < 1 || day > 31)
		return false;
	if (year > 99)
		return false;
	if (hour > 23)
		return false;
	if (minute > 59)
		return false;
	if (second > 59)
		return false;
	buff[0] = year;
	buff[1] = month;
	buff[2] = day;
	buff[3] = hour;
	buff[4] = minute;
	buff[5] = second;
	buff[6] = SM_24B8VIN_CALIBRATION_KEY; // written to I2C_RTC_CMD_ADD
	return SM_24B8VIN_OK == writeBuff(SM_24B8VIN_I2C_RTC_SET_YEAR_ADD, buff, 7);
}

/*
 * Save configuration block, 7 bytes from I2C_MEM_SAVE_CH:
 * channel (1 byte), samples (uint16), threshold (float, volts).
 */
bool SM_24B8VIN::writeSaveConfig(uint8_t channel, uint16_t samples,
	float threshold)
{
	uint8_t buff[7];
	uint32_t raw = 0;

	if (channel < 1 || channel > SM_24B8VIN_U_IN_CH_NO)
		return false;
	if (samples < SM_24B8VIN_SAVE_MIN_SAMPLES || samples > SM_24B8VIN_SAVE_MAX_SAMPLES)
		return false;
	buff[0] = channel;
	buff[1] = (uint8_t)(samples & 0xff);
	buff[2] = (uint8_t)(samples >> 8);
	memcpy(&raw, &threshold, 4);
	for (uint8_t i = 0; i < 4; i++)
		buff[3 + i] = (uint8_t)((raw >> (8 * i)) & 0xff);
	return SM_24B8VIN_OK == writeBuff(SM_24B8VIN_I2C_MEM_SAVE_CH, buff, 7);
}

bool SM_24B8VIN::readSaveConfig(uint8_t *channel, uint16_t *samples,
	float *threshold)
{
	uint8_t buff[7];
	uint32_t raw = 0;

	if (channel == NULL || samples == NULL || threshold == NULL)
		return false;
	if (SM_24B8VIN_OK != readBuff(SM_24B8VIN_I2C_MEM_SAVE_CH, buff, 7))
		return false;
	*channel = buff[0];
	*samples = (uint16_t)buff[1] | ((uint16_t)buff[2] << 8);
	raw = (uint32_t)buff[3] | ((uint32_t)buff[4] << 8)
		| ((uint32_t)buff[5] << 16) | ((uint32_t)buff[6] << 24);
	memcpy(threshold, &raw, 4);
	return true;
}

bool SM_24B8VIN::saveStart(bool immediate)
{
	uint8_t cmd = SM_24B8VIN_SS_CMD_START_LOOK_FOR_TH;

	if (immediate)
		cmd = SM_24B8VIN_SS_CMD_START_SAVE;
	return SM_24B8VIN_OK == writeByte(SM_24B8VIN_I2C_MEM_SAVE_CMD, cmd);
}

int SM_24B8VIN::readSaveStatus()
{
	uint8_t val = 0;

	if (SM_24B8VIN_OK != readByte(SM_24B8VIN_I2C_MEM_SAVE_STATUS, &val))
		return -1;
	return val;
}

long SM_24B8VIN::readFifoLevel()
{
	uint16_t val = 0;

	if (SM_24B8VIN_OK != readWord(SM_24B8VIN_I2C_MEM_SAVE_FIFO_LEVEL, &val))
		return -1;
	return (long)val;
}

bool SM_24B8VIN::readFifo(float *volts)
{
	if (volts == NULL)
		return false;
	return SM_24B8VIN_OK == readFloat(SM_24B8VIN_I2C_MEM_SAVE_FIFO, volts);
}

bool SM_24B8VIN::calibSet(uint8_t channel, float value)
{
	uint8_t buff[6];
	uint32_t raw = 0;

	memcpy(&raw, &value, 4);
	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((raw >> (8 * i)) & 0xff);
	buff[4] = channel;
	buff[5] = SM_24B8VIN_CALIBRATION_KEY;
	return SM_24B8VIN_OK == writeBuff(SM_24B8VIN_I2C_MEM_CALIB_VALUE, buff, 6);
}

bool SM_24B8VIN::calibReset(uint8_t channel)
{
	uint8_t buff[2];

	buff[0] = channel;
	buff[1] = SM_24B8VIN_RESET_CALIBRATION_KEY;
	return SM_24B8VIN_OK == writeBuff(SM_24B8VIN_I2C_MEM_CALIB_CHANNEL, buff, 2);
}

bool SM_24B8VIN::calibVoltage(uint8_t channel, float value)
{
	if (channel < 1 || channel > SM_24B8VIN_U_IN_CH_NO)
		return false;
	return calibSet(SM_24B8VIN_CALIB_U_IN_CH1 + (channel - 1), value);
}

bool SM_24B8VIN::calibVoltageReset(uint8_t channel)
{
	if (channel < 1 || channel > SM_24B8VIN_U_IN_CH_NO)
		return false;
	return calibReset(SM_24B8VIN_CALIB_U_IN_CH1 + (channel - 1));
}

int SM_24B8VIN::readCalibStatus()
{
	uint8_t val = 0;

	if (SM_24B8VIN_OK != readByte(SM_24B8VIN_I2C_MEM_CALIB_STATUS, &val))
		return -1;
	return val;
}

bool SM_24B8VIN::readFirmwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_24B8VIN_OK != readBuff(SM_24B8VIN_I2C_MEM_REVISION_MAJOR_ADD, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

int SM_24B8VIN::readCpuTemperature()
{
	uint8_t val = 0;

	if (SM_24B8VIN_OK != readByte(SM_24B8VIN_I2C_MEM_DIAG_TEMPERATURE_ADD, &val))
		return -273;
	return val;
}

float SM_24B8VIN::readPowerVoltage()
{
	uint16_t val = 0;

	// signed millivolts right after the temperature byte, as in 24b8vin-rpi doBoard()
	if (SM_24B8VIN_OK != readWord(SM_24B8VIN_I2C_MEM_DIAG_RASP_V_ADD, &val))
		return -1;
	return (int16_t)val / (float)SM_24B8VIN_VOLT_TO_MILIVOLT;
}

bool SM_24B8VIN::wdtReload()
{
	return SM_24B8VIN_OK
		== writeByte(SM_24B8VIN_I2C_MEM_WDT_RESET_ADD, SM_24B8VIN_WDT_RESET_SIGNATURE);
}

bool SM_24B8VIN::wdtSetPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_24B8VIN_OK == writeWord(SM_24B8VIN_I2C_MEM_WDT_INTERVAL_SET_ADD, period);
}

long SM_24B8VIN::wdtGetPeriod()
{
	uint16_t val = 0;

	if (SM_24B8VIN_OK != readWord(SM_24B8VIN_I2C_MEM_WDT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_24B8VIN::wdtSetInitPeriod(uint16_t period)
{
	if (period == 0)
		return false;
	return SM_24B8VIN_OK
		== writeWord(SM_24B8VIN_I2C_MEM_WDT_INIT_INTERVAL_SET_ADD, period);
}

long SM_24B8VIN::wdtGetInitPeriod()
{
	uint16_t val = 0;

	if (SM_24B8VIN_OK != readWord(SM_24B8VIN_I2C_MEM_WDT_INIT_INTERVAL_GET_ADD, &val))
		return -1;
	return val;
}

bool SM_24B8VIN::wdtSetOffPeriod(uint32_t period)
{
	if (period == 0 || period > SM_24B8VIN_WDT_MAX_OFF_INTERVAL_S)
		return false;
	return SM_24B8VIN_OK
		== writeDWord(SM_24B8VIN_I2C_MEM_WDT_POWER_OFF_INTERVAL_SET_ADD, period);
}

long SM_24B8VIN::wdtGetOffPeriod()
{
	uint32_t val = 0;

	if (SM_24B8VIN_OK
		!= readDWord(SM_24B8VIN_I2C_MEM_WDT_POWER_OFF_INTERVAL_GET_ADD, &val))
		return -1;
	return (long)val;
}

long SM_24B8VIN::wdtGetResetCount()
{
	uint16_t val = 0;

	if (SM_24B8VIN_OK != readWord(SM_24B8VIN_I2C_MEM_WDT_RESET_COUNT_ADD, &val))
		return -1;
	return val;
}

bool SM_24B8VIN::wdtClearResetCount()
{
	return SM_24B8VIN_OK
		== writeByte(SM_24B8VIN_I2C_MEM_WDT_CLEAR_RESET_COUNT_ADD,
			SM_24B8VIN_WDT_RESET_COUNT_SIGNATURE);
}

/*
 * The card stores the settings as a packed 5 byte bit-field structure:
 * baud:24, mode:4, parity:2, stopBits:2, address:8 (LSB first).
 * It is packed by hand so it does not depend on the compiler bit-field layout.
 */
bool SM_24B8VIN::writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
	uint8_t parity, uint8_t address)
{
	uint8_t buff[5];

	if (mode == 0)
	{
		// disable Modbus and free the RS485 port, defaults from 24b8vin-rpi
		baud = 38400;
		parity = 0;
		stopBits = 1;
		address = 1;
	}
	else
	{
		mode = 1; // any non-zero mode selects Modbus RTU, as in 24b8vin-rpi
		if (address < 1 || address > 254)
			return false;
		if (baud > 115200 || baud < 1200)
			return false;
		if (stopBits < 1 || stopBits > 2)
			return false;
		if (parity > 2)
			return false;
	}
	buff[0] = (uint8_t)(baud & 0xff);
	buff[1] = (uint8_t)((baud >> 8) & 0xff);
	buff[2] = (uint8_t)((baud >> 16) & 0xff);
	buff[3] = (mode & 0x0f) | ((parity & 0x03) << 4) | ((stopBits & 0x03) << 6);
	buff[4] = address;
	return SM_24B8VIN_OK == writeBuff(SM_24B8VIN_I2C_MODBUS_SETINGS_ADD, buff, 5);
}

bool SM_24B8VIN::readRS485Config(uint8_t *mode, uint32_t *baud,
	uint8_t *stopBits, uint8_t *parity, uint8_t *address)
{
	uint8_t buff[5];

	if (mode == NULL || baud == NULL || stopBits == NULL || parity == NULL
		|| address == NULL)
		return false;
	if (SM_24B8VIN_OK != readBuff(SM_24B8VIN_I2C_MODBUS_SETINGS_ADD, buff, 5))
		return false;
	*baud = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16);
	*mode = buff[3] & 0x0f;
	*parity = (buff[3] >> 4) & 0x03;
	*stopBits = (buff[3] >> 6) & 0x03;
	*address = buff[4];
	return true;
}

/*
 ***************** I2C access functions ****************************
 * Multi-byte values are little endian, as on the card.
 */
int SM_24B8VIN::writeBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	for (uint8_t i = 0; i < size; i++)
		_wire->write(buff[i]);
	return _wire->endTransmission();
}

int SM_24B8VIN::readBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	if (buff == NULL)
		return -1;
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	if (_wire->endTransmission() != 0)
		return -1;
	_wire->requestFrom(_hwAdd, size);
	if (_wire->available() < size)
		return -1;
	for (uint8_t i = 0; i < size; i++)
		buff[i] = _wire->read();
	return 0;
}

int SM_24B8VIN::writeByte(uint8_t add, uint8_t value)
{
	return writeBuff(add, &value, 1);
}

int SM_24B8VIN::writeWord(uint8_t add, uint16_t value)
{
	uint8_t buff[2];

	buff[0] = (uint8_t)(value & 0xff);
	buff[1] = (uint8_t)(value >> 8);
	return writeBuff(add, buff, 2);
}

int SM_24B8VIN::writeDWord(uint8_t add, uint32_t value)
{
	uint8_t buff[4];

	for (uint8_t i = 0; i < 4; i++)
		buff[i] = (uint8_t)((value >> (8 * i)) & 0xff);
	return writeBuff(add, buff, 4);
}

int SM_24B8VIN::readByte(uint8_t add, uint8_t *value)
{
	return readBuff(add, value, 1);
}

int SM_24B8VIN::readWord(uint8_t add, uint16_t *value)
{
	uint8_t buff[2];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 2))
		return -1;
	*value = (uint16_t)buff[0] | ((uint16_t)buff[1] << 8);
	return 0;
}

int SM_24B8VIN::readDWord(uint8_t add, uint32_t *value)
{
	uint8_t buff[4];

	if (value == NULL)
		return -1;
	if (0 != readBuff(add, buff, 4))
		return -1;
	*value = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16) | ((uint32_t)buff[3] << 24);
	return 0;
}

int SM_24B8VIN::readFloat(uint8_t add, float *value)
{
	uint32_t raw = 0;

	if (value == NULL)
		return -1;
	if (0 != readDWord(add, &raw))
		return -1;
	memcpy(value, &raw, 4);
	return 0;
}
