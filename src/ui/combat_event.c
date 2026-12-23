#include "src/ui/combat_event.h"
#include "da.h"
#include "src/combat.h"
#include "src/ui/assets/fonts.h"

#include <raylib.h>

CombatEventView combat_event_view_init(CombatEventView *views,
                                       CombatEvent event) {
  CombatEventView view = {
      .event = event,
      .elapsed_time = 0,
      .delay = 0,
      .consumed = false,
  };

  float pending = 0;
  for (int i = 0; i < arr_len(views); i++) {
    if (!views[i].consumed && views[i].event.target_id == event.target_id)
      pending++;
  }
  view.delay = 0.4f * pending;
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

  if (view->elapsed_time >= view->delay + 1.0f)
    view->consumed = true;
}

void draw_floating_value(char *text, Color color, const CombatEventView *view,
                         Player *player, Combat *combat) {
  float elapsed = view->elapsed_time - view->delay;
  float progress = elapsed / 1.0f;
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
  pos.y -= progress * 60;
  color.a = (unsigned char)(255 * (1.0f - progress));
  DrawTextEx(*font_get(FONT_UI), TextFormat(text, view->event.value), pos, 80,
             5, color);
}

void combat_event_view_draw(const CombatEventView *view, Player *player,
                            Combat *combat) {
  if (view->consumed || view->elapsed_time < view->delay)
    return;

  switch (view->event.type) {
  case COMBAT_EVENT_DAMAGE_TAKEN: {
    if (view->event.value == 0)
      break;
    draw_floating_value("-%d", RED, view, player, combat);
    break;
  }
  case COMBAT_EVENT_BLOCK_GAINED: {
    if (view->event.value == 0)
      break;
    draw_floating_value("+%d", SKYBLUE, view, player, combat);
    break;
  }
  case COMBAT_EVENT_HEALED: {
    if (view->event.value == 0)
      break;
    draw_floating_value("+%d", GREEN, view, player, combat);
    break;
  }

  default:
    break;
  }
}
