#include "chip8.h"


  int Chip8::set_all() { //you need to initialize everything else before doing the cpu
    Memory* mem_ptr = &memory;
    Display* display_ptr = &display;
    cpu.set_mem(mem_ptr);
    cpu.set_display(display_ptr);
  }
