#include "src/ui/title.h"
#include "src/ui/combat.h"
#include "src/ui/screen.h"
#include <raylib.h>
#include <stdlib.h>

static void on_enter(Screen *self, Game *game) {
  float bw = 200.f;
  float bh = 60.f;

  self->ctx = malloc(sizeof(TitleScreenView));
  TitleScreenView *view = self->ctx;

  view->play_button = (Rectangle){GetScreenWidth() / 2.f - bw / 2.f,
                                  GetScreenHeight() / 2.f, bw, bh};
}
static void on_leave(Screen *self, Game *game) { free(self->ctx); }

static void update(Screen *self, Game *game) {
  TitleScreenView *view = self->ctx;
  view->play_button_hovered =
      CheckCollisionPointRec(GetMousePosition(), view->play_button);
  view->play_button_clicked =
      view->play_button_hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

  if (view->play_button_clicked) {
    view->play_button_clicked = false;
    combat_screen_start(game);
  }
}

static void render(Screen *self, Game *game) {
  TitleScreenView *view = self->ctx;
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

Screen title_screen = {
    .on_enter = on_enter,
    .on_leave = on_leave,
    .render = render,
    .update = update,
};

void title_screen_start(Game *game) { screen_push(game, title_screen); }
