#include "src/ui/entity.h"
#include "src/ui/element.h"
#include "src/ui/fonts.h"
#include "src/ui/icons.h"
#include "src/ui/status.h"
#include <raylib.h>

void draw_health_bar(int x, int y, Entity entity) {
  int width = 300;
  int height = 40;
  int font_spacing = 3;

  if (!entity_is_alive(&entity)) {
    DrawRectangle(x, y, width, height, DARKGRAY);
    DrawRectangleLines(x, y, width, height, BLACK);
    DrawTextEx(*font_get(FONT_UI), "DEAD", (Vector2){x + 10, y + 10}, 20,
               font_spacing, GRAY);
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

  DrawTextEx(*font_get(FONT_UI),
             TextFormat("%d / %d", entity.hp, entity.max_hp),
             (Vector2){x + 10, y + 10}, 20, font_spacing, WHITE);

  int block_x = x + width + 15;
  int block_y = y;
  Texture2D *shield_icon = icon_get(ICON_SHIELD);
  float icon_scale = 0.09f;
  DrawTextureEx(*shield_icon, (Vector2){block_x, block_y}, 0, icon_scale,
                SKYBLUE);
  DrawTextEx(
      *font_get(FONT_UI), TextFormat("%d", entity.block),
      (Vector2){block_x + shield_icon->width * icon_scale + 10, block_y + 8},
      20, font_spacing, SKYBLUE);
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
