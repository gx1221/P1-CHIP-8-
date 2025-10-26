#include "chip8.h"
int main() {
    Chip8 emulator;
    emulator.LoadROM("roms/pong.ch8");
    emulator.Run();
    return 0;
}