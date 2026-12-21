#pragma once

#include <raylib.h>
#include <stdbool.h>

typedef struct {
  Rectangle play_button;
  bool play_button_hovered;
  bool play_button_clicked;
} TitleScreenView;

void update_title_screen(TitleScreenView *view);
void draw_title_screen(TitleScreenView *view);
TitleScreenView init_title_screen(void);
