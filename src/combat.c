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
  default:
    break;
  }
}
static void enemy_turn(Combat *combat, Player *player) {
  for (int i = 0; i < arr_len(combat->enemies); i++) {
    Enemy *enemy = &combat->enemies[i];
    if (!entity_is_alive(&enemy->entity))
      continue;
    enemy_start_turn(enemy);
    if (enemy->intent == -1)
      break;
    EnemyAttack *attack = &enemy->definition->attacks[enemy->intent];
    resolve_enemy_attack(player, enemy, attack);
    if (!entity_is_alive(&player->entity))
      break;
  }
}

void player_turn(Combat *combat, Player *player) {
  for (int i = 0; i < arr_len(combat->enemies); i++)
    enemy_select_attack(&combat->enemies[i]);
  player_start_turn(player);
}

void resolve_card_effect(Player *player, Entity *entity, CardEffect effect) {
  switch (effect.type) {
  case EFFECT_DAMAGE:
    entity_take_damage(entity, effect.value);
    break;
  case EFFECT_APPLY_ELEMENT:
    // TODO: check reactions and apply reactions
    entity->aura = effect.element;
    break;
  case EFFECT_BLOCK:
    entity_add_block(entity, effect.value);
    break;
  case EFFECT_HEAL:
    entity_heal(entity, effect.value);
    break;
  case EFFECT_GAIN_ENERGY:
    player_gain_energy(player, effect.value);
    break;
  case EFFECT_DRAW:
    player_draw(player, effect.value);
    break;
  default:
    break;
  }
}

void player_play_card(Combat *combat, Player *player, int card_index,
                      int target_index) {
  Card *card = &player->hand[card_index];
  if (player->energy < card->cost)
    return;
  player_deduct_energy(player, card->cost);

  for (int i = 0; i < arr_len(card->effects); i++) {
    CardEffect effect = card->effects[i];
    switch (effect.target_type) {
    case TARGET_ALL_ENEMIES: {
      for (int i = 0; i < arr_len(combat->enemies); i++)
        resolve_card_effect(player, &combat->enemies[i].entity, effect);
      break;
    }
    case TARGET_ENEMY:
      resolve_card_effect(player, &combat->enemies[target_index].entity,
                          effect);
      break;

    case TARGET_SELF:
      resolve_card_effect(player, &player->entity, effect);
      break;

    default:
      break;
    }
  }

  player_discard_card(player, card_index);
}

static void combat_validate(Combat *combat, Player *player) {
  if (!entity_is_alive(&player->entity)) {
    combat->phase = TURN_DEFEAT;
    return;
  }

  if (combat_alive_enemies(combat) == 0)
    combat->phase = TURN_VICTORY;
}

void combat_start(Combat *combat, Player *player, Enemy *enemies) {
  combat->enemies = enemies;
  combat->phase = TURN_PLAYER;
  player_start_combat(player);
  player_turn(combat, player);
}

CombatPhase combat_turn(Combat *combat, Player *player, CombatAction action) {
  if (combat_ended(combat))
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
    if (!combat_ended(combat)) {
      combat->phase = TURN_PLAYER;
      player_turn(combat, player);
    }
  }
  return combat->phase;
}

bool combat_won(Combat *combat) { return combat->phase == TURN_VICTORY; }
bool combat_lost(Combat *combat) { return combat->phase == TURN_DEFEAT; }
bool combat_ended(Combat *combat) {
  return combat_won(combat) || combat_lost(combat);
}

int combat_alive_enemies(Combat *combat) {
  int count = 0;
  for (int i = 0; i < arr_len(combat->enemies); i++) {
    if (entity_is_alive(&combat->enemies[i].entity))
      count++;
  }
  return count;
}
