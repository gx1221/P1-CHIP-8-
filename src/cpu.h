#pragma once
#include <assert.h>
#include <cstdlib>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iostream>
#include <stdint.h>
#include <vector>
#include "memory.h"
#include "display.h"
#define STARTING_ADDRESS 0x200

class CPU {
	public:
	  void set_mem(Memory*);
		void set_display(Display*);
		void loadROM(const std::string& filename);
		void Cycle();
		void reset();
		void updateTimers();
		void push(uint16_t address);
		void pop();
		uint16_t fetch();
		void decode_and_execute(uint16_t);
		void old_chip(bool boolean);
	private:
		bool shift_old = false;
		Memory* main_memory;
		Display* main_display;
		// Holds address to memory list
		// The 16 8-bit V registers V0-VF (each register holds values 00 to FF)
		// VF is special, it is a flag to represent an operation's result
		uint8_t V[16] = { 0 };
		
		// Index register to store memory address for use in operations
		uint16_t I = 0; 

		// Program counter. holds memory address of next instruction to execute
		// An opcode is 2 bytes, but a mem addr is 1, so we need to fetch bytes
		// from PC and PC + 1 and connect them, then increment PC by 2 before executing !!!!!!!!
		uint16_t PC = STARTING_ADDRESS;

		// This stack keeps track of order of execution when calling functions
		// Holds 16 different PC values, allowing for one function to
		// call another.

		/* Basically, if you call a function, it will jump to another
		memory location; however it needs to know where to return after
		executing. The stack holds the PC and will return to it
		after its popped out the stack. This allows for 16 layers
		of functions calling each other */
		// in our emulator, we won't actually delete anything, we will just overwrite it the next push
		uint16_t stack[16] = { 0 };

		// The stack pointer only keeps track of the top of the stack 
		// 0 is going to be the bottom and 16 is the top

		/* When something is pushed, the pointer will increment up to 
		give the next available memory location */
		
		/* when popped, pointer will increment down to return to the
		previously saved location. */
		
		uint8_t SP = 0;

		// Timer to deincrement by 60 times per second
		uint8_t delayTimer = 0;

		// same thing as delay, but will produce noise every deincrement
		uint8_t soundTimer = 0;

		const uint8_t fontset[80] = {
			0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
			0x20, 0x60, 0x20, 0x20, 0x70, // 1
			0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
			0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
			0x90, 0x90, 0xF0, 0x10, 0x10, // 4
			0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
			0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
			0xF0, 0x10, 0x20, 0x40, 0x40, // 7
			0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
			0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
			0xF0, 0x90, 0xF0, 0x90, 0x90, // A
			0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
			0xF0, 0x80, 0x80, 0x80, 0xF0, // C
			0xE0, 0x90, 0x90, 0x90, 0xE0, // D
			0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
			0xF0, 0x80, 0xF0, 0x80, 0x80  // F
		};
		std::chrono::high_resolution_clock::time_point last_timer_tick = std::chrono::high_resolution_clock::now();
};