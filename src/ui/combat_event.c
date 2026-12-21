#include "src/ui/combat_event.h"
#include "da.h"
#include "src/ui/fonts.h"

#include <raylib.h>

CombatEventView combat_event_view_init(CombatEventView *views,
                                       CombatEvent event) {
  CombatEventView view = {
      .event = event,
      .elapsed_time = 0,
      .delay = 0,
      .consumed = false,
  };

  switch (event.type) {
  case COMBAT_EVENT_DAMAGE_TAKEN: {
    float pending_damage_events = 0;

    for (int i = 0; i < arr_len(views); i++) {
      if (!views[i].consumed &&
          views[i].event.type == COMBAT_EVENT_DAMAGE_TAKEN &&
          views[i].event.target_id == event.target_id)
        pending_damage_events++;
    }

    view.delay = 0.6f * pending_damage_events;
    break;
  }

  default:
    break;
  }

  return view;
}

bool combat_event_view_exists(CombatEventView *views, int event_id) {
  for (int i = 0; i < arr_len(views); i++)
    if (views[i].event.id == event_id)
      return true;
  return false;
}

void combat_event_view_update(CombatEventView *view, float delta_time) {
  if (view->consumed)
    return;

  view->elapsed_time += delta_time;

  switch (view->event.type) {
  case COMBAT_EVENT_DAMAGE_TAKEN:
    if (view->elapsed_time >= view->delay + 1.0f)
      view->consumed = true;
    break;

  default:
    view->consumed = true;
    break;
  }
}

void combat_event_view_draw(const CombatEventView *view, Player *player,
                            Combat *combat) {
  if (view->consumed || view->elapsed_time < view->delay)
    return;

  float elapsed = view->elapsed_time - view->delay;
  float progress = elapsed / 1.0f;

  switch (view->event.type) {
  case COMBAT_EVENT_DAMAGE_TAKEN: {
    if (view->event.value == 0)
      break;
    Vector2 pos = {0};

    for (int i = 0; i < arr_len(combat->enemies); i++) {
      if (combat->enemies[i].entity.id == view->event.target_id) {
        // TODO: maybe there is another way to get coords here
        pos = (Vector2){
            GetScreenWidth() / 2.f + i * GetScreenWidth() * 3 / 24.f,
            GetScreenHeight() / 2.f,
        };
        break;
      }
    }

    if (player->entity.id == view->event.target_id)
      pos = (Vector2){
          GetScreenWidth() * 3 / 24.f,
          GetScreenHeight() / 2.f,
      };

    pos.x += 100;
    pos.y += 200;
    pos.y -= progress * 40;
    unsigned char alpha = (unsigned char)(255 * (1.0f - progress));
    DrawTextEx(*font_get(FONT_UI), TextFormat("-%d", view->event.value), pos,
               50, 5, (Color){255, 0, 0, alpha});
    break;
  }

  default:
    break;
  }
}
