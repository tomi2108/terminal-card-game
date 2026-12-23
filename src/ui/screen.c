#include "src/ui/screen.h"
#include "da.h"
#include "src/game.h"

void screen_push(Game *game, Screen screen) {
  arr_push(game->screen, screen);
  int last = arr_len(game->screen) - 1;
  screen.on_enter(&game->screen[last], game);
}

void screen_pop(Game *game) {
  if (arr_len(game->screen) <= 1)
    return;

  int last = arr_len(game->screen) - 1;
  Screen screen = game->screen[last];
  screen.on_leave(&screen, game);
  arr_remove(game->screen, last);
}
