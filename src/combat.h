#pragma once

#include "entity.h"
#include "player.h"

typedef enum {
  TURN_PLAYER,
  TURN_ENEMIES,
  TURN_VICTORY,
  TURN_DEFEAT
} CombatPhase;

typedef enum {
  COMBAT_ACTION_NONE,
  COMBAT_ACTION_PLAY_CARD,
  COMBAT_ACTION_END_TURN
} CombatActionType;

typedef struct {
  CombatActionType type;
  int card_index;
  int target_index;
} CombatAction;

typedef struct {
  Entity *entities;
  int entity_count;
  CombatPhase phase;
} Combat;

void combat_start(Combat *combat, Player *player, Entity *enemies,
                  int enemy_count);

CombatPhase combat_turn(Combat *combat, Player *player, CombatAction action);
