#pragma once

#include <raylib.h>

void draw_wrapped_text(const char *text, Vector2 position, float max_width,
                       float font_size, float spacing, Color color);
