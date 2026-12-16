#include "combat.h"
#include "src/card.h"
#include "src/entity.h"
#include "src/player.h"

static void enemy_turn(Combat *combat, Player *player) {
  for (int i = 0; i < combat->entity_count; i++) {
    Entity *enemy = &combat->entities[i];

    if (enemy->hp <= 0)
      continue;

    entity_take_damage(&player->entity, 1);
  }
}

void resolve_card_effect(Player *player, Entity *target, CardEffect effect) {
  switch (effect.type) {
  case EFFECT_DAMAGE:
    entity_take_damage(target, effect.value);
    break;
  case EFFECT_APPLY_ELEMENT:
    // TODO: check reactions and apply reactions
    target->aura = effect.element;
    break;
  case EFFECT_BLOCK:
    entity_add_block(&player->entity, effect.value);
    break;
  case EFFECT_HEAL:
    entity_heal(&player->entity, effect.value);
    break;
  case EFFECT_GAIN_ENERGY:
    entity_gain_energy(&player->entity, effect.value);
    break;
  case EFFECT_DRAW:
    player_draw(player, effect.value);
    break;
  default:
    break;
  }
}

void resolve_card_effects(Player *player, Entity *target, Card *card) {
  for (int i = 0; i < card->effect_count; i++) {
    CardEffect effect = card->effects[i];
    resolve_card_effect(player, target, effect);
  }
}

void player_play_card(Combat *combat, Player *player, int card_index,
                      int target_index) {
  Card *card = &player->hand[card_index];
  Entity *target = &combat->entities[target_index];
  if (player->entity.energy < card->cost)
    return;

  player->entity.energy -= card->cost;
  resolve_card_effects(player, target, card);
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
