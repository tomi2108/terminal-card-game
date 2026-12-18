#pragma once

#include "element.h"
#include "entity.h"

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
  Element current;
  Element applied;
  ReactionType reaction;
} ReactionRule;

ReactionType get_reaction_type(Element current, Element applied);
void resolve_reaction(Entity *caster, Entity *target, Entity **nearby,
                      ReactionType reaction);
