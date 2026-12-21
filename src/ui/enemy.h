#pragma once

#include "src/enemy.h"

#include <raylib.h>
#include <stdbool.h>

typedef struct {
  Vector2 position;
  bool hovered;
  bool selected;
} EnemyView;

EnemyView enemy_view_init(int x, int y);
void enemy_view_destroy(void);
void enemy_view_update(EnemyView *view, Enemy enemy);
void enemy_view_draw(EnemyView *view, Enemy enemy);
