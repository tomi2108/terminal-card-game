#include "src/ui/components/button.h"
#include <stddef.h>

Button button_init(char *text, Rectangle bounds) {
  return (Button){
      .on_press = NULL,
      .render = NULL,
      .bounds = bounds,
      .text = text,
      .hovered = false,
      .pressed = false,
  };
}

Button button_init_custom(void (*on_press)(void),
                          void (*render)(Button *self)) {
  return (Button){
      .on_press = on_press,
      .render = render,
      .hovered = false,
      .pressed = false,
  };
}

void button_update(Button *button) {
  button->hovered = CheckCollisionPointRec(GetMousePosition(), button->bounds);
  button->pressed = button->hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

  if (button->on_press && button->pressed) {
    button->pressed = false;
    button->on_press();
  }
}

void button_draw(Button *button) {
  if (button->render) {
    button->render(button);
    return;
  }

  DrawRectangleRec(button->bounds, button->hovered ? DARKGRAY : GRAY);
  DrawRectangleLinesEx(button->bounds, 2, WHITE);
  int textSize = 30;

  DrawText(button->text,
           button->bounds.x + button->bounds.width / 2.f -
               MeasureText(button->text, textSize) / 2.f,
           button->bounds.y + button->bounds.height / 2.f - textSize / 2.f,
           textSize, WHITE);
}
