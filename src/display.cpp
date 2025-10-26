#include "display.h"
#include <iostream>

//remember, once you create a variable inside header, it's always there and any definition with the type becomes a local var.

  Display::Display() {
    window = { 0 };
    renderer = { 0 };
    key_map[SDLK_1] = 1; 
    key_map[SDLK_2] = 2;
    key_map[SDLK_3] = 3;
    key_map[SDLK_4] = 0xC;
    key_map[SDLK_q] = 4;
    key_map[SDLK_w] = 5;
    key_map[SDLK_e] = 6;
    key_map[SDLK_r] = 0xD;
    key_map[SDLK_a] = 7;
    key_map[SDLK_s] = 8;
    key_map[SDLK_d] = 9;
    key_map[SDLK_f] = 0xE;
    key_map[SDLK_z] = 0xA;
    key_map[SDLK_x] = 0;
    key_map[SDLK_c] = 0xB;
    key_map[SDLK_v] = 0xF;
  }

 /* 
  returns a pointer to a array of 64, but it's a matrix, 
  so you can actually just use pointer arithmetic to go to 
  next row 
  */
bool (*Display::getPixels())[64] { 
  return pixels;
}

bool* Display::getkeys() {
  return keys;
};


int Display::init() {
  if (SDL_Init(SDL_INIT_VIDEO) != 0) { //initialize video
    std::cout << "Error: " << SDL_GetError() << std::endl;
    return 1;
  }
  window = SDL_CreateWindow("Hello", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640, 320, 0);
  renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  return 0;
  } /* init() */


  void Display::clear() {
    for (int i = 0; i < 32; i++) {
      for (int j = 0; j < 64; j++) {
        pixels[i][j] = false;
      }
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Set draw color to black
    SDL_RenderClear(renderer); // Clears window using draw color
  }; /* clear() */

  void Display::poll_events(bool& running) {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_KEYDOWN) {
      keys[key_map[event.key.keysym.sym]] = true;
    }
    if (event.type == SDL_KEYUP) {
      keys[key_map[event.key.keysym.sym]] = false;
    }
    if (event.type == SDL_QUIT) {
      running = false;
    }
  }
}

void Display::draw_frame() {
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);

  for (int y = 0; y < 32; ++y) {
    for (int x = 0; x < 64; ++x) {
      if (pixels[y][x]) {
        draw_pixel(x, y, true);
      }
    }
  }

  SDL_RenderPresent(renderer);
}

  
  void Display::destroy() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
  }; /* destroy() */

  //Have to do this since we shouldn't be able to access renderer from other places
  void Display::draw_pixel(int x, int y, bool b) {
    if (b) {
      SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // white
    }
    else {
      SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // black
    }

    SDL_Rect rectangle;
    rectangle.x = x * 10;
    rectangle.y = y * 10;
    rectangle.w = 10;
    rectangle.h = 10;
    SDL_RenderFillRect(renderer, &rectangle);
    SDL_RenderDrawRect(renderer, &rectangle);

  }; /* draw_pixel() */

//check if you might need constructor next time