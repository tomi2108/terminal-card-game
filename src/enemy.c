#include "enemy.h"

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
    {"APPLY_ELEMENT", ENEMY_ATTACK_APPLY_ELEMENT},
    {"GAIN_ENERGY", ENEMY_ATTACK_GAIN_ENERGY},
};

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

static void attack_parse(const t_json_value *json, EnemyAttack *out) {
  out->cost = 0;
  json_value_int(json_object_get(json, "cost"), &out->cost);
  out->name = json_value_string(json_object_get(json, "name"));
  out->type =
      attack_type_parse(json_value_string(json_object_get(json, "type")));
  out->value = 0;
  json_value_int(json_object_get(json, "value"), &out->value);
  out->weight = 0;
  json_value_int(json_object_get(json, "weight"), &out->weight);
  out->element =
      element_parse(json_value_string(json_object_get(json, "element")));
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

  out->max_energy = 0;
  json_value_int(json_object_get(stats, "energy"), &out->max_energy);
  const char *aura = json_value_string(json_object_get(stats, "aura"));
  out->innate_aura = aura ? element_parse(aura) : ELEMENT_NONE;

  const t_json_value *attacks = json_object_get(json, "attacks");
  int count = json_array_size(attacks);
  out->attacks = calloc(count, sizeof(EnemyAttack));
  out->attack_count = count;
  for (int i = 0; i < count; i++)
    attack_parse(json_array_get(attacks, i), &out->attacks[i]);
}

Enemy enemy_init(const EnemyDefinition *definition) {
  return (Enemy){.definition = definition,
                 .entity = {.name = definition->name,
                            .hp = definition->max_hp,
                            .max_hp = definition->max_hp,
                            .block = 0,
                            .energy = definition->max_energy,
                            .max_energy = definition->max_energy,
                            .aura = definition->innate_aura,
                            .alive = true}};
}

void enemy_destroy(Enemy *enemy) {
  if (!enemy)
    return;
  memset(enemy, 0, sizeof(*enemy));
}

bool can_use_attack(Enemy *enemy, EnemyAttack *attack) {
  return attack->cost <= enemy->entity.energy && attack->weight > 0;
}

EnemyAttack *enemy_select_attack(Enemy *enemy) {
  const EnemyDefinition *definition = enemy->definition;
  if (!definition->attacks || definition->attack_count <= 0)
    return NULL;

  int total_weight = 0;
  for (int i = 0; i < definition->attack_count; i++) {
    EnemyAttack *attack = &definition->attacks[i];
    if (!can_use_attack(enemy, attack))
      continue;
    total_weight += attack->weight;
  }

  if (total_weight <= 0)
    return NULL;
  int roll = rand() % total_weight;
  for (int i = 0; i < definition->attack_count; i++) {
    EnemyAttack *attack = &definition->attacks[i];
    if (!can_use_attack(enemy, attack))
      continue;
    if (roll < attack->weight)
      return attack;
    roll -= attack->weight;
  }

  return NULL;
}
