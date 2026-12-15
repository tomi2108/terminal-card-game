#include "card.h"

typedef struct {
  const char *name;
  EffectType type;
} EffectEntry;

static const EffectEntry effects[] = {
    {"DAMAGE", EFFECT_DAMAGE}, {"BLOCK", EFFECT_BLOCK},
    {"HEAL", EFFECT_HEAL},     {"APPLY_ELEMENT", EFFECT_APPLY_ELEMENT},
    {"DRAW", EFFECT_DRAW},     {"GAIN_ENERGY", EFFECT_GAIN_ENERGY},
};

EffectType effect_type_parse(const char *name) {
  if (!name)
    return EFFECT_NONE;
  for (size_t i = 0; i < sizeof(effects) / sizeof(effects[0]); i++) {
    if (strcmp(name, effects[i].name) == 0)
      return effects[i].type;
  }
  return EFFECT_NONE;
}

void effect_parse(const t_json_value *json, CardEffect *out) {
  json_value_int(json_object_get(json, "value"), &out->value);
  out->element =
      element_parse(json_value_string(json_object_get(json, "element")));
  out->type =
      effect_type_parse(json_value_string(json_object_get(json, "type")));
}

void card_parse(const t_json_value *json, Card *out) {
  json_value_int(json_object_get(json, "id"), &out->id);
  json_value_int(json_object_get(json, "cost"), &out->cost);

  json_value_bool(json_object_get(json, "starter"), &out->starter);

  out->name = json_value_string(json_object_get(json, "name"));
  out->element =
      element_parse(json_value_string(json_object_get(json, "element")));

  const t_json_value *effects = json_object_get(json, "effects");
  int effects_count = json_array_size(effects);
  out->effects = calloc(effects_count, sizeof(CardEffect));

  for (int i = 0; i < effects_count; i++) {
    effect_parse(json_array_get(effects, i), &out->effects[i]);
    out->effect_count++;
  }
}

bool card_clone(const Card *source, Card *out) {
  if (!source || !out)
    return false;

  *out = *source;
  out->name = NULL;
  out->effects = NULL;

  if (source->name) {
    size_t len = strlen(source->name) + 1;
    char *name = malloc(len);

    if (!name)
      return false;

    memcpy(name, source->name, len);
    out->name = name;
  }

  if (source->effect_count > 0) {
    if (!source->effects) {
      card_destroy(out);
      return false;
    }

    out->effects = malloc(sizeof(CardEffect) * source->effect_count);

    if (!out->effects) {
      card_destroy(out);
      return false;
    }

    memcpy(out->effects, source->effects,
           sizeof(CardEffect) * source->effect_count);
  }

  return true;
}

void card_destroy(Card *card) {
  if (!card)
    return;

  free((void *)card->name);
  free(card->effects);

  *card = (Card){0};
}
