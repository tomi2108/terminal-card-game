#pragma once

#include "da.h"
#include "element.h"
#include "entity.h"
#include "json.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
  EFFECT_NONE,
  EFFECT_DAMAGE,
  EFFECT_BLOCK,
  EFFECT_HEAL,
  EFFECT_APPLY_ELEMENT,
  EFFECT_APPLY_STATUS,
  EFFECT_DRAW,
  EFFECT_GAIN_ENERGY
} EffectType;

typedef enum {
  TARGET_NONE,
  TARGET_ENEMY,
  TARGET_ALL_ENEMIES,
  TARGET_SELF
} TargetType;

typedef struct {
  EffectType type;
  TargetType target_type;
  StatusType status;
  int value;
  Element element;
} CardEffect;

typedef struct {
  int id;
  const char *name;
  const char *description;
  int cost;
  Element element;
  CardEffect *effects;
  bool starter;
} Card;

void card_parse(const t_json_value *json, Card *out);
bool card_requires_target(Card *card);
