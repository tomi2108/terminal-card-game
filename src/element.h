#pragma once

#include <string.h>

typedef struct Entity Entity;

typedef enum {
  ELEMENT_NONE,
  ELEMENT_FIRE,
  ELEMENT_WATER,
  ELEMENT_ICE,
  ELEMENT_ELECTRIC,
  ELEMENT_GRASS,
  ELEMENT_EARTH,
  ELEMENT_WIND
} Element;

Element element_parse(const char *element);
void element_apply(Entity *caster, Entity *target, Entity **nearby,
                   Element element);
