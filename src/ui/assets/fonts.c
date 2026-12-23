#include "src/ui/assets/fonts.h"
#include <stdlib.h>

static Font fonts[FONT_COUNT];

void fonts_init(void) {
  fonts[FONT_TITLE] = LoadFontEx("assets/fonts/Cinzel-Bold.ttf", 64, NULL, 0);
  fonts[FONT_BODY] =
      LoadFontEx("assets/fonts/Alegreya-Regular.ttf", 32, NULL, 0);
  fonts[FONT_BODY] =
      LoadFontEx("assets/fonts/Alegreya-Regular.ttf", 32, NULL, 0);
  fonts[FONT_UI] = LoadFontEx("assets/fonts/Inter-Regular.ttf", 32, NULL, 0);
}

void fonts_destroy(void) {
  for (int i = 0; i < FONT_COUNT; i++)
    UnloadFont(fonts[i]);
}

Font *font_get(GameFont type) {
  if (type < 0 || type >= FONT_COUNT)
    return NULL;
  return &fonts[type];
}
