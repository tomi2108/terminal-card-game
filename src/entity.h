#pragma once

#include "da.h"
#include "element.h"
#include "status.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>

typedef enum {
  TARGET_NONE,
  TARGET_ENEMY,
  TARGET_ALL_ENEMIES,
  TARGET_ALL_ALLIES,
  TARGET_SELF,
  TARGET_ALLY,
} TargetType;

typedef struct Entity {
  int id;
  StatusEffect *statuses;
  char *name;
  int hp;
  int max_hp;
  int block;
  Element aura;
  bool alive;
} Entity;

void entity_take_damage(Entity *attacker, Entity *target, int base_dmg);
void entity_take_raw_damage(Entity *entity, int dmg);
void entity_add_block(Entity *target, int block);
void entity_heal(Entity *target, int heal);
bool entity_is_alive(Entity *target);

TargetType target_type_parse(const char *name);
