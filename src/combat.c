#include "combat.h"
#include "entity.h"

void enemy_resolve_attack_effect(Entity *attacker, Entity *target,
                                 Entity **nearby, EnemyAttackEffect effect) {
  switch (effect.type) {
  case ENEMY_ATTACK_DAMAGE:
    entity_take_damage(attacker, target, effect.value);
    break;
  case ENEMY_ATTACK_APPLY_ELEMENT:
    entity_apply_element(attacker, target, nearby, effect.element);
    break;
  case ENEMY_ATTACK_APPLY_STATUS:
    entity_apply_status(target, effect.status, effect.value);
    break;
  case ENEMY_ATTACK_BLOCK:
    entity_add_block(target, effect.value);
    break;
  case ENEMY_ATTACK_HEAL:
    entity_heal(target, effect.value);
    break;
  }
}

void enemy_attack(Combat *combat, Player *player, Enemy *enemy,
                  EnemyAttack *attack) {
  Entity **nearby = NULL;
  for (int i = 0; i < arr_len(combat->enemies); i++) {
    Entity *other = &combat->enemies[i].entity;
    if (other != &enemy->entity)
      arr_push(nearby, other);
  }

  for (int i = 0; i < arr_len(attack->effects); i++) {
    EnemyAttackEffect effect = attack->effects[i];
    switch (effect.target_type) {

      // Only enemy of enemies is player
    case TARGET_ALL_ENEMIES:
    case TARGET_ENEMY:
      enemy_resolve_attack_effect(&enemy->entity, &player->entity, NULL,
                                  effect);
      break;
    case TARGET_ALL_ALLIES: {
      for (int i = 0; i < arr_len(combat->enemies); i++)
        // Maybe we should not pass in nearby here ? i am not sure
        enemy_resolve_attack_effect(&enemy->entity, &combat->enemies[i].entity,
                                    nearby, effect);
      break;
    }
    case TARGET_ALLY: {
      Entity *random_ally = nearby[rand() % arr_len(nearby)];
      enemy_resolve_attack_effect(&enemy->entity, random_ally, nearby, effect);
      break;
    }

    case TARGET_SELF:
      enemy_resolve_attack_effect(&enemy->entity, &enemy->entity, nearby,
                                  effect);
      break;

    case TARGET_NONE:
      break;
    }
  }
  entity_resolve_burn(&enemy->entity);
}

static void enemy_turn(Combat *combat, Player *player) {
  for (int i = 0; i < arr_len(combat->enemies); i++) {
    Enemy *enemy = &combat->enemies[i];
    if (!entity_is_alive(&enemy->entity))
      continue;

    enemy_start_turn(enemy);
    if (enemy->intent == -1)
      continue;

    int stun_stacks = entity_get_status_stacks(&enemy->entity, STATUS_STUNNED);
    if (stun_stacks > 0) {
      entity_consume_status(&enemy->entity, STATUS_STUNNED, 1);
      continue;
    }

    EnemyAttack *attack = &enemy->definition->attacks[enemy->intent];
    enemy_attack(combat, player, enemy, attack);
    if (!entity_is_alive(&player->entity))
      break;
    entity_resolve_passive_statuses(&enemy->entity);
  }
}

void player_turn(Combat *combat, Player *player) {
  for (int i = 0; i < arr_len(combat->enemies); i++)
    enemy_select_attack(&combat->enemies[i]);
  player_start_turn(player);
}

void resolve_card_effect(Player *player, Entity *target, Entity **nearby,
                         CardEffect effect) {
  switch (effect.type) {
  case EFFECT_DAMAGE:
    entity_take_damage(&player->entity, target, effect.value);
    break;
  case EFFECT_APPLY_ELEMENT:
    entity_apply_element(&player->entity, target, nearby, effect.element);
    break;
  case EFFECT_APPLY_STATUS:
    entity_apply_status(target, effect.status, effect.value);
    break;
  case EFFECT_BLOCK:
    entity_add_block(target, effect.value);
    break;
  case EFFECT_HEAL:
    entity_heal(target, effect.value);
    break;
  case EFFECT_GAIN_ENERGY:
    player_gain_energy(player, effect.value);
    break;
  case EFFECT_DRAW:
    player_draw(player, effect.value);
    break;
  case EFFECT_NONE:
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
        resolve_card_effect(player, &combat->enemies[i].entity, NULL, effect);
      break;
    }
    case TARGET_ENEMY: {
      Entity *target = &combat->enemies[target_index].entity;
      Entity **nearby = NULL;

      for (int i = 0; i < arr_len(combat->enemies); i++) {
        Entity *other = &combat->enemies[i].entity;
        if (other != target)
          arr_push(nearby, other);
      }

      resolve_card_effect(player, target, nearby, effect);
      break;
    }

    case TARGET_SELF:
      resolve_card_effect(player, &player->entity, NULL, effect);
      break;

      // Player has no allies... he is on his own
    case TARGET_ALLY:
    case TARGET_ALL_ALLIES:
    case TARGET_NONE:
      break;
    }
  }

  entity_resolve_burn(&player->entity);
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

bool player_skip_turn(Player *player) {
  int stun_stacks = entity_get_status_stacks(&player->entity, STATUS_STUNNED);
  if (stun_stacks <= 0)
    return false;
  entity_consume_status(&player->entity, STATUS_STUNNED, 1);
  return true;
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
      player_end_turn(player);
      combat->phase = TURN_ENEMIES;
      break;

    default:
      return combat->phase;
    }

    combat_validate(combat, player);

    if (combat_ended(combat)) {
      player_end_combat(player);
      return combat->phase;
    }

    if (combat->phase != TURN_ENEMIES)
      return combat->phase;
  }

  if (combat->phase == TURN_ENEMIES) {
    enemy_turn(combat, player);
    combat_validate(combat, player);

    if (combat_ended(combat)) {
      player_end_combat(player);
      return combat->phase;
    }

    combat->phase = TURN_PLAYER;

    if (player_skip_turn(player)) {
      player_end_turn(player);
      combat->phase = TURN_ENEMIES;
    } else {
      player_turn(combat, player);
    }

    combat_validate(combat, player);

    if (combat_ended(combat)) {
      player_end_combat(player);
      return combat->phase;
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
