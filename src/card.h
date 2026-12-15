#pragma once

#include "element.h"

typedef enum {
  EFFECT_DAMAGE,
  EFFECT_BLOCK,
  EFFECT_HEAL,
  EFFECT_APPLY_ELEMENT,
  EFFECT_DRAW,
  EFFECT_GAIN_ENERGY
} EffectType;

typedef struct {
  EffectType type;
  int value;
  Element element;
} CardEffect;

typedef struct {
  int id;
  const char *name;
  int cost;
  Element element;
  CardEffect effects[4];
  int effect_count;
} Card;
