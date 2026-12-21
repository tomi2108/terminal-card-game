#pragma once

#include "src/combat.h"

#include <stdbool.h>

typedef struct {
  CombatEvent event;
  float elapsed_time;
  float delay;
  bool consumed;
} CombatEventView;

CombatEventView combat_event_view_init(CombatEventView *views,
                                       CombatEvent event);
bool combat_event_view_exists(CombatEventView *views, int event_id);

void combat_event_view_update(CombatEventView *view, float delta_time);
void combat_event_view_draw(const CombatEventView *view, Player *player,
                            Combat *combat);
