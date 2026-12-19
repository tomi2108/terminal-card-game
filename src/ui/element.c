#include "src/ui/element.h"

static Texture2D icons[8];

void element_icons_init(void) {
  icons[ELEMENT_FIRE] = LoadTexture("assets/icons/elements/fire.png");
  icons[ELEMENT_WATER] = LoadTexture("assets/icons/elements/water.png");
  icons[ELEMENT_ICE] = LoadTexture("assets/icons/elements/ice.png");
  icons[ELEMENT_ELECTRIC] = LoadTexture("assets/icons/elements/electric.png");
  icons[ELEMENT_GRASS] = LoadTexture("assets/icons/elements/grass.png");
  icons[ELEMENT_EARTH] = LoadTexture("assets/icons/elements/earth.png");
  icons[ELEMENT_WIND] = LoadTexture("assets/icons/elements/wind.png");
}

Texture2D *element_get_icon(Element element) { return &icons[element]; }

void element_icons_destroy(void) {
  for (int i = 1; i <= ELEMENT_WIND; i++)
    UnloadTexture(icons[i]);
}
