#pragma once

#include "src/entity.h"
#include "src/player.h"

void draw_health_bar(int x, int y, Entity entity);
void draw_energy(int x, int y, Player player);
void draw_enemy_intent(int x, int y, Enemy enemy);
void draw_entity_header(int x, int y, Entity entity);
void draw_entity_statuses(int x, int y, Entity entity);
