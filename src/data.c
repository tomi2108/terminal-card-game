#include "data.h"

t_json_value *load_file(const char *path) {
  FILE *file = fopen(path, "rb");
  if (!file)
    return NULL;

  t_buffer *buffer = buffer_create();
  if (!buffer) {
    fclose(file);
    return NULL;
  }

  int ch;
  while ((ch = fgetc(file)) != EOF) {
    uint8_t byte = (uint8_t)ch;
    buffer_add(buffer, &byte, 1);
  }
  fclose(file);
  t_json_value *json = json_parse_buffer(buffer);
  buffer_destroy(buffer);
  return json;
}
#include "data.h"

static Card cards[MAX_CARDS];
static int cards_count;
static EnemyDefinition enemies[MAX_ENEMIES];
static int enemies_count;

Card *data_manager_get_cards(void) { return cards; }
int data_manager_get_cards_count(void) { return cards_count; }

EnemyDefinition *data_manager_get_enemies(void) { return enemies; }
int data_manager_get_enemies_count(void) { return enemies_count; }

static void parse_cards(t_json_value *json) {
  if (!json)
    return;
  int count = json_array_size(json);
  for (int i = 0; i < count && cards_count < MAX_CARDS; i++) {
    Card card = {0};
    card_parse(json_array_get(json, i), &card);
    cards[cards_count++] = card;
  }
}

static void parse_enemies(t_json_value *json) {
  if (!json)
    return;
  int count = json_array_size(json);
  for (int i = 0; i < count && enemies_count < MAX_ENEMIES; i++) {
    EnemyDefinition definition = {0};
    enemy_definition_parse(json_array_get(json, i), &definition);
    enemies[enemies_count++] = definition;
  }
}

void data_manager_init(void) {
  parse_cards(load_file(DATA_FOLDER "/cards/fire.json"));
  parse_cards(load_file(DATA_FOLDER "/cards/water.json"));
  parse_cards(load_file(DATA_FOLDER "/cards/ice.json"));
  parse_cards(load_file(DATA_FOLDER "/cards/electric.json"));
  parse_cards(load_file(DATA_FOLDER "/cards/earth.json"));
  parse_cards(load_file(DATA_FOLDER "/cards/wind.json"));
  parse_cards(load_file(DATA_FOLDER "/cards/grass.json"));
  parse_enemies(load_file(DATA_FOLDER "/enemies.json"));
}
