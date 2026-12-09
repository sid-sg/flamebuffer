#pragma once

#include <stdint.h>

enum { WIDTH = 320, HEIGHT = 240 };

// Draw one frame into a tightly packed buffer of 0x00RRGGBB pixels.
void animation_draw(uint32_t pixels[static WIDTH * HEIGHT],
                    uint64_t elapsed_ms);
