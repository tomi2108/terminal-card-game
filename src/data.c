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

Card cards[512];
int cards_count;

Card *data_manager_get_cards(void) { return cards; }
int data_manager_get_cards_count(void) { return cards_count; }

void parse_cards(t_json_value *json) {
  if (!json) {
    // TODO: handle error
    return;
  }
  int count = json_array_size(json);
  for (int i = 0; i < count; i++) {
    Card card = {0};
    card_parse(json_array_get(json, i), &card);
    cards[i] = card;
    cards_count++;
  }
}

void data_manager_init(void) {
  parse_cards(load_file(DATA_FOLDER "/cards.json"));
}
