#include <iostream>
#include "cpu.h"

int main() {
  Display display;
  Memory memory;
  CPU cpu;

  cpu.set_mem(&memory);
  cpu.set_display(&display);
  cpu.loadROM("test_roms/Pong.ch8");
  cpu.reset();
  display.init();

  bool running = true;
  while (running) {
    display.poll_events(running); // Handle input and SDL_QUIT
    cpu.Cycle();                 // Emulate a single CPU cycle
    display.draw_frame();         // Draw the updated display
    SDL_Delay(12);               // 60 Hz frame cap
  }

  display.destroy();
  return 0;
}

