
#include "ui.h"

#include <raylib.h>
#include <stdio.h>
#include <string.h>

#define MAX_CARD_COLUMNS 4
#define PANEL_PADDING 16
#define CARD_GAP 12
#define CARD_HEIGHT 190
#define CARD_RADIUS 0.08f

static const Color BACKGROUND = {20, 20, 20, 255};
static const Color PANEL = {35, 35, 35, 255};
static const Color CARD_BG = {42, 42, 42, 255};
static const Color BORDER = {85, 85, 85, 255};
static const Color TEXT = {235, 235, 235, 255};
static const Color MUTED = {155, 155, 155, 255};
static const Color BAR_BG = {65, 65, 65, 255};
static const Color BAR_FILL = {190, 190, 190, 255};

static Rectangle card_bounds[MAX_CARD_COLUMNS * 16];
static int card_bounds_count;

static const char *element_name(Element element) {
  switch (element) {
  case ELEMENT_FIRE:
    return "Fire";
  case ELEMENT_WATER:
    return "Water";
  case ELEMENT_ICE:
    return "Ice";
  case ELEMENT_ELECTRIC:
    return "Electric";
  case ELEMENT_GRASS:
    return "Grass";
  case ELEMENT_EARTH:
    return "Earth";
  case ELEMENT_WIND:
    return "Wind";
  default:
    return "None";
  }
}

static const char *effect_name(EffectType type) {
  switch (type) {
  case EFFECT_DAMAGE:
    return "Damage";
  case EFFECT_BLOCK:
    return "Block";
  case EFFECT_HEAL:
    return "Heal";
  case EFFECT_APPLY_ELEMENT:
    return "Apply element";
  case EFFECT_DRAW:
    return "Draw";
  case EFFECT_GAIN_ENERGY:
    return "Gain energy";
  default:
    return "Unknown";
  }
}

void ui_init(void) {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
  InitWindow(1280, 800, "Terminal Card Game");
  SetTargetFPS(60);
}

void ui_close(void) { CloseWindow(); }

static void ui_text(const char *text, int x, int y, int size, Color color) {
  DrawText(text, x, y, size, color);
}

static void ui_panel(Rectangle bounds) {
  DrawRectangleRounded(bounds, 0.04f, 8, PANEL);
  DrawRectangleRoundedLinesEx(bounds, 0.04f, 8, 1.0f, BORDER);
}

static void ui_hp_bar(int x, int y, int width, int hp, int max_hp) {
  if (max_hp <= 0)
    max_hp = 1;

  if (hp < 0)
    hp = 0;
  if (hp > max_hp)
    hp = max_hp;

  float ratio = (float)hp / max_hp;

  Rectangle background = {(float)x, (float)y, (float)width, 12};

  Rectangle foreground = {(float)x, (float)y, width * ratio, 12};

  DrawRectangleRounded(background, 0.5f, 8, BAR_BG);
  DrawRectangleRounded(foreground, 0.5f, 8, BAR_FILL);

  char value[32];
  snprintf(value, sizeof(value), "%d / %d", hp, max_hp);

  ui_text(value, x, y + 18, 16, MUTED);
}

static void ui_player(const Player *player) {
  int width = GetScreenWidth();
  int margin = 32;

  Rectangle bounds = {margin, 24, width - margin * 2, 110};

  ui_panel(bounds);

  ui_text("PLAYER", margin + PANEL_PADDING, 38, 18, MUTED);

  ui_text(player->entity.name ? player->entity.name : "Unknown",
          margin + PANEL_PADDING, 65, 24, TEXT);

  int stats_x = margin + 300;

  ui_text("HEALTH", stats_x, 42, 14, MUTED);
  ui_hp_bar(stats_x, 68, 180, player->entity.hp, player->entity.max_hp);

  ui_text("ENERGY", stats_x + 230, 42, 14, MUTED);

  char energy[32];
  snprintf(energy, sizeof(energy), "%d / %d", player->entity.energy,
           player->entity.max_energy);

  ui_text(energy, stats_x + 230, 70, 22, TEXT);

  ui_text("BLOCK", stats_x + 380, 42, 14, MUTED);

  char block[16];
  snprintf(block, sizeof(block), "%d", player->entity.block);

  ui_text(block, stats_x + 380, 70, 22, TEXT);
}

static void ui_enemy(const Entity *enemy, int index, Rectangle bounds) {
  ui_panel(bounds);

  char title[64];
  snprintf(title, sizeof(title), "%s %d", enemy->name ? enemy->name : "Enemy",
           index + 1);

  ui_text(title, bounds.x + PANEL_PADDING, bounds.y + 16, 20, TEXT);

  if (!enemy->alive || enemy->hp <= 0) {
    ui_text("DEFEATED", bounds.x + PANEL_PADDING, bounds.y + 55, 16, MUTED);
    return;
  }

  ui_text("HEALTH", bounds.x + PANEL_PADDING, bounds.y + 54, 14, MUTED);

  ui_hp_bar(bounds.x + PANEL_PADDING, bounds.y + 78,
            bounds.width - PANEL_PADDING * 2, enemy->hp, enemy->max_hp);

  char block[32];
  snprintf(block, sizeof(block), "Block: %d", enemy->block);

  ui_text(block, bounds.x + PANEL_PADDING, bounds.y + 115, 16, MUTED);
}

static void ui_enemies(const Combat *combat) {
  if (combat->entity_count <= 0)
    return;

  int width = GetScreenWidth();
  int margin = 32;
  int gap = 16;

  int available = width - margin * 2;
  int columns = combat->entity_count;

  if (columns > 4)
    columns = 4;

  int panel_width = (available - gap * (columns - 1)) / columns;

  for (int i = 0; i < combat->entity_count; i++) {
    int column = i % columns;
    int row = i / columns;

    Rectangle bounds = {margin + column * (panel_width + gap), 160 + row * 150,
                        panel_width, 140};

    ui_enemy(&combat->entities[i], i, bounds);
  }
}

static void ui_card_effect(const CardEffect *effect, int x, int y) {
  char line[128];

  if (effect->type == EFFECT_APPLY_ELEMENT) {
    snprintf(line, sizeof(line), "%s: %d %s", effect_name(effect->type),
             effect->value, element_name(effect->element));
  } else {
    snprintf(line, sizeof(line), "%s: %d", effect_name(effect->type),
             effect->value);
  }

  ui_text(line, x, y, 16, MUTED);
}

static void ui_card(const Card *card, int index, Rectangle bounds) {
  Vector2 mouse = GetMousePosition();
  bool hovered = CheckCollisionPointRec(mouse, bounds);

  Color background = hovered ? (Color){65, 65, 65, 255} : CARD_BG;
  Color border = hovered ? TEXT : BORDER;

  DrawRectangleRounded(bounds, CARD_RADIUS, 8, background);
  DrawRectangleRoundedLinesEx(bounds, CARD_RADIUS, 8, 1.5f, border);

  int x = (int)bounds.x + PANEL_PADDING;
  int y = (int)bounds.y + PANEL_PADDING;

  char number[16];
  snprintf(number, sizeof(number), "[%d]", index + 1);

  ui_text(number, x, y, 16, MUTED);

  char cost[32];
  snprintf(cost, sizeof(cost), "%d ENERGY", card->cost);

  int cost_width = MeasureText(cost, 14);

  ui_text(cost, (int)(bounds.x + bounds.width - PANEL_PADDING - cost_width), y,
          14, MUTED);

  y += 28;

  ui_text(card->name ? card->name : "Unknown", x, y, 22, TEXT);

  y += 32;

  char element[64];
  snprintf(element, sizeof(element), "Element: %s",
           element_name(card->element));

  ui_text(element, x, y, 16, MUTED);

  y += 34;

  DrawLine(x, y, (int)(bounds.x + bounds.width - PANEL_PADDING), y, BORDER);

  y += 14;

  for (int i = 0; i < card->effect_count; i++) {
    ui_card_effect(&card->effects[i], x, y);
    y += 23;
  }
}

static void ui_hand(const Player *player) {
  int width = GetScreenWidth();
  int height = GetScreenHeight();

  int margin = 32;
  int gap = CARD_GAP;

  int columns = player->hand_count;

  if (columns > MAX_CARD_COLUMNS)
    columns = MAX_CARD_COLUMNS;

  if (columns <= 0) {
    ui_text("No cards in hand", margin, height - 100, 18, MUTED);
    return;
  }

  int available = width - margin * 2;
  int card_width = (available - gap * (columns - 1)) / columns;

  int rows = (player->hand_count + columns - 1) / columns;
  int total_height = rows * CARD_HEIGHT + (rows - 1) * gap;

  int start_y = height - total_height - 48;

  ui_text("YOUR HAND", margin, start_y - 30, 18, MUTED);

  card_bounds_count = 0;

  for (int i = 0; i < player->hand_count; i++) {
    int column = i % columns;
    int row = i / columns;

    Rectangle bounds = {margin + column * (card_width + gap),
                        start_y + row * (CARD_HEIGHT + gap), card_width,
                        CARD_HEIGHT};

    if (card_bounds_count < (int)(sizeof(card_bounds) / sizeof(card_bounds[0])))
      card_bounds[card_bounds_count++] = bounds;

    ui_card(&player->hand[i], i, bounds);
  }
}

static void ui_phase(const Combat *combat) {
  const char *phase = "UNKNOWN";

  switch (combat->phase) {
  case TURN_PLAYER:
    phase = "YOUR TURN";
    break;
  case TURN_ENEMIES:
    phase = "ENEMY TURN";
    break;
  case TURN_VICTORY:
    phase = "VICTORY";
    break;
  case TURN_DEFEAT:
    phase = "DEFEAT";
    break;
  }

  int width = GetScreenWidth();
  int text_width = MeasureText(phase, 16);

  ui_text(phase, width - text_width - 32, 12, 16, MUTED);
}

void ui_draw(const Player *player, const Combat *combat) {
  if (!player || !combat)
    return;

  BeginDrawing();
  ClearBackground(BACKGROUND);

  ui_phase(combat);
  ui_player(player);
  ui_enemies(combat);

  if (player->hand && player->hand_count > 0)
    ui_hand(player);

  EndDrawing();
}

CombatAction ui_get_input(void) {
  if (IsKeyPressed(KEY_SPACE)) {
    return (CombatAction){.type = COMBAT_ACTION_END_TURN};
  }

  for (int i = 0; i < 9; i++) {
    if (IsKeyPressed(KEY_ONE + i)) {
      return (CombatAction){
          .type = COMBAT_ACTION_PLAY_CARD, .card_index = i, .target_index = 0};
    }
  }

  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < card_bounds_count; i++) {
      if (CheckCollisionPointRec(mouse, card_bounds[i])) {
        return (CombatAction){.type = COMBAT_ACTION_PLAY_CARD,
                              .card_index = i,
                              .target_index = 0};
      }
    }
  }

  return (CombatAction){0};
}
