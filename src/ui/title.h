#pragma once

#include <raylib.h>
#include <stdbool.h>

typedef struct {
  Rectangle play_button;
  bool play_button_hovered;
  bool play_button_clicked;
} TitleScreenView;

typedef struct Game Game;
void title_screen_start(Game *game);
