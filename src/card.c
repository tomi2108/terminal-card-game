#include "card.h"
#include "data.h"
#include "entity.h"
#include <stdlib.h>

typedef struct {
  const char *name;
  EffectType type;
} EffectEntry;

typedef struct {
  const char *name;
  StatusType type;
} StatusEntry;

static const EffectEntry effects[] = {
    {"DAMAGE", EFFECT_DAMAGE},
    {"BLOCK", EFFECT_BLOCK},
    {"HEAL", EFFECT_HEAL},
    {"APPLY_ELEMENT", EFFECT_APPLY_ELEMENT},
    {"DRAW", EFFECT_DRAW},
    {"GAIN_ENERGY", EFFECT_GAIN_ENERGY},
    {"APPLY_STATUS", EFFECT_APPLY_STATUS},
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

static const StatusEntry statuses[] = {
    {"BURN", STATUS_BURN},
    {"POISON", STATUS_POISON},
    {"REGENERATION", STATUS_REGENERATION},
    {"FREEZE", STATUS_FREEZE},
    {"EXPOSED", STATUS_EXPOSED},
    {"STAGGER", STATUS_STAGGER},
    {"STUNNED", STATUS_STUNNED},
};

StatusType status_type_parse(const char *name) {
  if (!name)
    return STATUS_NONE;
  for (size_t i = 0; i < sizeof(statuses) / sizeof(statuses[0]); i++) {
    if (strcmp(name, statuses[i].name) == 0)
      return statuses[i].type;
  }
  return STATUS_NONE;
}

void effect_parse(const t_json_value *json, CardEffect *out) {
  json_value_int(json_object_get(json, "value"), &out->value);
  out->element =
      element_parse(json_value_string(json_object_get(json, "element")));
  out->type =
      effect_type_parse(json_value_string(json_object_get(json, "type")));
  out->target_type = target_type_parse(
      json_value_string(json_object_get(json, "target_type")));
  out->status =
      status_type_parse(json_value_string(json_object_get(json, "status")));
}

void card_parse(const t_json_value *json, Card *out) {
  json_value_int(json_object_get(json, "id"), &out->id);
  json_value_int(json_object_get(json, "cost"), &out->cost);

  json_value_bool(json_object_get(json, "starter"), &out->starter);

  out->name = json_value_string(json_object_get(json, "name"));
  out->description = json_value_string(json_object_get(json, "description"));
  out->element =
      element_parse(json_value_string(json_object_get(json, "element")));

  const t_json_value *effects = json_object_get(json, "effects");
  int effects_count = json_array_size(effects);
  for (int i = 0; i < effects_count; i++) {
    CardEffect effect = {0};
    effect_parse(json_array_get(effects, i), &effect);
    arr_push(out->effects, effect);
  }
}

bool card_requires_target(Card *card) {
  for (int i = 0; i < arr_len(card->effects); i++) {
    if (card->effects[i].target_type == TARGET_ENEMY)
      return true;
  }
  return false;
}

Card get_random_card(Element element) {
  Card *cards = data_manager_get_cards();
  int count = data_manager_get_cards_count();

  Card *element_cards = NULL;
  for (int i = 0; i < count; i++) {
    if (cards[i].element != element)
      continue;
    arr_push(element_cards, cards[i]);
  }

  // TODO: maybe implement rarities here
  int random = rand() % arr_len(element_cards);
  Card card = element_cards[random];
  arr_free(element_cards);
  return card;
}
