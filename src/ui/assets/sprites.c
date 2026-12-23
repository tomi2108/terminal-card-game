#include "src/ui/assets/sprites.h"
#include "buffer.h"
#include "da.h"
#include <dirent.h>
#include <raylib.h>
#include <stdio.h>

Sprite *sprites = NULL;

void sprites_init(void) {
  DIR *dir = opendir(SPRITES_FOLDER);
  struct dirent *entry;

  while ((entry = readdir(dir)) != NULL) {
    const char *name = entry->d_name;
    size_t len = strlen(name);
    if (len < 4 || strcmp(name + len - 4, ".png") != 0)
      continue;

    Sprite sprite;
    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s/%s", SPRITES_FOLDER, name);
    sprite.texture = LoadTexture(filepath);
    char sprite_name[256];
    snprintf(sprite_name, sizeof(sprite_name), "%.*s", (int)(len - 4), name);
    sprite.name = strdup(sprite_name);
    arr_push(sprites, sprite);
  };
  closedir(dir);
}

Sprite sprite_get(const char *name) {
  for (int i = 0; i < arr_len(sprites); i++) {
    if (strcmp(name, sprites[i].name) == 0)
      return sprites[i];
  }

  // TODO: default sprite ?
  return (Sprite){0};
}

void sprites_destroy(void) { arr_free(sprites); }
