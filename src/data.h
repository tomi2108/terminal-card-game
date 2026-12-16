#pragma once

#include "card.h"
#include "enemy.h"
#include <stdint.h>

#define DATA_FOLDER "data"

#define MAX_ENEMIES 512
#define MAX_CARDS 512

void data_manager_init(void);
void data_manager_destroy(void);

Card *data_manager_get_cards(void);
int data_manager_get_cards_count(void);

EnemyDefinition *data_manager_get_enemies(void);
int data_manager_get_enemies_count(void);
