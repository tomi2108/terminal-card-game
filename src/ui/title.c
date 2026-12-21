#include "src/ui/title.h"
#include <raylib.h>

void update_title_screen(TitleScreenView *view) {
  view->play_button_hovered =
      CheckCollisionPointRec(GetMousePosition(), view->play_button);
  view->play_button_clicked =
      view->play_button_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void draw_title_screen(TitleScreenView *view) {
  const char *title = "TERMINAL CARD GAME";
  int fontSize = 80;

  DrawText(title, GetScreenWidth() / 2.f - MeasureText(title, fontSize) / 2.f,
           GetScreenHeight() / 3.f, fontSize, WHITE);

  int bw = 200;
  int bh = 60;

  DrawRectangleRec(view->play_button,
                   view->play_button_hovered ? DARKGRAY : GRAY);

  DrawRectangleLinesEx(view->play_button, 2, WHITE);

  const char *text = "PLAY";
  int textSize = 30;

  DrawText(text,
           view->play_button.x + bw / 2.f - MeasureText(text, textSize) / 2.f,
           view->play_button.y + bh / 2.f - textSize / 2.f, textSize, WHITE);
}

TitleScreenView init_title_screen(void) {
  float bw = 200.f;
  float bh = 60.f;
  TitleScreenView view;
  view.play_button = (Rectangle){GetScreenWidth() / 2.f - bw / 2.f,
                                 GetScreenHeight() / 2.f, bw, bh};
  return view;
}
