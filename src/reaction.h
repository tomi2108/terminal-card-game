#pragma once

#include "element.h"

typedef enum {
  REACTION_NONE,
  REACTION_VAPORIZE,
  REACTION_MELT,
  REACTION_FROZEN,
  REACTION_ELECTRO_CHARGED,
  REACTION_BURNING,
  REACTION_BLOOM,
  REACTION_QUICKEN,
  REACTION_SWIRL,
  REACTION_CRYSTALLIZE
} ReactionType;

typedef struct {
  Element first;
  Element second;
  ReactionType reaction;
} ReactionRule;
