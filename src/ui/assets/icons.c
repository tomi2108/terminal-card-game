#include "src/ui/assets/icons.h"

#define ICONS 1

static Texture2D icons[ICONS];

void icons_init(void) {
  icons[ICON_SHIELD] = LoadTexture("assets/icons/shield.png");
}

void icons_destroy(void) {
  for (int i = 1; i <= ICONS; i++)
    UnloadTexture(icons[i]);
}

Texture2D *icon_get(Icon icon) { return &icons[icon]; }
