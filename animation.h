#pragma once

#include <stdint.h>

enum { WIDTH = 320, HEIGHT = 240 };

enum { FIRE_WIDTH = WIDTH, FIRE_HEIGHT = HEIGHT, FIRE_PALETTE_SIZE = 37 };

static uint8_t fire_pixels[FIRE_WIDTH * FIRE_HEIGHT] = {0};

static constexpr uint32_t fire_palette[FIRE_PALETTE_SIZE] = {
    0x000000, 0x1F0707, 0x2F0F07, 0x470F07, 0x571707, 0x671F07, 0x771F07,
    0x8F2707, 0x9F2F07, 0xAF3F07, 0xBF4707, 0xC74707, 0xD74F07, 0xDF5707,
    0xDF5707, 0xD75F07, 0xD75F07, 0xD7670F, 0xD76F0F, 0xD7770F, 0xD77F0F,
    0xDF8717, 0xDF8F17, 0xDF971F, 0xE79F1F, 0xE7A727, 0xEFAF2F, 0xEFB737,
    0xF7BF3F, 0xF7C747, 0xF7CF57, 0xFFD767, 0xFFDF7F, 0xFFE79F, 0xFFEFBF,
    0xFFF7DF, 0xFFFFFF};

// Draw one frame into a tightly packed buffer of 0x00RRGGBB pixels.
void animation_draw(uint32_t pixels[static WIDTH * HEIGHT],
                    uint64_t elapsed_ms);

void fire_set_source(int intensity);

void fire_update();

void fire_render(uint32_t pixels[static WIDTH * HEIGHT]);
