#include "combat.h"

static void enemy_turn(Combat *combat, Player *player) {
  for (int i = 0; i < combat->entity_count; i++) {
    Entity *enemy = &combat->entities[i];

    if (enemy->hp <= 0)
      continue;

    entity_take_damage(&player->entity, 1);
  }
}

static void player_play_card(Combat *combat, Player *player, int card_index,
                             int target_index) {
  Card *card = &player->hand[card_index];
  Entity *target = &combat->entities[target_index];
  player->entity.energy -= card->cost;
  entity_take_damage(target, 10);
  player_discard_card(player, card_index);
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

CombatPhase combat_turn(Combat *combat, Player *player, CombatAction action) {
  if (combat->phase == TURN_VICTORY || combat->phase == TURN_DEFEAT)
    return combat->phase;

  if (combat->phase == TURN_PLAYER) {
    switch (action.type) {
    case COMBAT_ACTION_PLAY_CARD:
      player_play_card(combat, player, action.card_index, action.target_index);
      break;

    case COMBAT_ACTION_END_TURN:
      combat->phase = TURN_ENEMIES;
      break;

    default:
      return combat->phase;
    }

    combat_validate(combat, player);

    if (combat->phase != TURN_ENEMIES)
      return combat->phase;
  }

  if (combat->phase == TURN_ENEMIES) {
    enemy_turn(combat, player);
    combat_validate(combat, player);
    if (combat->phase == TURN_ENEMIES) {
      player_start_turn(player);
      combat->phase = TURN_PLAYER;
    }
  }
  return combat->phase;
}
