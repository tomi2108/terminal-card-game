#include "data.h"
#include "game.h"
#include <raylib.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
  srand((unsigned int)time(NULL));
  data_manager_init();

  Game game = game_init();
  while (!WindowShouldClose()) {
    float delta_time = GetFrameTime();
    game_update(&game, delta_time);
    game_draw(&game, delta_time);
  }
  game_destroy(&game);
  return 0;
}
