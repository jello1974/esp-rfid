#include "WiegandLocal.h"

#define WG_FRAME_GAP_MS 25 // pauza dupa ultimul puls dupa care cadrul se considera complet

static volatile uint64_t wgCardTemp = 0;
static volatile uint8_t wgBitCount = 0;
static volatile uint32_t wgLastPulseMs = 0;

static void ICACHE_RAM_ATTR wgIsrD0()
{
	wgCardTemp = wgCardTemp << 1;
	wgBitCount = wgBitCount + 1;
	wgLastPulseMs = millis();
}

static void ICACHE_RAM_ATTR wgIsrD1()
{
	wgCardTemp = (wgCardTemp << 1) | 1;
	wgBitCount = wgBitCount + 1;
	wgLastPulseMs = millis();
}

void WIEGAND::begin(int pinD0, int pinD1, bool removeParityBits)
{
	_removeParity = removeParityBits;
	noInterrupts();
	wgCardTemp = 0;
	wgBitCount = 0;
	interrupts();
	pinMode(pinD0, INPUT_PULLUP);
	pinMode(pinD1, INPUT_PULLUP);
	attachInterrupt(digitalPinToInterrupt(pinD0), wgIsrD0, FALLING);
	attachInterrupt(digitalPinToInterrupt(pinD1), wgIsrD1, FALLING);
}

// Intoarce true o singura data pentru fiecare cadru valid primit.
bool WIEGAND::available()
{
	uint64_t temp;
	uint8_t bits;

	uint32_t nowMs = millis();

	noInterrupts();
	bits = wgBitCount;
	if (bits == 0 || (uint32_t)(nowMs - wgLastPulseMs) <= WG_FRAME_GAP_MS)
	{
		interrupts();
		return false;
	}
	temp = wgCardTemp;
	wgCardTemp = 0;
	wgBitCount = 0;
	interrupts();

	if (bits == 4)
	{
		unsigned long c = (unsigned long)(temp & 0x0F);
		if (c == 0x0B)
		{
			c = 0x0D; // ENT
		}
		else if (c == 0x0A)
		{
			c = 0x1B; // ESC
		}
		_code = c;
		_type = 4;
		return true;
	}

	if (bits == 8)
	{
		// tastatura pe 8 biti: nibble-ul de sus este negatul celui de jos
		uint8_t high = (temp & 0xF0) >> 4;
		uint8_t low = temp & 0x0F;
		if (low != ((~high) & 0x0F))
		{
			return false; // date invalide
		}
		unsigned long c = low;
		if (low == 0x0B)
		{
			c = 0x0D; // ENT
		}
		else if (low == 0x0A)
		{
			c = 0x1B; // ESC
		}
		_code = c;
		_type = 8;
		return true;
	}

	if (bits >= 24 && bits <= 34)
	{
		uint64_t code = temp;
		if (_removeParity && bits > 2)
		{
			code = (temp >> 1) & ((1ULL << (bits - 2)) - 1);
		}
		_code = (unsigned long)(code & 0xFFFFFFFFUL);
		_type = bits;
		return true;
	}

	return false; // zgomot sau format necunoscut
}

unsigned long WIEGAND::getCode()
{
	return _code;
}

int WIEGAND::getWiegandType()
{
	return _type;
}
