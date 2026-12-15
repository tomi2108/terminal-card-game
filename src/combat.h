#pragma once

#include "entity.h"
#include "player.h"

typedef enum {
  TURN_PLAYER,
  TURN_ENEMIES,
  TURN_VICTORY,
  TURN_DEFEAT
} CombatPhase;

void enemy_turn(Entity *player);

void player_turn(char input, Player *player, Entity *enemy);

void victory(Entity *enemy);
void defeat(Entity *player);
