#include "src/ui/assets/element.h"
#include <math.h>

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

void element_icons_destroy(void) {
  for (int i = 1; i <= ELEMENT_WIND; i++)
    UnloadTexture(icons[i]);
}

Texture2D *element_get_icon(Element element) { return &icons[element]; }

Color element_get_color(Element element) {
  switch (element) {
  case ELEMENT_FIRE:
    return (Color){255, 115, 75, 255};
  case ELEMENT_WATER:
    return (Color){75, 170, 255, 255};
  case ELEMENT_ICE:
    return (Color){141, 235, 255, 255};
  case ELEMENT_ELECTRIC:
    return (Color){255, 215, 90, 255};
  case ELEMENT_GRASS:
    return (Color){125, 210, 115, 255};
  case ELEMENT_EARTH:
    return (Color){205, 155, 105, 255};
  case ELEMENT_WIND:
    return (Color){145, 225, 190, 255};
  default:
    return RAYWHITE;
  }
}

Color lighten_color(Color color, float amount) {
  return (Color){
      .r = (unsigned char)(color.r + (255 - color.r) * amount),
      .g = (unsigned char)(color.g + (255 - color.g) * amount),
      .b = (unsigned char)(color.b + (255 - color.b) * amount),
      .a = color.a,
  };
}

void element_icon_draw(Element element, Vector2 position, float scale) {
  Texture2D *icon = element_get_icon(element);
  Color fg = element_get_color(element);
  Color bg = lighten_color(fg, 0.75f);

  float radius = fmaxf(icon->width, icon->height) * scale * 0.5f;

  Vector2 center = {position.x + icon->width * scale / 2.0f,
                    position.y + icon->height * scale / 2.0f};
  DrawCircleV(center, radius, bg);
  DrawTextureEx(*icon, position, 0.0f, scale, fg);
}
