#pragma once

#include "entity.h"
#include "json.h"

typedef enum {
  ENEMY_EASY,
  ENEMY_NORMAL,
  ENEMY_HARD,
  ENEMY_ELITE,
  ENEMY_BOSS
} EnemyDifficulty;

typedef enum {
  ENEMY_ATTACK_DAMAGE,
  ENEMY_ATTACK_BLOCK,
  ENEMY_ATTACK_HEAL,
  ENEMY_ATTACK_APPLY_ELEMENT,
  ENEMY_ATTACK_GAIN_ENERGY
} EnemyAttackType;

typedef struct {
  const char *name;
  EnemyAttackType type;
  int value;
  Element element;
  int weight;
  int cost;
} EnemyAttack;

typedef struct {
  int id;
  char *name;
  EnemyDifficulty difficulty;
  int tier;
  int max_hp;
  int max_energy;
  Element innate_aura;
  EnemyAttack *attacks;
  int attack_count;
} EnemyDefinition;

typedef struct {
  const EnemyDefinition *definition;
  Entity entity;
} Enemy;

void enemy_definition_parse(const t_json_value *json, EnemyDefinition *out);

Enemy enemy_init(const EnemyDefinition *definition);
void enemy_destroy(Enemy *enemy);

EnemyAttack *enemy_select_attack(Enemy *enemy);
