#include <SDL3/SDL.h>

#include <cstdint>
#include <vector>

#include "handmade.h"
#include "handmade.cpp"

constexpr int WIDTH = 1280;
constexpr int HEIGHT = 720;

// RGBA pixel buffer.
u32 framebuffer_data[WIDTH * HEIGHT];


int main(int argc, char* argv[]) {

  FrameBuffer framebuffer = {};
  framebuffer.pixels = framebuffer_data;
  framebuffer.width = WIDTH;
  framebuffer.height = HEIGHT;

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }

  SDL_Window* window = SDL_CreateWindow(
      "SDL3 Software Renderer",
      WIDTH,
      HEIGHT,
      SDL_WINDOW_RESIZABLE);

  if (!window) {
    SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

  if (!renderer) {
    SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_Texture* texture = SDL_CreateTexture(
      renderer,
      SDL_PIXELFORMAT_RGBA32,
      SDL_TEXTUREACCESS_STREAMING,
      WIDTH,
      HEIGHT);

  if (!texture) {
    SDL_Log("SDL_CreateTexture failed: %s", SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  bool running = true;
  SDL_Event event;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
    }

    game_update_and_render(&framebuffer, SDL_GetTicks());

    SDL_UpdateTexture(
        texture,
        nullptr,
        framebuffer.pixels,
        WIDTH * 4);

    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
  }

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);

  SDL_Quit();

  return 0;
}

