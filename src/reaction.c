#include "reaction.h"

#define REACTIONS_AMOUNT 26

static const ReactionRule reactions[REACTIONS_AMOUNT] = {
    {ELEMENT_FIRE, ELEMENT_WATER, REACTION_VAPORIZE},
    {ELEMENT_WATER, ELEMENT_FIRE, REACTION_VAPORIZE},

    {ELEMENT_FIRE, ELEMENT_ICE, REACTION_MELT},
    {ELEMENT_ICE, ELEMENT_FIRE, REACTION_MELT},

    {ELEMENT_WATER, ELEMENT_ICE, REACTION_FROZEN},
    {ELEMENT_ICE, ELEMENT_WATER, REACTION_FROZEN},

    {ELEMENT_WATER, ELEMENT_ELECTRIC, REACTION_ELECTRO_CHARGED},
    {ELEMENT_ELECTRIC, ELEMENT_WATER, REACTION_ELECTRO_CHARGED},

    {ELEMENT_FIRE, ELEMENT_GRASS, REACTION_BURNING},
    {ELEMENT_GRASS, ELEMENT_FIRE, REACTION_BURNING},

    {ELEMENT_FIRE, ELEMENT_WIND, REACTION_SWIRL},
    {ELEMENT_WATER, ELEMENT_WIND, REACTION_SWIRL},
    {ELEMENT_ICE, ELEMENT_WIND, REACTION_SWIRL},
    {ELEMENT_ELECTRIC, ELEMENT_WIND, REACTION_SWIRL},

    {ELEMENT_WIND, ELEMENT_FIRE, REACTION_SWIRL},
    {ELEMENT_WIND, ELEMENT_WATER, REACTION_SWIRL},
    {ELEMENT_WIND, ELEMENT_ICE, REACTION_SWIRL},
    {ELEMENT_WIND, ELEMENT_ELECTRIC, REACTION_SWIRL},

    {ELEMENT_FIRE, ELEMENT_EARTH, REACTION_CRYSTALLIZE},
    {ELEMENT_WATER, ELEMENT_EARTH, REACTION_CRYSTALLIZE},
    {ELEMENT_ICE, ELEMENT_EARTH, REACTION_CRYSTALLIZE},
    {ELEMENT_ELECTRIC, ELEMENT_EARTH, REACTION_CRYSTALLIZE},

    {ELEMENT_EARTH, ELEMENT_FIRE, REACTION_CRYSTALLIZE},
    {ELEMENT_EARTH, ELEMENT_WATER, REACTION_CRYSTALLIZE},
    {ELEMENT_EARTH, ELEMENT_ICE, REACTION_CRYSTALLIZE},
    {ELEMENT_EARTH, ELEMENT_ELECTRIC, REACTION_CRYSTALLIZE},
};

ReactionType get_reaction_type(Element current, Element applied) {
  for (int i = 0; i < REACTIONS_AMOUNT; i++) {
    ReactionRule rule = reactions[i];
    if (rule.current == current && rule.applied == applied)
      return rule.reaction;
  }
  return REACTION_NONE;
}

int resolve_reaction(Entity *caster, Entity *target, Entity **nearby,
                     ReactionType reaction) {
  switch (reaction) {
  case REACTION_SWIRL: {
    // TODO: not correct, works if wind is applied to element
    // but not the other way around
    Element aura = target->aura;
    if (nearby) {
      for (int i = 0; i < arr_len(nearby); i++) {
        Entity *near = nearby[i];
        element_apply(caster, near, NULL, aura);
      }
    }
    target->aura = aura;
    break;
  }
  case REACTION_QUICKEN:
    break;
  case REACTION_BURNING:
    status_apply(target, STATUS_BURN, 5);
    target->aura = ELEMENT_FIRE;
    break;
  case REACTION_BLOOM:
    break;
  case REACTION_CRYSTALLIZE: {
    int dmg = entity_take_damage(caster, target, 5);
    status_apply(target, STATUS_STAGGER, 5);
    entity_add_block(caster, 10);
    target->aura = ELEMENT_NONE;
    return dmg;
  }
  case REACTION_ELECTRO_CHARGED: {
    int dmg = entity_take_damage(caster, target, 10);
    target->aura = ELEMENT_ELECTRIC;
    if (nearby) {
      for (int i = 0; i < arr_len(nearby); i++) {
        Entity *near = nearby[i];
        element_apply(caster, near, NULL, ELEMENT_ELECTRIC);
      }
    }
    return dmg;
  }
  case REACTION_MELT: {
    int dmg = entity_take_damage(caster, target, 25);
    target->aura = ELEMENT_NONE;
    return dmg;
  }
  case REACTION_FROZEN:
    status_apply(target, STATUS_STUNNED, 1);
    status_apply(target, STATUS_EXPOSED, 2);
    target->aura = ELEMENT_ICE;
    break;
  case REACTION_VAPORIZE: {
    int dmg = entity_take_damage(caster, target, 15);
    entity_heal(caster, 15);
    target->aura = ELEMENT_NONE;
    return dmg;
  }
  default:
    break;
  }

  return 0;
}
