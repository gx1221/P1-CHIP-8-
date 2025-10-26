#pragma once
#include <stdint.h>
class Memory {
	public:
		//put memory address in hex and read the instruction 
		// using data before the declaration is allowed since c++ reads the entire class
		// using the code.
		uint8_t read(uint16_t addr) const {
			return data[addr]; 
		}

		//put hex mem addr and the opcode to store into address
		void write(uint16_t addr, uint8_t value) { 
			data[addr] = value; 
		}

	private:
		// General memory to hold large amount of instructions
		// and long/short term data. Literally only an array to store instructions
		/* 
		0x000 to 0xFFF
		from 0x050 - 0x0A0 this is storage space for the
		16 built in characters

		0x200-0xFFF Instructions for the emulator will be stored
		starting at 0x200
		*/
		uint8_t data[4096] = { 0 };
};