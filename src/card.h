#pragma once

#include "element.h"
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
  CardEffect *effects;
  int effect_count;
  bool starter;
} Card;

void card_parse(const t_json_value *json, Card *out);
bool card_clone(const Card *source, Card *out);
void card_destroy(Card *card);
