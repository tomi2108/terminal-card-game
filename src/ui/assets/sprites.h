#pragma once

#include <raylib.h>

#define SPRITES_FOLDER "assets/sprites"

typedef struct {
  Texture2D texture;
  const char *name;
} Sprite;

void sprites_init(void);
void sprites_destroy(void);
Sprite sprite_get(const char *name);
