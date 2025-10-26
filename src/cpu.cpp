#include "cpu.h"




void CPU::set_mem(Memory* memory) {
	assert(memory);
	main_memory = memory; //pointer to pointer
	for (int i = 0; i < 80; i++) {
    memory->write((0x000 + i), fontset[i]); //load font set into memory
} 
}

void CPU::set_display(Display* display) {
	assert(display);
	main_display = display;
}

void CPU::loadROM(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "Failed to open ROM: " << filename << std::endl;
        return;
    }

    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<char> buffer(size);
    if (!file.read(buffer.data(), size)) {
        std::cerr << "Failed to read ROM." << std::endl;
        return;
    }

    // Load into memory starting at 0x200
    for (int i = 0; i < size; ++i) {
        main_memory->write(0x200 + i, static_cast<uint8_t>(buffer[i]));
    }

    file.close();
}


//get opcode 
uint16_t CPU::fetch() {
	assert(main_memory);
	// 16 bits. shift first 8 bits to left, then fill in second 8 bits
	// also using -> because remember that we have a pointer
	uint16_t opcode = (main_memory->read(PC) << 8) | main_memory->read(PC + 1);
	PC = PC + 2;
	assert(PC < 4096);
	return opcode;
}; /* fetch() */

void CPU::updateTimers() {
	auto now = std::chrono::high_resolution_clock::now();
	if (now - last_timer_tick >= std::chrono::milliseconds(16)) {
		if (delayTimer > 0) delayTimer--;
		if (soundTimer > 0) soundTimer--;
		last_timer_tick = now;
	}
}

void CPU::reset() {
	PC = 0x200;
}

void CPU::Cycle() {
	uint16_t code = fetch();
	decode_and_execute(code);
	updateTimers();
}; //fetch decode execute


void CPU::push(uint16_t address) {
	assert(stack);
	stack[SP] = PC;
	++SP;
	PC = address;
};

void CPU::pop() {
	assert(stack);
	--SP;
	PC = stack[SP];
};

void CPU::old_chip(bool boolean) {
	if (boolean) {
		shift_old = false;
	}
	else {
		shift_old = true;
	}
}

		
		
	

void CPU::decode_and_execute(uint16_t opcode) {
	uint16_t addr = (opcode & 0x0FFF); //get NNN
	uint8_t x = (addr & 0x0F00) >> 8;
	switch (opcode & 0xF000) { // First 4 bits (first hex) determine opcode family. Other 12 bits are addresses or parameters F is 1111 0000 0000 0000
		
		case 0x0000: { 
			switch (opcode & 0x00FF) { //F is 1 and 0 is 0 when doing bitwise operations with hex
				case 0x00E0: {
					// Clear screen
					main_display->clear();
					break;
				}

				case 0x00EE: {
					//return
					pop(); 
					break;
				}
			}
			break;
		}

		case 0x1000: { // 1NNN jump to addr NNN
			PC = addr;  //set PC to NNN
			break;
		}
			
		case 0x2000: {// 2NNN call subroutine at NNN
			push(addr);
			break;
		}

		case 0x3000: {// 3XNN skip instruction if Vx == NN
			uint16_t NN = (addr & 0x00FF);
			if (V[x] == NN) {
				PC += 2;
			}
			break;
		}

		case 0x4000: {// 4XNN	Skip next instruction if Vx != NN
			uint16_t NN = (addr & 0x00FF);
			if (V[x] != NN) {
				PC += 2;
			}
			break;
		}
		
		case 0x5000: {// 5XY0	Skip next instruction if Vx == Vy
			uint16_t Vx = V[x];
			uint16_t Vy = V[(addr & 0x00F0) >> 4];
			if (Vx == Vy) {
				PC += 2;
			}
			break;
		}

		case 0x6000: {//6XNN	Set Vx = NN
			uint16_t NN = (addr & 0x00FF);
			V[x] = NN;
			break;
		}

		case 0x7000: {//7XNN	Set Vx = Vx + NN (add without carry)
			uint16_t NN = (addr & 0x00FF);
			V[x] = V[x] + NN;
			break;
		}

		case 0x8000: {//8XYN	Arithmetic and logic operations on registers (like Vx = Vy, `Vx
			uint8_t y = (addr & 0x00F0) >> 4;

			switch(opcode & 0xF00F){

				case 0x8000: {// set Vx to Vy
					V[x] = V[y];
					break;
				}

				case 0x8001: {// Logical OR Vx Vy
					V[x] = (V[x] | V[y]);
					break;
				}

				case 0x8002: {// Logical AND Vx Vy
					V[x] = (V[x] & V[y]);
					break;
				}
				case 0x8003: {// Logical XOR Vx Vy
					V[x] = (V[x] ^ V[y]);
					break;
				}
				case 0x8004: { // Add with carry flag (VF) active
					int int_vx = (int) V[x];
					int int_vy = (int) V[y];

					if ((int_vx + int_vy) > 255) {
						V[x] = V[x] + V[y];
						V[0xF] = 1;
					}
					else {
						V[x] = V[x] + V[y];
					}
					break;
				}
				case 0x8005: {// subtract Vx-Vy
					V[x] = V[x] - V[y]; 
					break;
				}
				case 0x8006: {// shift right
					if (shift_old) {
						V[x] = V[y];
						V[0xF] = (V[x] & 0x01); //get least significant bit
						V[x] = V[x] >> 1; //bitshift right
					}
					else {
						V[0xF] = (V[x] & 0x01); //get least significant bit
						V[x] = V[x] >> 1; //bitshift right
					}
					break;
				}
				case 0x8007: {// subtract Vy-Vx
					V[x] = V[y] - V[x]; 
					break;
				}
				case 0x800E: {// shift left
				if (shift_old) {
					V[x] = V[y];
					V[0xF] = (V[x] & 0x80) >> 7;  // most significant bit
					V[x] = V[x] << 1; //bitshift left
				}
				else {
					V[0xF] = (V[x] & 0x80) >> 7;  // most significant bit
					V[x] = V[x] << 1; //bitshift left
				}
				break;
				}
			break;
		}
		break;
	}

		case 0x9000:{ //9XY0 Skip next instruction if Vx != Vy
			uint16_t Vx = V[x];
			uint16_t Vy = V[(addr & 0x00F0) >> 4];
			if (Vx != Vy) {
				PC += 2;
			}
			break;
		}
			
		case 0xA000:{ //ANNN	Set index register I = NNN
			I = addr;
			break;
		}

		case 0xB000: { //BNNN	Jump to address NNN + V0
			PC = addr + V[0];
			break;
		}

		case 0xC000: {//CXNN	Set Vx = random byte AND NN
			srand(time(0));
			uint8_t random_num = rand() % (opcode & 0x00FF);
			uint8_t bin_rand = random_num & (opcode & 0x00FF);
			V[x] = bin_rand;
			break;
		}
		// Try to do some buffer overflow exceptions if anything comes up later
		case 0xD000: {//DXYN	Draw sprite at (Vx, Vy) with height N
			// Remember that the display coordinates start from 0
			uint16_t Vx = V[x] % 64; // X-coord 64 pixels
			uint16_t Vy = V[(addr & 0x00F0) >> 4] % 32; // Y-coord 32 pixels
			uint16_t n = (addr & 0x000F);
			bool (*pixel_arr)[64] = main_display->getPixels(); //pixel array
			uint8_t pixel_row = 0;
			uint8_t pixel_bit = 0;

			for (int i = 0; i < n; i++) {
				pixel_row = main_memory->read(I+i); //read memory at Index register. gives a uint8_t
				for (int j = 0; j < 8; j++) {
					pixel_bit = ((pixel_row >> (7-j)) & 0x0001); // get biggest bit to smallest bit
					int x_coord = (Vx + j) % 64;
       	  int y_coord = (Vy + i) % 32; 

					if (pixel_bit == 1) {
            if (pixel_arr[y_coord][x_coord]) {
                V[0xF] = 1; // collision
            }
            pixel_arr[y_coord][x_coord] ^= 1;
        	}
					main_display->draw_pixel(x_coord, y_coord, pixel_arr[y_coord][x_coord]); 
				}
			}
		}
		break;

		
		case 0xE000: {
			switch(opcode & 0xF0FF)
				case 0xE09E: { //EX9E	Skip next instruction if key with value Vx is pressed
					uint16_t Vx = V[x];
					bool* keys = main_display->getkeys();
					if (keys[Vx]) {
						PC += 2;
					}
					break;
				}
				case 0xE0A1: {//EXA1	Skip next instruction if key with value Vx is not pressed 
					uint16_t Vx = V[x];
					bool* keys = main_display->getkeys();
					if (keys[Vx]) {
						PC += 2;
					}
					break; 
				}
			break;
		}

		case 0xF000: { //FXNN	Various instructions like timers, memory, and keyboard (e.g. Vx = delay timer, wait for key, set delay timer, etc.)
			switch(opcode & 0xF0FF) {
				case 0xF007: { // Sets Vx to current value of delay timer
					V[x] = delayTimer;
					break;
				}
				case 0xF015: { // Sets delay timer to value in Vx
					delayTimer = V[x];
					break;
				}
				case 0xF018: { // Sets sound timer to value in Vx
					soundTimer = V[x];
					break;
				}
				case 0xF01E: { // Adds value in Vx to I register
					I += V[x];
					break;
				}
				case 0xF00A: { // Blocks instruction execution until key input
					bool keyPressed = false;
					bool* keys = main_display->getkeys();
					for (int i = 0; i < 16; i++) {
						if (keys[i]) {
							V[x] = i;       // Store the hex value of the key in VX
							keyPressed = true;
							break;
						}
					}
					if (!keyPressed) {
						return;
					}
					break;
				}
				case 0xF029: { // I register set to address of value in Vx
					uint16_t Vx = V[x];
					uint8_t digit = Vx & 0x0F;
					I = 0x000 + (digit * 5);
					break;
				}
				case 0xF033: { // stores decimal representation of register at Vx at I, I+1, and I+2
					uint16_t Vx = V[x];
					uint8_t number = Vx;
					for (int i = 2; i >= 0; i--) {
						main_memory->write(I + i, number % 10);
						number /= 10;
					}
					break;
				}
				case 0xF055: { // Stores registers to memory
					for (int i = 0; i <= x; i++) {
						main_memory->write((I+i), V[i]);
					}
					break;
				}
				case 0xF065: { // Loads registers from memory
					for (int i = 0; i <= x; i++) {
        	V[i] = main_memory->read(I + i); 
					}
				}
				break;
			}
			break;
		}
	default:
		std::cout << "bad instruction" << std::endl;
		break;
	}
}

