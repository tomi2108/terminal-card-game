#include "status.h"
#include "entity.h"

int get_status_index(Entity *entity, StatusType status) {
  if (!entity || !entity->statuses)
    return -1;
  for (int i = 0; i < arr_len(entity->statuses); i++)
    if (entity->statuses[i].type == status)
      return i;

  return -1;
}

int status_get_stacks(Entity *entity, StatusType status) {
  int i = get_status_index(entity, status);
  if (i == -1)
    return 0;
  return entity->statuses[i].stacks;
}

void status_apply(Entity *entity, StatusType status, int stacks) {
  int i = get_status_index(entity, status);
  if (i != -1)
    entity->statuses[i].stacks += stacks;
  else {
    StatusEffect status_effect = {.stacks = stacks, .type = status};
    arr_push(entity->statuses, status_effect);
  }
}

void status_consume(Entity *entity, StatusType status, int stacks) {
  int i = get_status_index(entity, status);
  if (i == -1)
    return;
  entity->statuses[i].stacks -= stacks;
  if (entity->statuses[i].stacks <= 0)
    arr_remove(entity->statuses, i);
}

void status_cleanse_all(Entity *entity) {
  if (!entity->statuses)
    return;
  while (arr_len(entity->statuses) > 0)
    arr_remove(entity->statuses, 0);
}

bool status_has(Entity *entity, StatusType status) {
  return entity->statuses && status_get_stacks(entity, status) > 0;
}

void resolve_passive_statuses(Entity *entity) {
  if (!entity->statuses)
    return;
  for (int i = arr_len(entity->statuses) - 1; i >= 0; i--) {
    StatusEffect status = entity->statuses[i];

    switch (status.type) {
    case STATUS_POISON:
      entity_take_raw_damage(entity, status.stacks);
      status_consume(entity, status.type, 1);
      break;

    case STATUS_REGENERATION:
      entity_heal(entity, status.stacks);
      status_consume(entity, status.type, 1);
      break;

    case STATUS_FREEZE:
      if (status.stacks >= 3) {
        int stun_stacks = status.stacks / 3;
        status_apply(entity, STATUS_STUNNED, stun_stacks);
        status_consume(entity, status.type, status.stacks);
      }
      break;

    default:
      break;
    }
  }
}

int resolve_exposed(Entity *entity, int base_dmg) {
  int exposed_stacks = status_get_stacks(entity, STATUS_EXPOSED);
  if (status_has(entity, STATUS_EXPOSED))
    status_consume(entity, STATUS_EXPOSED, 1);
  return base_dmg * (100 + 50 * exposed_stacks) / 100;
}

int resolve_stagger(Entity *entity, int base_dmg) {
  int stagger_stacks = status_get_stacks(entity, STATUS_STAGGER);
  int multiplier = 100 - stagger_stacks * 20;

  if (multiplier < 10)
    multiplier = 10;

  if (stagger_stacks > 0)
    status_consume(entity, STATUS_STAGGER, 1);
  return base_dmg * multiplier / 100;
}

int resolve_burn(Entity *entity) {
  int burn_stacks = status_get_stacks(entity, STATUS_BURN);
  if (burn_stacks > 0) {
    int dmg = entity_take_raw_damage(entity, burn_stacks);
    status_consume(entity, STATUS_BURN, 1);
    return dmg;
  }
  return 0;
}
