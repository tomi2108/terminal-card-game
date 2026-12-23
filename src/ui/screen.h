#pragma once

typedef struct Game Game;
typedef struct Screen Screen;

struct Screen {
  void (*on_enter)(Screen *self, Game *game);
  void (*on_leave)(Screen *self, Game *game);
  void (*update)(Screen *self, Game *game);
  void (*render)(Screen *self, Game *game);
  void *ctx;
};

void screen_push(Game *game, Screen screen);
void screen_pop(Game *game);
