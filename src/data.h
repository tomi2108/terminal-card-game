#pragma once

#include "card.h"
#include <stdint.h>

#define DATA_FOLDER "data"

void data_manager_init(void);
Card *data_manager_get_cards(void);
int data_manager_get_cards_count(void);
