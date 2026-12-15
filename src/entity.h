#pragma once

#include "element.h"

#include <stdbool.h>

typedef struct {
  char *name;
  int hp;
  int max_hp;
  int block;
  int energy;
  int max_energy;
  Element aura;
  bool alive;
} Entity;

void entity_take_damage(Entity *entity, int dmg);
Entity get_enemy(void);
Entity get_player(void);
