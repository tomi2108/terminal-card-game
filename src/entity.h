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

void entity_add_block(Entity *target, int block);
void entity_heal(Entity *target, int heal);
void entity_gain_energy(Entity *target, int energy);
void entity_deduct_energy(Entity *target, int energy);
bool entity_is_alive(Entity *target);
