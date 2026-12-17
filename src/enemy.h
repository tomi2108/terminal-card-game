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
  ENEMY_ATTACK_APPLY_STATUS
} EnemyAttackType;

typedef struct {
  EnemyAttackType type;
  TargetType target_type;
  StatusType status;
  int value;
  Element element;
} EnemyAttackEffect;

typedef struct {
  const char *name;
  EnemyAttackEffect *effects;
  int weight;
} EnemyAttack;

typedef struct {
  int id;
  char *name;
  EnemyDifficulty difficulty;
  int tier;
  int max_hp;
  Element innate_aura;
  EnemyAttack *attacks;
} EnemyDefinition;

typedef struct {
  int intent;
  const EnemyDefinition *definition;
  Entity entity;
} Enemy;

void enemy_definition_parse(const t_json_value *json, EnemyDefinition *out);

Enemy enemy_init(const EnemyDefinition *definition);

void enemy_select_attack(Enemy *enemy);
void enemy_start_turn(Enemy *enemy);
