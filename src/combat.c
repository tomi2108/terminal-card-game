#include "combat.h"

static void enemy_turn(Combat *combat, Player *player) {
  for (int i = 0; i < combat->entity_count; i++) {
    Entity *enemy = &combat->entities[i];

    if (enemy->hp <= 0)
      continue;

    entity_take_damage(&player->entity, 10);
  }
}

static void player_turn(char input, Player *player, Combat *combat) {
  player_start_turn(player);
  switch (input) {
  case '1':
    for (int i = 0; i < combat->entity_count; i++) {
      if (combat->entities[i].hp > 0) {
        entity_take_damage(&combat->entities[i], 20);
        break;
      }
    }
    break;
  }
}

static void combat_validate(Combat *combat, Player *player) {
  if (player->entity.hp <= 0) {
    combat->phase = TURN_DEFEAT;
    return;
  }

  int alive = 0;

  for (int i = 0; i < combat->entity_count; i++) {
    if (combat->entities[i].hp > 0)
      alive++;
  }

  if (alive == 0)
    combat->phase = TURN_VICTORY;
}

void combat_start(Combat *combat, Player *player, Entity *enemies,
                  int enemy_count) {
  combat->entities = enemies;
  combat->entity_count = enemy_count;
  combat->phase = TURN_PLAYER;

  player_start_combat(player);
  player_start_turn(player);
}

CombatPhase combat_turn(Combat *combat, Player *player, char input) {
  switch (combat->phase) {
  case TURN_PLAYER:
    player_turn(input, player, combat);
    break;

  case TURN_ENEMIES:
    enemy_turn(combat, player);
    break;

  default:
    return combat->phase;
  }

  combat_validate(combat, player);

  if (combat->phase == TURN_PLAYER)
    combat->phase = TURN_ENEMIES;
  else if (combat->phase == TURN_ENEMIES)
    combat->phase = TURN_PLAYER;
  return combat->phase;
}
