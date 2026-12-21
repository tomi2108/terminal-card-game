#include "data.h"
#include "da.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

static Card *cards;
static EnemyDefinition *enemies;

Card *data_manager_get_cards(void) { return cards; }
int data_manager_get_cards_count(void) { return arr_len(cards); }

EnemyDefinition *data_manager_get_enemies(void) { return enemies; }
int data_manager_get_enemies_count(void) { return arr_len(enemies); }

static void parse_cards(t_json_value *json) {
  if (!json)
    return;
  int count = json_array_size(json);
  for (int i = 0; i < count; i++) {
    Card card = {0};
    card_parse(json_array_get(json, i), &card);
    arr_push(cards, card);
  }
}

static void parse_enemies(t_json_value *json) {
  if (!json)
    return;
  int count = json_array_size(json);
  for (int i = 0; i < count; i++) {
    EnemyDefinition definition = {0};
    enemy_definition_parse(json_array_get(json, i), &definition);
    arr_push(enemies, definition);
  }
}

static void load_directory(const char *path, void (*parser)(t_json_value *)) {
  DIR *dir = opendir(path);
  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    const char *name = entry->d_name;
    size_t len = strlen(name);
    if (len < 5 || strcmp(name + len - 5, ".json") != 0)
      continue;
    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s/%s", path, name);
    t_json_value *json = load_file(filepath);
    if (!json)
      continue;
    parser(json);
  }
  closedir(dir);
}

void data_manager_init(void) {
  load_directory(DATA_FOLDER "/cards", parse_cards);
  load_directory(DATA_FOLDER "/enemies", parse_enemies);
}

void data_manager_destroy(void) {
  arr_free(cards);
  arr_free(enemies);
}
