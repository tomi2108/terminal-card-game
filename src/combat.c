#include "combat.h"
#include "card.h"
#include "enemy.h"
#include "entity.h"
#include "player.h"

void resolve_enemy_attack(Player *player, Enemy *enemy, EnemyAttack *attack) {
  switch (attack->type) {
  case ENEMY_ATTACK_DAMAGE:
    entity_take_damage(&player->entity, attack->value);
    break;
  case ENEMY_ATTACK_APPLY_ELEMENT:
    // TODO: resolve reactions
    player->entity.aura = attack->element;
    break;
  case ENEMY_ATTACK_BLOCK:
    entity_add_block(&enemy->entity, attack->value);
    break;
  case ENEMY_ATTACK_HEAL:
    entity_heal(&enemy->entity, attack->value);
    break;
  case ENEMY_ATTACK_GAIN_ENERGY:
    entity_gain_energy(&enemy->entity, attack->value);
    break;
  default:
    break;
  }
}

void enemy_begin_turn(Enemy *enemy) {
  enemy->entity.aura = enemy->definition->innate_aura;
  enemy->entity.energy = enemy->definition->max_energy;
}

static void enemy_turn(Combat *combat, Player *player) {
  for (int i = 0; i < combat->enemy_count; i++) {
    Enemy *enemy = &combat->enemies[i];
    if (!entity_is_alive(&enemy->entity))
      continue;
    enemy_begin_turn(enemy);
    while (1) {
      EnemyAttack *attack = enemy_select_attack(enemy);
      if (attack == NULL)
        break;
      entity_deduct_energy(&enemy->entity, attack->cost);
      resolve_enemy_attack(player, enemy, attack);
      if (!entity_is_alive(&player->entity))
        break;
    }
  }
}

void resolve_card_effect(Player *player, Enemy *target, CardEffect effect) {
  switch (effect.type) {
  case EFFECT_DAMAGE:
    entity_take_damage(&target->entity, effect.value);
    break;
  case EFFECT_APPLY_ELEMENT:
    // TODO: check reactions and apply reactions
    target->entity.aura = effect.element;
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

void resolve_card_effects(Player *player, Enemy *target, Card *card) {
  for (int i = 0; i < card->effect_count; i++) {
    CardEffect effect = card->effects[i];
    resolve_card_effect(player, target, effect);
  }
}

void player_play_card(Combat *combat, Player *player, int card_index,
                      int target_index) {
  Card *card = &player->hand[card_index];
  Enemy *target = &combat->enemies[target_index];
  if (player->entity.energy < card->cost)
    return;

  entity_deduct_energy(&player->entity, card->cost);
  resolve_card_effects(player, target, card);
  player_discard_card(player, card_index);
}

static void combat_validate(Combat *combat, Player *player) {
  if (!entity_is_alive(&player->entity)) {
    combat->phase = TURN_DEFEAT;
    return;
  }

  int alive = 0;
  for (int i = 0; i < combat->enemy_count; i++) {
    if (entity_is_alive(&combat->enemies[i].entity))
      alive++;
  }
  if (alive == 0)
    combat->phase = TURN_VICTORY;
}

void combat_start(Combat *combat, Player *player, Enemy *enemies,
                  int enemy_count) {
  combat->enemies = enemies;
  combat->enemy_count = enemy_count;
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
