#include "data.h"
#include "game.h"
#include "src/ui/assets.h"
#include <raylib.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
  srand((unsigned int)time(NULL));
  data_manager_init();

  InitWindow(1920, 1080, "Terminal Card Game");
  ToggleFullscreen();
  SetTargetFPS(60);
  asset_manager_init();

  Game game = game_init();
  while (game.running && !WindowShouldClose()) {
    float delta_time = GetFrameTime();
    game_update(&game, delta_time);

    BeginDrawing();
    ClearBackground((Color){20, 22, 28, 255});
    game_draw(&game, delta_time);
    EndDrawing();
  }

  game_destroy(&game);
  asset_manager_destroy();

  data_manager_destroy();
  CloseWindow();
  return 0;
}
