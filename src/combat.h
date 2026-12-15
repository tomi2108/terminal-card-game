#pragma once

#include "entity.h"
#include "player.h"

typedef enum {
  TURN_PLAYER,
  TURN_ENEMIES,
  TURN_VICTORY,
  TURN_DEFEAT
} CombatPhase;

typedef struct {
  Entity *entities;
  int entity_count;
  CombatPhase phase;
} Combat;

void combat_start(Combat *combat, Player *player, Entity *enemies,
                  int enemy_count);
CombatPhase combat_turn(Combat *combat, Player *player, char input);
