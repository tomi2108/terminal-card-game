#include "src/ui/entity.h"
#include "src/ui/element.h"
#include "src/ui/status.h"
#include <raylib.h>

void draw_health_bar(int x, int y, Entity entity) {
  int width = 300;
  int height = 40;

  if (!entity_is_alive(&entity)) {
    DrawRectangle(x, y, width, height, DARKGRAY);
    DrawRectangleLines(x, y, width, height, BLACK);
    DrawText("DEAD", x + 10, y + 10, 20, GRAY);
    return;
  }

  float hp_percent =
      entity.max_hp > 0 ? (float)entity.hp / entity.max_hp : 0.0f;

  if (hp_percent < 0)
    hp_percent = 0;
  if (hp_percent > 1)
    hp_percent = 1;

  DrawRectangle(x, y, width, height, DARKGRAY);
  DrawRectangle(x, y, (int)(width * hp_percent), height, RED);
  DrawRectangleLines(x, y, width, height, BLACK);

  DrawText(TextFormat("%d / %d", entity.hp, entity.max_hp), x + 10, y + 10, 20,
           WHITE);

  if (entity.block > 0) {
    DrawText(TextFormat("🛡 %d", entity.block), x + width - 65, y + 10, 20,
             SKYBLUE);
  }
}

void draw_energy(int x, int y, Player player) {
  DrawText(TextFormat("ENERGY: %d / %d", player.energy, player.max_energy), x,
           y, 24, GOLD);
}

void draw_enemy_intent(int x, int y, Enemy enemy) {
  DrawText(enemy.definition->attacks[enemy.intent].name, x, y + 35, 20, RED);
}

void draw_entity_header(int x, int y, Entity entity) {
  DrawText(entity.name, x, y, 32, RAYWHITE);
  element_icon_draw(entity.aura,
                    (Vector2){x + MeasureText(entity.name, 32) + 12, y}, 0.1f);
}

void draw_entity_statuses(int x, int y, Entity entity) {
  float scale = 0.1f;
  int spacing = 40;

  for (int i = 0; i < arr_len(entity.statuses); i++) {
    StatusEffect *status = &entity.statuses[i];

    if (status->type == STATUS_NONE || status->stacks <= 0)
      continue;
    int icon_x = x + i * spacing;
    status_icon_draw(status->type, (Vector2){icon_x, y}, scale);
    DrawText(TextFormat("%d", status->stacks), icon_x + 20, y + 20, 16,
             RAYWHITE);
  }
}
