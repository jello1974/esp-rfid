#ifndef WIEGAND_LOCAL_H
#define WIEGAND_LOCAL_H

#include <Arduino.h>

/*
 * Citire protocol Wiegand inclusa in proiect (nu mai depinde de biblioteca externa).
 *
 * Motiv: `wg.begin(d0, d1, removeParityBits)` nu exista in versiunea curenta a
 * bibliotecii monkeyboard/Wiegand-Protocol-Library-for-Arduino (HEAD) - eroare de compilare
 * "no matching function for call to WIEGAND::begin(int&, int&, bool&)".
 *
 * API folosit de esp-rfid: begin / available / getWiegandType / getCode.
 * Taste: 4 sau 8 biti -> cifra 0-9, ENT = 0x0D, ESC = 0x1B.
 * Carduri: 24..34 biti; cu removeParityBits = true se elimina primul si ultimul bit
 * (26 biti -> 24, 34 biti -> 32).
 */
class WIEGAND
{
public:
	void begin(int pinD0, int pinD1, bool removeParityBits = true);
	bool available();
	unsigned long getCode();
	int getWiegandType();

private:
	unsigned long _code = 0;
	int _type = 0;
	bool _removeParity = true;
};

#endif
