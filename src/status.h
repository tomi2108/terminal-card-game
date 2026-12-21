#pragma once

#include "da.h"
#include <stdbool.h>

typedef struct Entity Entity;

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

void status_apply(Entity *entity, StatusType status, int stacks);
void status_consume(Entity *entity, StatusType status, int stacks);
int status_get_stacks(Entity *entity, StatusType status);
void status_cleanse_all(Entity *entity);
bool status_has(Entity *entity, StatusType status);

void resolve_passive_statuses(Entity *entity);
void resolve_burn(Entity *entity);
int resolve_exposed(Entity *entity, int base_dmg);
int resolve_stagger(Entity *entity, int base_dmg);
