#pragma once
#include <stdint.h>
#include <unordered_map>

#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_video.h>
#include <SDL2/SDL_keyboard.h>

#define HEIGHT 32
#define WIDTH 64


class Display {
  public:
  Display();
  bool (*getPixels())[64];
  bool* getkeys();
  int init();
  void clear();
  void draw_pixel(int x, int y, bool b);
  void draw_frame();
  void poll_events(bool&);
  void destroy();


  private:
    bool keys[16] = { false };
    bool pixels[HEIGHT][WIDTH] = { 0 };   // 2D pixel buffer (true = on, false = off)
    SDL_Window* window;
    SDL_Renderer* renderer;
    std::unordered_map<SDL_Keycode, uint8_t> key_map;
};

//check if you might need constructor next time