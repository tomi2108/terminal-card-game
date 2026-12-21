#include "src/ui/enemy.h"
#include "src/entity.h"
#include "src/ui/entity.h"
#include <raylib.h>

EnemyView enemy_view_init(int x, int y) {
  return (EnemyView){
      .hovered = false,
      .selected = false,
      .position.x = x,
      .position.y = y,
  };
}

void enemy_view_destroy(void) {}

void enemy_view_update(EnemyView *view, Enemy enemy) {
  view->selected = false;
  Rectangle bounds = {.x = view->position.x,
                      .y = view->position.y,
                      // TODO: adjust
                      .width = 400,
                      .height = 400};

  view->hovered = CheckCollisionPointRec(GetMousePosition(), bounds);

  if (!entity_is_alive(&enemy.entity))
    return;
  view->selected = view->hovered && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void draw_enemy_intent(int x, int y, Enemy enemy) {
  DrawText(enemy.definition->attacks[enemy.intent].name, x, y, 20, RED);
}

void enemy_view_draw(EnemyView *view, Enemy enemy) {
  Rectangle bounds = {.x = view->position.x,
                      .y = view->position.y,
                      // TODO: adjust
                      .width = 400,
                      .height = 400};
  DrawRectangleLinesEx(bounds, 3, RED);
  draw_entity_header(view->position.x, view->position.y, enemy.entity);
  draw_health_bar(view->position.x, view->position.y + 45, enemy.entity);
  if (entity_is_alive(&enemy.entity)) {
    draw_enemy_intent(view->position.x, view->position.y + 100, enemy);
  }
  draw_entity_statuses(view->position.x, view->position.y + 120, enemy.entity);
}
