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

typedef struct {
  Enemy *enemies;
  CombatPhase phase;
} Combat;

void combat_start(Combat *combat, Player *player, Enemy *enemies);
bool combat_won(Combat *combat);
bool combat_lost(Combat *combat);
bool combat_ended(Combat *combat);
int combat_alive_enemies(Combat *combat);

CombatPhase combat_turn(Combat *combat, Player *player, CombatAction action);
