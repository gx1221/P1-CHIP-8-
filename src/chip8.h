#pragma once
#include <cstdint>
// not supposed to double include since memory.h is already in cpu.h, but since #pragma once
// apparently stops this, I will just keep it
#include "memory.h"
#include "cpu.h"

class Chip8 {
	public:
		Chip8();
		int set_all();  // Constructor
		void LoadROM(const char* path);  // Load a ROM file
		void cycle(); //chip8 cycle executes the cpu cycle and updates everything
		void Run();                     // Start emulation
	private:
		CPU cpu;
		Memory memory;
		Display display;
		// ... (other registers, display, input, etc.)
};