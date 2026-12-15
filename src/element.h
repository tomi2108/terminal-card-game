#pragma once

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
