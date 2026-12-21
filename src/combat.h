#pragma once

#include "card.h"
#include "da.h"
#include "enemy.h"
#include "player.h"
#include "status.h"
#include <stdlib.h>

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

typedef enum {
  COMBAT_EVENT_DAMAGE_TAKEN,
  COMBAT_EVENT_HEALED,
  COMBAT_EVENT_BLOCK_GAINED,
  COMBAT_EVENT_ELEMENT_APPLIED,
} CombatEventType;

typedef struct {
  int id;
  CombatEventType type;
  int value;
  int target_id;
} CombatEvent;

typedef struct {
  Enemy *enemies;
  CombatPhase phase;
  CombatEvent *events;
} Combat;

Combat combat_start(Player *player, Enemy *enemies);
bool combat_won(Combat *combat);
bool combat_lost(Combat *combat);
bool combat_ended(Combat *combat);
int combat_alive_enemies(Combat *combat);

CombatPhase combat_turn(Combat *combat, Player *player, CombatAction action);
