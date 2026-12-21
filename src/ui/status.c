#include "src/ui/status.h"
#include "src/status.h"

static Texture2D icons[8];

void status_icons_init(void) {
  icons[STATUS_BURN] = LoadTexture("assets/icons/status/burn.png");
  icons[STATUS_POISON] = LoadTexture("assets/icons/status/poison.png");
  icons[STATUS_REGENERATION] =
      LoadTexture("assets/icons/status/regeneration.png");
  icons[STATUS_FREEZE] = LoadTexture("assets/icons/status/freeze.png");
  icons[STATUS_STUNNED] = LoadTexture("assets/icons/status/stunned.png");
  icons[STATUS_STAGGER] = LoadTexture("assets/icons/status/stagger.png");
  icons[STATUS_EXPOSED] = LoadTexture("assets/icons/status/exposed.png");
}

void status_icons_destroy(void) {
  for (int i = 1; i <= STATUS_EXPOSED; i++)
    UnloadTexture(icons[i]);
}

Texture2D *status_get_icon(StatusType status) { return &icons[status]; }

Color status_get_color(StatusType status) {
  switch (status) {
  case STATUS_BURN:
    return (Color){255, 115, 75, 255};
  case STATUS_POISON:
    return (Color){75, 170, 255, 255};
  case STATUS_REGENERATION:
    return (Color){141, 235, 255, 255};
  case STATUS_FREEZE:
    return (Color){255, 215, 90, 255};
  case STATUS_STUNNED:
    return (Color){125, 210, 115, 255};
  case STATUS_STAGGER:
    return (Color){205, 155, 105, 255};
  case STATUS_EXPOSED:
    return (Color){145, 225, 190, 255};
  default:
    return RAYWHITE;
  }
}

void status_icon_draw(StatusType status, Vector2 position, float scale) {
  Texture2D *icon = status_get_icon(status);
  DrawTextureEx(*icon, position, 0.0f, scale, status_get_color(status));
}
