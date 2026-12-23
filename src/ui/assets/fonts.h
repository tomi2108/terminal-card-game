#pragma once

#include <raylib.h>

#define FONT_COUNT 3
typedef enum {
  FONT_TITLE,
  FONT_BODY,
  FONT_UI,
} GameFont;

void fonts_init(void);
void fonts_destroy(void);

Font *font_get(GameFont type);
