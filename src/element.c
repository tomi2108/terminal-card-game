#include "element.h"
#include "entity.h"
#include "reaction.h"

typedef struct {
  const char *name;
  Element element;
} ElementEntry;

static const ElementEntry elements[] = {
    {"FIRE", ELEMENT_FIRE},   {"WATER", ELEMENT_WATER},
    {"ICE", ELEMENT_ICE},     {"ELECTRIC", ELEMENT_ELECTRIC},
    {"GRASS", ELEMENT_GRASS}, {"EARTH", ELEMENT_EARTH},
    {"WIND", ELEMENT_WIND},
};

Element element_parse(const char *name) {
  if (!name)
    return ELEMENT_NONE;

  for (size_t i = 0; i < sizeof(elements) / sizeof(elements[0]); i++) {
    if (strcmp(name, elements[i].name) == 0)
      return elements[i].element;
  }

  return ELEMENT_NONE;
}

int element_apply(Entity *caster, Entity *target, Entity **nearby,
                  Element element) {
  ReactionType reaction = get_reaction_type(target->aura, element);
  if (reaction == REACTION_NONE) {
    target->aura = element;
    return 0;
  }
  int dmg = resolve_reaction(caster, target, nearby, reaction);
  return dmg;
}
