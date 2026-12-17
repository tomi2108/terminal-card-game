#include "entity.h"
#include "reaction.h"

int entity_resolve_exposed(Entity *entity, int base_dmg) {
  int exposed_stacks = entity_get_status_stacks(entity, STATUS_EXPOSED);
  if (exposed_stacks > 0)
    entity_consume_status(entity, STATUS_EXPOSED, 1);
  return base_dmg * (100 + 50 * exposed_stacks) / 100;
}

int entity_resolve_stagger(Entity *entity, int base_dmg) {
  int stagger_stacks = entity_get_status_stacks(entity, STATUS_STAGGER);
  int multiplier = 100 - stagger_stacks * 20;

  if (multiplier < 10)
    multiplier = 10;

  if (stagger_stacks > 0)
    entity_consume_status(entity, STATUS_STAGGER, 1);
  return base_dmg * multiplier / 100;
}

int entity_resolve_damage(Entity *attacker, Entity *target, int base_dmg) {
  int damage = entity_resolve_stagger(attacker, base_dmg);
  damage = entity_resolve_exposed(target, damage);
  return damage;
}

void entity_take_raw_damage(Entity *entity, int dmg) {
  entity->block -= dmg;
  if (entity->block < 0) {
    entity->hp -= -entity->block;
    entity->block = 0;
  }
  if (entity->hp <= 0) {
    entity->alive = false;
    entity->hp = 0;
  }
}

void entity_take_damage(Entity *attacker, Entity *target, int base_dmg) {
  if (!entity_is_alive(target))
    return;
  int dmg = entity_resolve_damage(attacker, target, base_dmg);
  entity_take_raw_damage(target, dmg);
}

void entity_add_block(Entity *entity, int block) { entity->block += block; }
void entity_heal(Entity *entity, int heal) {
  entity->hp += heal;
  if (entity->hp > entity->max_hp)
    entity->hp = entity->max_hp;
}

void entity_resolve_reaction(Entity *entity, ReactionType reaction) {
  // TODO: implement
  (void)entity;
  (void)reaction;
}

bool entity_is_alive(Entity *entity) { return entity->alive; }

void entity_apply_element(Entity *entity, Element element) {
  ReactionType reaction = get_reaction_type(entity->aura, element);
  if (reaction == REACTION_NONE) {
    entity->aura = element;
    return;
  }
  entity_resolve_reaction(entity, reaction);
}

int entity_get_status_stacks(Entity *entity, StatusType status) {
  if (!entity->statuses)
    return 0;
  for (int i = 0; i < arr_len(entity->statuses); i++) {
    if (entity->statuses[i].type == status)
      return entity->statuses[i].stacks;
  }
  return 0;
}

void entity_apply_status(Entity *entity, StatusType status, int stacks) {
  if (entity->statuses) {
    for (int i = 0; i < arr_len(entity->statuses); i++) {
      if (entity->statuses[i].type == status) {
        entity->statuses[i].stacks += stacks;
        return;
      }
    }
  }
  StatusEffect status_effect = {.stacks = stacks, .type = status};
  arr_push(entity->statuses, status_effect);
}

void entity_consume_status(Entity *entity, StatusType status, int stacks) {
  assert(entity->statuses);
  for (int i = 0; i < arr_len(entity->statuses); i++) {
    if (entity->statuses[i].type == status) {
      entity->statuses[i].stacks -= stacks;
      if (entity->statuses[i].stacks <= 0)
        arr_remove(entity->statuses, i);
    }
  }
}

void entity_resolve_passive_statuses(Entity *entity) {
  if (!entity->statuses)
    return;
  for (int i = arr_len(entity->statuses) - 1; i >= 0; i--) {
    StatusEffect status = entity->statuses[i];

    switch (status.type) {
    case STATUS_POISON:
      entity_take_raw_damage(entity, status.stacks);
      entity_consume_status(entity, status.type, 1);
      break;

    case STATUS_REGENERATION:
      entity_heal(entity, status.stacks);
      entity_consume_status(entity, status.type, 1);
      break;

    case STATUS_FREEZE:
      if (status.stacks >= 3) {
        int stun_stacks = status.stacks / 3;
        entity_apply_status(entity, STATUS_STUNNED, stun_stacks);
        entity_consume_status(entity, status.type, status.stacks);
      }
      break;

    default:
      break;
    }
  }
}

void entity_resolve_burn(Entity *entity) {
  int burn_stacks = entity_get_status_stacks(entity, STATUS_BURN);
  if (burn_stacks > 0) {
    entity_take_raw_damage(entity, burn_stacks);
    entity_consume_status(entity, STATUS_BURN, 1);
  }
}

void entity_cleanse_statuses(Entity *entity) {
  if (!entity->statuses)
    return;
  while (arr_len(entity->statuses) > 0) {
    arr_remove(entity->statuses, 0);
  }
}
