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

int entity_resolve_damage(Entity *attacker, Entity *target, int base_dmg) {
  int damage = resolve_stagger(attacker, base_dmg);
  damage = resolve_exposed(target, damage);
  return damage;
}

int entity_take_raw_damage(Entity *entity, int dmg) {
  entity->block -= dmg;
  int left = entity->hp;

  if (entity->block < 0) {
    entity->hp -= -entity->block;
    entity->block = 0;
  }

  if (entity->hp <= 0) {
    entity->alive = false;
    entity->hp = 0;
    return left;
  }

  return dmg;
}

int entity_take_damage(Entity *attacker, Entity *target, int base_dmg) {
  if (!entity_is_alive(target))
    return 0;

  int dmg = entity_resolve_damage(attacker, target, base_dmg);
  assert(dmg >= 0);
  return entity_take_raw_damage(target, dmg);
}

int entity_add_block(Entity *entity, int block) {
  if (!entity_is_alive(entity))
    return 0;

  entity->block += block;
  return block;
}

int entity_heal(Entity *entity, int heal) {
  if (!entity_is_alive(entity))
    return 0;

  int left = entity->max_hp - entity->hp;
  entity->hp += heal;
  if (entity->hp > entity->max_hp) {
    entity->hp = entity->max_hp;
    return left;
  }
  return heal;
}

bool entity_is_alive(Entity *entity) { return entity != NULL && entity->alive; }
