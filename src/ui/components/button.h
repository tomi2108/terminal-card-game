#pragma once

#include <stdbool.h>

#include <raylib.h>

typedef struct Button Button;

typedef struct Button {
  Rectangle bounds;
  bool hovered;
  bool pressed;
  const char *text;

  void (*on_press)(void);
  void (*render)(Button *self);
} Button;

void button_update(Button *button);
void button_draw(Button *button);

Button button_init(char *text, Rectangle bounds);
Button button_init_custom(void (*on_press)(void), void (*render)(Button *self));
