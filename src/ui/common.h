#pragma once

#include "src/ui/assets/fonts.h"
#include <raylib.h>

void draw_wrapped_text(GameFont font_type, const char *text, Vector2 position,
                       float max_width, float font_size, float spacing,
                       Color color);
