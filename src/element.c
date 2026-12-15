#include "element.h"
#include <string.h>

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
