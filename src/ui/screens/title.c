#include "src/ui/screens/title.h"
#include "src/player.h"
#include "src/ui/components/button.h"
#include "src/ui/screen.h"
#include "src/ui/screens/combat.h"
#include <raylib.h>
#include <stdlib.h>

static void on_enter(Screen *self, Game *game) {
  self->ctx = malloc(sizeof(TitleScreenView));
  TitleScreenView *view = self->ctx;

  float bw = 200.f;
  float bh = 60.f;
  float bx = GetScreenWidth() / 2.f - bw / 2.f;
  float by = GetScreenHeight() / 2.f;

  view->play_button = button_init("PLAY", (Rectangle){bx, by, bw, bh});
}
static void on_leave(Screen *self, Game *game) { free(self->ctx); }

static void update(Screen *self, Game *game) {
  TitleScreenView *view = self->ctx;
  button_update(&view->play_button);

  if (view->play_button.pressed)
    combat_screen_start(game);
}

static void render(Screen *self, Game *game) {
  TitleScreenView *view = self->ctx;
  const char *title = "TERMINAL CARD GAME";
  int fontSize = 80;
  DrawText(title, GetScreenWidth() / 2.f - MeasureText(title, fontSize) / 2.f,
           GetScreenHeight() / 3.f, fontSize, WHITE);
  button_draw(&view->play_button);
}

Screen title_screen = {
    .on_enter = on_enter,
    .on_leave = on_leave,
    .render = render,
    .update = update,
};

void title_screen_start(Game *game) { screen_push(game, title_screen); }
