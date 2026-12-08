#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_video.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

constexpr int WIDTH = 320;
constexpr int HEIGHT = 240;
constexpr int WINDOW_SCALE = 4;

static uint32_t framebuffer[WIDTH * HEIGHT];

bool put_pixel(int x, int y, uint32_t color);

int main() {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    fprintf(stderr, "SDL init failed: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }

  SDL_Window *window = SDL_CreateWindow("Flamebuffer", WIDTH * WINDOW_SCALE,
                                        HEIGHT * WINDOW_SCALE, 0);
  if (!window) {
    fprintf(stderr, "SDL window creation failed: %s\n", SDL_GetError());
    SDL_Quit();
    return EXIT_FAILURE;
  }

  SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);
  if (!renderer) {
    fprintf(stderr, "SDL renderer creation failed: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_FAILURE;
  }

  SDL_Texture *texture =
      SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888,
                        SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
  if (!texture) {
    fprintf(stderr, "SDL texture creation failed: %s\n", SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_FAILURE;
  }

  SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

  SDL_Event event;

  bool is_running = true;
  int exit_code = EXIT_SUCCESS;

  while (is_running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        is_running = false;
      }
    }

    if (!put_pixel(WIDTH / 2, HEIGHT / 2, 0x00FF00)) {
      fprintf(stderr, "Failed to put pixel at (10, 10)\n");
      exit_code = EXIT_FAILURE;
      goto cleanup;
    }

    const int pitch = WIDTH * (int)sizeof framebuffer[0];

    if (!SDL_UpdateTexture(texture, nullptr, framebuffer, pitch)) {
      fprintf(stderr, "SDL_UpdateTexture failed: %s\n", SDL_GetError());
      exit_code = EXIT_FAILURE;
      goto cleanup;
    }

    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
  }

cleanup:
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return exit_code;
}

bool put_pixel(int x, int y, uint32_t color) {
  if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT) {
    return false;
  }

  framebuffer[y * WIDTH + x] = color;
  return true;
}
