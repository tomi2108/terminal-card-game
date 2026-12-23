#pragma once

#include "src/ui/components/button.h"

#include <raylib.h>
#include <stdbool.h>

typedef struct {
  Button play_button;
} TitleScreenView;

typedef struct Game Game;
void title_screen_start(Game *game);
