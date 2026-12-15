#include "ui.h"

#include <stdio.h>
#include <stdlib.h>

#define BAR_WIDTH 16
#define CARDS_PER_ROW 2
#define CARD_WIDTH 30
#define CARD_GAP 2
#define CARD_INNER_WIDTH 26

void clear_screen(void) {
  fflush(stdout);
  system("clear");
}

static const char *element_name(Element element) {
  switch (element) {
  case ELEMENT_FIRE: return "Fire";
  case ELEMENT_WATER: return "Water";
  case ELEMENT_ICE: return "Ice";
  case ELEMENT_ELECTRIC: return "Electric";
  case ELEMENT_GRASS: return "Grass";
  case ELEMENT_EARTH: return "Earth";
  case ELEMENT_WIND: return "Wind";
  default: return "None";
  }
}

static const char *effect_name(EffectType type) {
  switch (type) {
  case EFFECT_DAMAGE: return "Damage";
  case EFFECT_BLOCK: return "Block";
  case EFFECT_HEAL: return "Heal";
  case EFFECT_APPLY_ELEMENT: return "Apply element";
  case EFFECT_DRAW: return "Draw";
  case EFFECT_GAIN_ENERGY: return "Gain energy";
  default: return "Unknown";
  }
}

static void ui_hp_bar(int hp, int max_hp) {
  if (max_hp <= 0)
    max_hp = 1;

  if (hp < 0)
    hp = 0;
  if (hp > max_hp)
    hp = max_hp;

  int filled = hp * BAR_WIDTH / max_hp;

  putchar('[');
  for (int i = 0; i < BAR_WIDTH; i++)
    putchar(i < filled ? '#' : '-');
  printf("] %d/%d", hp, max_hp);
}

static void ui_player(const Player *player) {
  printf("PLAYER\n");
  printf("  %-20s HP: ", player->entity.name);
  ui_hp_bar(player->entity.hp, player->entity.max_hp);
  putchar('\n');

  printf("  Energy: %d/%d\n",
         player->entity.energy,
         player->entity.max_energy);
  printf("  Block:  %d\n", player->entity.block);
}

static void ui_enemy(const Entity *enemy, int index) {
  printf("  [%d] %-20s ",
         index + 1,
         enemy->name ? enemy->name : "Unknown");

  if (!enemy->alive || enemy->hp <= 0) {
    printf("DEFEATED\n");
    return;
  }

  printf("HP: ");
  ui_hp_bar(enemy->hp, enemy->max_hp);
  printf("  Block: %d\n", enemy->block);
}

static void ui_enemies(const Combat *combat) {
  printf("ENEMIES\n");

  for (int i = 0; i < combat->entity_count; i++)
    ui_enemy(&combat->entities[i], i);
}

static void ui_separator(void) {
  int width = CARDS_PER_ROW * CARD_WIDTH +
              (CARDS_PER_ROW - 1) * CARD_GAP;

  for (int i = 0; i < width; i++)
    putchar('-');

  putchar('\n');
}

static void ui_card_top(void) {
  printf("  +");
  for (int i = 0; i < CARD_INNER_WIDTH; i++)
    putchar('-');
  printf("+");
}

static void ui_card_bottom(void) {
  ui_card_top();
}

static void ui_card_line(const char *text) {
  printf("  | %-*.*s |",
         CARD_INNER_WIDTH,
         CARD_INNER_WIDTH,
         text);
}

static void ui_card_content(const Card *card, int index) {
  char line[128];

  snprintf(line, sizeof(line), "[%d] %s",
           index + 1,
           card->name ? card->name : "Unknown");

  ui_card_line(line);
}

static void ui_card_cost(const Card *card) {
  char line[128];

  snprintf(line, sizeof(line), "Cost: %d    Element: %s",
           card->cost,
           element_name(card->element));

  ui_card_line(line);
}

static void ui_card_effect(const Card *card, int effect_index) {
  char line[128];

  if (effect_index >= card->effect_count) {
    ui_card_line("");
    return;
  }

  const CardEffect *effect = &card->effects[effect_index];

  if (effect->type == EFFECT_APPLY_ELEMENT) {
    snprintf(line, sizeof(line), "%s: %d %s",
             effect_name(effect->type),
             effect->value,
             element_name(effect->element));
  } else {
    snprintf(line, sizeof(line), "%s: %d",
             effect_name(effect->type),
             effect->value);
  }

  ui_card_line(line);
}

static void ui_card_row(const Player *player, int start) {
  int count = player->hand_count - start;

  if (count > CARDS_PER_ROW)
    count = CARDS_PER_ROW;

  int max_effects = 0;

  for (int i = 0; i < count; i++) {
    int effects = player->hand[start + i].effect_count;

    if (effects > max_effects)
      max_effects = effects;
  }

  for (int i = 0; i < count; i++)
    ui_card_top();
  putchar('\n');

  for (int i = 0; i < count; i++)
    ui_card_content(&player->hand[start + i], start + i);
  putchar('\n');

  for (int i = 0; i < count; i++)
    ui_card_cost(&player->hand[start + i]);
  putchar('\n');

  for (int effect = 0; effect < max_effects; effect++) {
    for (int i = 0; i < count; i++)
      ui_card_effect(&player->hand[start + i], effect);
    putchar('\n');
  }

  for (int i = 0; i < count; i++)
    ui_card_bottom();
  putchar('\n');
}

static void ui_hand(const Player *player) {
  printf("HAND (%d cards)\n\n", player->hand_count);

  for (int i = 0; i < player->hand_count; i += CARDS_PER_ROW) {
    ui_card_row(player, i);
    putchar('\n');
  }
}

void ui_show(Player *player, Combat *combat) {
  clear_screen();

  printf("==============================================\n");
  printf("                    COMBAT\n");
  printf("==============================================\n\n");

  ui_player(player);

  putchar('\n');
  ui_enemies(combat);

  putchar('\n');
  ui_separator();

  ui_hand(player);

  ui_separator();

  fflush(stdout);
}

char ui_input(void) {
  char input;
  if (scanf(" %c", &input) != 1)
    return '\0';
  return input;
}

