#include "entity.h"

typedef struct {
  const char *name;
  TargetType type;
} TargetEntry;

static const TargetEntry targets[] = {
    {"ENEMY", TARGET_ENEMY}, {"ALL_ENEMIES", TARGET_ALL_ENEMIES},
    {"SELF", TARGET_SELF},   {"ALL_ALLIES", TARGET_ALL_ALLIES},
    {"ALLY", TARGET_ALLY},
};

TargetType target_type_parse(const char *name) {
  if (!name)
    return TARGET_NONE;
  for (size_t i = 0; i < sizeof(targets) / sizeof(targets[0]); i++) {
    if (strcmp(name, targets[i].name) == 0)
      return targets[i].type;
  }
  return TARGET_NONE;
}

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

void entity_resolve_reaction(Entity *caster, Entity *target, Entity **nearby,
                             ReactionType reaction) {
  switch (reaction) {
  case REACTION_SWIRL: {
    // TODO: not correct, works if wind is applied to element
    // but not the other way around
    Element aura = target->aura;
    if (nearby) {
      for (int i = 0; i < arr_len(nearby); i++) {
        Entity *near = nearby[i];
        entity_apply_element(caster, near, NULL, aura);
      }
    }
    target->aura = aura;
    break;
  }
  case REACTION_QUICKEN:
    break;
  case REACTION_BURNING:
    entity_apply_status(target, STATUS_BURN, 5);
    target->aura = ELEMENT_FIRE;
    break;
  case REACTION_BLOOM:
    break;
  case REACTION_CRYSTALLIZE:
    entity_take_damage(caster, target, 5);
    entity_apply_status(caster, STATUS_STAGGER, 5);
    entity_add_block(caster, 10);
    target->aura = ELEMENT_NONE;
    break;
  case REACTION_ELECTRO_CHARGED: {
    entity_take_damage(caster, target, 10);
    target->aura = ELEMENT_ELECTRIC;
    if (nearby) {
      for (int i = 0; i < arr_len(nearby); i++) {
        Entity *near = nearby[i];
        entity_apply_element(caster, near, NULL, ELEMENT_ELECTRIC);
      }
    }
    break;
  }
  case REACTION_MELT:
    entity_take_damage(caster, target, 25);
    target->aura = ELEMENT_NONE;
    break;
  case REACTION_FROZEN:
    entity_apply_status(target, STATUS_STUNNED, 1);
    entity_apply_status(target, STATUS_EXPOSED, 2);
    target->aura = ELEMENT_ICE;
    break;
  case REACTION_VAPORIZE:
    entity_take_damage(caster, target, 15);
    entity_heal(caster, 15);
    target->aura = ELEMENT_NONE;
    break;
  default:
    break;
  }
}

bool entity_is_alive(Entity *entity) { return entity->alive; }

void entity_apply_element(Entity *caster, Entity *target, Entity **nearby,
                          Element element) {
  ReactionType reaction = get_reaction_type(target->aura, element);
  if (reaction == REACTION_NONE) {
    target->aura = element;
    return;
  }
  entity_resolve_reaction(caster, target, nearby, reaction);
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
