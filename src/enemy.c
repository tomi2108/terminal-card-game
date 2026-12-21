#include "enemy.h"
#include "entity.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  const char *name;
  EnemyDifficulty difficulty;
} DifficultyEntry;

typedef struct {
  const char *name;
  EnemyAttackType type;
} AttackTypeEntry;

static const DifficultyEntry difficulties[] = {
    {"EASY", ENEMY_EASY},   {"NORMAL", ENEMY_NORMAL}, {"HARD", ENEMY_HARD},
    {"ELITE", ENEMY_ELITE}, {"BOSS", ENEMY_BOSS},
};

static const AttackTypeEntry attack_types[] = {
    {"DAMAGE", ENEMY_ATTACK_DAMAGE},
    {"BLOCK", ENEMY_ATTACK_BLOCK},
    {"HEAL", ENEMY_ATTACK_HEAL},
    {"APPLY_ELEMENT", ENEMY_ATTACK_APPLY_ELEMENT}};

static EnemyDifficulty difficulty_parse(const char *name) {
  if (!name)
    return ENEMY_EASY;
  for (size_t i = 0; i < sizeof(difficulties) / sizeof(difficulties[0]); i++) {
    if (strcmp(name, difficulties[i].name) == 0)
      return difficulties[i].difficulty;
  }
  return ENEMY_EASY;
}

static EnemyAttackType attack_type_parse(const char *name) {
  if (!name)
    return ENEMY_ATTACK_DAMAGE;
  for (size_t i = 0; i < sizeof(attack_types) / sizeof(attack_types[0]); i++) {
    if (strcmp(name, attack_types[i].name) == 0)
      return attack_types[i].type;
  }
  return ENEMY_ATTACK_DAMAGE;
}

static void attack_effect_parse(const t_json_value *json,
                                EnemyAttackEffect *out) {
  out->type =
      attack_type_parse(json_value_string(json_object_get(json, "type")));
  out->target_type = target_type_parse(
      json_value_string(json_object_get(json, "target_type")));
  out->value = 0;
  json_value_int(json_object_get(json, "value"), &out->value);
  out->element =
      element_parse(json_value_string(json_object_get(json, "element")));
}

static void attack_parse(const t_json_value *json, EnemyAttack *out) {
  out->name = json_value_string(json_object_get(json, "name"));
  out->weight = 0;
  json_value_int(json_object_get(json, "weight"), &out->weight);

  const t_json_value *effects = json_object_get(json, "effects");
  int effects_count = json_array_size(effects);
  for (int i = 0; i < effects_count; i++) {
    EnemyAttackEffect effect = {0};
    attack_effect_parse(json_array_get(effects, i), &effect);
    arr_push(out->effects, effect);
  }
}

void enemy_definition_parse(const t_json_value *json, EnemyDefinition *out) {
  if (!json || !out)
    return;
  out->id = 0;
  json_value_int(json_object_get(json, "id"), &out->id);
  out->name = (char *)json_value_string(json_object_get(json, "name"));
  out->difficulty =
      difficulty_parse(json_value_string(json_object_get(json, "difficulty")));

  out->tier = 0;
  json_value_int(json_object_get(json, "tier"), &out->tier);

  const t_json_value *stats = json_object_get(json, "stats");

  out->max_hp = 0;
  json_value_int(json_object_get(stats, "hp"), &out->max_hp);

  const char *aura = json_value_string(json_object_get(stats, "aura"));
  out->innate_aura = aura ? element_parse(aura) : ELEMENT_NONE;

  const t_json_value *attacks = json_object_get(json, "attacks");
  int attacks_count = json_array_size(attacks);
  for (int i = 0; i < attacks_count; i++) {
    EnemyAttack attack = {0};
    attack_parse(json_array_get(attacks, i), &attack);
    arr_push(out->attacks, attack);
  }
}

Enemy enemy_init(const EnemyDefinition *definition) {
  static int last_id = 0;
  last_id++;
  return (Enemy){.definition = definition,
                 .intent = -1,
                 .entity = {.id = last_id,
                            .name = definition->name,
                            .hp = definition->max_hp,
                            .max_hp = definition->max_hp,
                            .block = 0,
                            .aura = definition->innate_aura,
                            .alive = true}};
}

void enemy_start_turn(Enemy *enemy) {
  enemy->entity.aura = enemy->definition->innate_aura;
}

bool can_use_attack(EnemyAttack *attack) { return attack->weight > 0; }

void enemy_select_attack(Enemy *enemy) {
  const EnemyDefinition *definition = enemy->definition;
  if (!definition->attacks || arr_len(definition->attacks) <= 0) {
    enemy->intent = -1;
    return;
  }

  int total_weight = 0;
  for (int i = 0; i < arr_len(definition->attacks); i++) {
    EnemyAttack *attack = &definition->attacks[i];
    if (!can_use_attack(attack))
      continue;
    total_weight += attack->weight;
  }

  if (total_weight <= 0) {
    enemy->intent = -1;
    return;
  }

  int roll = rand() % total_weight;
  for (int i = 0; i < arr_len(definition->attacks); i++) {
    EnemyAttack *attack = &definition->attacks[i];
    if (!can_use_attack(attack))
      continue;
    if (roll < attack->weight) {
      enemy->intent = i;
      return;
    }
    roll -= attack->weight;
  }
}
