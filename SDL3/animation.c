#include "animation.h"
#include <stdint.h>
#include <stdlib.h>

static uint8_t fire_pixels[FIRE_WIDTH * FIRE_HEIGHT] = {0};

static bool put_pixel(uint32_t *pixels, int x, int y, uint32_t color) {
  if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT) {
    return false;
  }

  pixels[y * WIDTH + x] = color;
  return true;
}

static void clear(uint32_t *pixels, uint32_t color) {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    pixels[i] = color;
  }
}

void fire_set_source(int intensity) {
  for (int x = 0; x < FIRE_WIDTH; x++) {
    fire_pixels[(FIRE_HEIGHT - 1) * FIRE_WIDTH + x] = (uint8_t)intensity;
  }
}

void fire_update() {
  for (int y = 1; y < FIRE_HEIGHT; y++) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
      const int r = rand() % 4;
      const int dest_x = x + 1 - r;
      if (dest_x < 0 || dest_x >= FIRE_WIDTH) {
        continue;
      }

      const int source = y * FIRE_WIDTH + x;
      const int dest = (y - 1) * FIRE_WIDTH + dest_x;
      const int heat = fire_pixels[source];
      const int cooling = r % 2;

      fire_pixels[dest] = (uint8_t)(heat > cooling ? heat - cooling : 0);
    }
  }
}

void fire_render(uint32_t pixels[static WIDTH * HEIGHT]) {
  for (int y = 0; y < FIRE_HEIGHT; y++) {
    for (int x = 0; x < FIRE_WIDTH; x++) {
      uint8_t intensity = fire_pixels[y * FIRE_WIDTH + x];
      put_pixel(pixels, x, y, fire_palette[intensity]);
    }
  }
}

void animation_draw(uint32_t pixels[static WIDTH * HEIGHT],
                    uint64_t elapsed_ms) {

  clear(pixels, 0x000000);

  constexpr uint64_t RISE_INTERVAL_MS = 24;
  constexpr uint64_t HOLD_INTERVAL_MS = 16;
  constexpr uint64_t FADE_INTERVAL_MS = 25;
  constexpr uint64_t HOLD_START_MS = 3000;
  constexpr uint64_t FADE_START_MS = 7000;
  constexpr uint64_t MS_PER_FADE_STEP = 100;
  static uint64_t last_update_ms = 0;

  int source_heat = FIRE_PALETTE_SIZE - 1;
  uint64_t update_interval_ms = RISE_INTERVAL_MS;

  if (elapsed_ms >= FADE_START_MS) {
    update_interval_ms = FADE_INTERVAL_MS;
  } else if (elapsed_ms >= HOLD_START_MS) {
    update_interval_ms = HOLD_INTERVAL_MS;
  }

  // Fade the fire gradually
  if (elapsed_ms >= FADE_START_MS) {
    uint64_t fade_steps = (elapsed_ms - FADE_START_MS) / MS_PER_FADE_STEP;

    if (fade_steps >= FIRE_PALETTE_SIZE - 1) {
      source_heat = 0;
    } else {
      source_heat -= (int)fade_steps;
    }
  }

  fire_set_source(source_heat);

  if (elapsed_ms - last_update_ms >= update_interval_ms) {
    last_update_ms = elapsed_ms;
    fire_update();
  }

  fire_render(pixels);
}
