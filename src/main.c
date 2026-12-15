#include <stdbool.h>
#include <stdio.h>

typedef enum {
  TURN_PLAYER,
  TURN_ENEMIES,
  TURN_VICTORY,
  TURN_DEFEAT
} CombatPhase;

typedef enum {
  REACTION_NONE,
  REACTION_VAPORIZE,
  REACTION_MELT,
  REACTION_FROZEN,
  REACTION_ELECTRO_CHARGED,
  REACTION_BURNING,
  REACTION_BLOOM,
  REACTION_QUICKEN,
  REACTION_SWIRL,
  REACTION_CRYSTALLIZE
} ReactionType;

typedef enum {
  ELEMENT_NONE,
  ELEMENT_FIRE,
  ELEMENT_WATER,
  ELEMENT_ICE,
  ELEMENT_ELECTRIC,
  ELEMENT_GRASS,
  ELEMENT_EARTH,
  ELEMENT_WIND
} Element;

typedef struct {
  char *name;
  int hp;
  int max_hp;
  int block;
  int energy;
  int max_energy;
  Element aura;
  bool alive;
} Entity;

typedef struct {
  Element first;
  Element second;
  ReactionType reaction;
} ReactionRule;

static const ReactionRule reactions[] = {
    {ELEMENT_FIRE, ELEMENT_WATER, REACTION_VAPORIZE},
    {ELEMENT_WATER, ELEMENT_FIRE, REACTION_VAPORIZE},

    {ELEMENT_FIRE, ELEMENT_ICE, REACTION_MELT},
    {ELEMENT_ICE, ELEMENT_FIRE, REACTION_MELT},

    {ELEMENT_WATER, ELEMENT_ICE, REACTION_FROZEN},
    {ELEMENT_ICE, ELEMENT_WATER, REACTION_FROZEN},

    {ELEMENT_WATER, ELEMENT_ELECTRIC, REACTION_ELECTRO_CHARGED},
    {ELEMENT_ELECTRIC, ELEMENT_WATER, REACTION_ELECTRO_CHARGED},

    {ELEMENT_FIRE, ELEMENT_GRASS, REACTION_BURNING},
    {ELEMENT_GRASS, ELEMENT_FIRE, REACTION_BURNING}};

typedef enum {
  EFFECT_DAMAGE,
  EFFECT_BLOCK,
  EFFECT_HEAL,
  EFFECT_APPLY_ELEMENT,
  EFFECT_DRAW,
  EFFECT_GAIN_ENERGY
} EffectType;

typedef struct {
  EffectType type;
  int value;
  Element element;
} CardEffect;

typedef struct {
  int id;
  const char *name;
  int cost;
  Element element;
  CardEffect effects[4];
  int effect_count;
} Card;

void entity_take_damage(Entity *entity, int dmg) { entity->hp -= dmg; }
void enemy_turn(Entity *player) { entity_take_damage(player, 10); };

char wait_for_input() {
  char input;
  scanf(" %c", &input);
  return input;
}
void player_turn(Entity *enemy) {
  char input = wait_for_input();
  switch (input) {
  case '1':
    entity_take_damage(enemy, 20);
    break;
  }
};

// void show_ui() {
//   printf("+------------------------------------------------+");
//   printf("|                 DUNGEON FLOOR 3                |");
//   printf("+------------------------------------------------+");
//   printf("|                                                |");
//   printf("|                  [ SKELETON ]                  |");
//   printf("|                  HP: 24 / 40                   |");
//   printf("|                  Intent: ATTACK 8              |");
//   printf("|                                                |");
//   printf("|  Player HP: 42/60          Energy: 3/3         |");
//   printf("|                                                |");
//   printf("+------------------------------------------------+");
//   printf("|                    YOUR HAND                   |");
//   printf("|                                                |");
//   printf("|  [1] STRIKE       [2] DEFEND      [3] FIREBALL |");
//   printf("|      DMG: 6           BLK: 5          DMG: 12  |");
//   printf("|                                                |");
//   printf("|  [4] DASH         [5] HEAL                       |");
//   printf("|      BLK: 3           HP: +5                    |");
//   printf("+------------------------------------------------+");
//   printf("| [D] Draw Pile: 12  [G] Discard: 4              |");
//   printf("| Select card (1-5) or [E] End Turn              |");
//   printf("+------------------------------------------------+");
// }

void clear_screen() { printf("\033[2J\033[H"); }

void show_ui(Entity player, Entity enemy) {
  clear_screen();
  printf("PLAYER: %s        ENEMY: %s\n", player.name, enemy.name);
  printf("\n");
  printf("HP: %d/%d         HP: %d/%d\n", player.hp, player.max_hp, enemy.hp,
         enemy.max_hp);
  printf("Choose a card [1-4]: ");
}

Entity get_enemy() {
  return (Entity){.alive = true,
                  .energy = 3,
                  .max_energy = 3,
                  .hp = 30,
                  .max_hp = 30,
                  .name = "Goblin"};
}
Entity get_player() {
  return (Entity){.alive = true,
                  .energy = 3,
                  .max_energy = 3,
                  .hp = 50,
                  .max_hp = 50,
                  .name = "Tomi"};
}

void victory(Entity *enemy) { *enemy = get_enemy(); };
void defeat(Entity *player) { *player = get_player(); };

int main(int argc, char *argv[]) {
  CombatPhase phase = TURN_PLAYER;

  Entity player = get_player();
  Entity enemy = get_enemy();

  while (1) {
    show_ui(player, enemy);
    switch (phase) {
    case TURN_PLAYER:
      player_turn(&enemy);
      break;
    case TURN_ENEMIES:
      enemy_turn(&player);
      break;
    case TURN_VICTORY:
      victory(&enemy);
      phase = TURN_PLAYER;
      continue;
    case TURN_DEFEAT:
      defeat(&player);
      phase = TURN_PLAYER;
      continue;
    }

    if (player.hp <= 0)
      phase = TURN_DEFEAT;
    else if (enemy.hp <= 0)
      phase = TURN_VICTORY;
    else if (phase == TURN_ENEMIES)
      phase = TURN_PLAYER;
    else if (phase == TURN_PLAYER)
      phase = TURN_ENEMIES;
  }
  return 0;
}
