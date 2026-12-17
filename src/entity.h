#pragma once

#include "da.h"
#include "element.h"
#include "reaction.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
  TARGET_NONE,
  TARGET_ENEMY,
  TARGET_ALL_ENEMIES,
  TARGET_ALL_ALLIES,
  TARGET_SELF,
  TARGET_ALLY,
} TargetType;

typedef enum {
  STATUS_NONE,
  STATUS_BURN,
  STATUS_POISON,
  STATUS_REGENERATION,
  STATUS_FREEZE,
  STATUS_STUNNED,
  STATUS_STAGGER,
  STATUS_EXPOSED
} StatusType;

typedef struct {
  StatusType type;
  int stacks;
} StatusEffect;

typedef struct {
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

void entity_add_block(Entity *target, int block);
void entity_heal(Entity *target, int heal);
bool entity_is_alive(Entity *target);

void entity_apply_element(Entity *caster, Entity *target, Entity **nearby,
                          Element element);
void entity_apply_status(Entity *entity, StatusType status, int stacks);
void entity_resolve_passive_statuses(Entity *entity);
void entity_consume_status(Entity *entity, StatusType status, int stacks);
int entity_get_status_stacks(Entity *entity, StatusType status);
void entity_resolve_burn(Entity *entity);
void entity_cleanse_statuses(Entity *entity);

TargetType target_type_parse(const char *name);
