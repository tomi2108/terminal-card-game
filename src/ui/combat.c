#include "src/ui/combat.h"
#include "da.h"
#include "src/card.h"
#include "src/combat.h"
#include "src/ui/combat_event.h"
#include "src/ui/enemy.h"
#include "src/ui/entity.h"
#include "src/ui/hand.h"
#include "src/ui/sprites.h"

#include <math.h>
#include <raylib.h>

CombatView combat_view_init(Combat *combat) {
  CombatView view = {
      .mode = COMBAT_VIEW_MODE_CARD_SELECT,
      .target = -1,
      .hand = hand_view_init(),
  };

  for (int i = 0; i < arr_len(combat->enemies); i++) {
    int enemy_x = GetScreenWidth() / 2 + i * GetScreenWidth() * 3 / 24;
    int enemy_y = GetScreenHeight() / 2;
    EnemyView enemy_view = enemy_view_init(enemy_x, enemy_y);
    arr_push(view.enemy_views, enemy_view);
  }

  return view;
}

void draw_background(void) {
  Sprite background = sprite_get("combat_bg");
  float screen_width = GetScreenWidth();
  float screen_height = GetScreenHeight();
  float scale = fmaxf(screen_width / background.texture.width,
                      screen_height / background.texture.height);
  float width = background.texture.width * scale;
  float height = background.texture.height * scale;
  Rectangle source = {0, 0, background.texture.width,
                      background.texture.height};
  Rectangle dest = {(screen_width - width) / 2, (screen_height - height) / 2,
                    width, height};
  DrawTexturePro(background.texture, source, dest, (Vector2){0, 0}, 0, WHITE);
}

void combat_view_draw(CombatView *view, Player *player, Combat *combat) {
  draw_background();
  int x = GetScreenWidth() * 3 / 24;
  int y = GetScreenHeight() / 2;

  draw_entity_header(x, y, player->entity);
  draw_health_bar(x, y + 50, player->entity);
  draw_entity_statuses(x, y + 105, player->entity);
  draw_energy(x, y + 160, *player);

  for (int i = 0; i < arr_len(combat->enemies); i++) {
    Enemy *enemy = &combat->enemies[i];
    enemy_view_draw(&view->enemy_views[i], *enemy);
  }

  hand_view_draw(&view->hand, player->hand);

  for (int i = 0; i < arr_len(view->event_views); i++)
    combat_event_view_draw(&view->event_views[i], player, combat);
}

CombatAction get_combat_action(CombatView *view, Player *player,
                               Combat *combat) {
  int target = view->target;
  int card = view->hand.selected;

  if (card != -1) {
    if (card_requires_target(&player->hand[card]) && target != -1) {
      view->mode = COMBAT_VIEW_MODE_CARD_SELECT;
      view->hand.selected = -1;
      view->target = -1;

      return (CombatAction){
          .type = COMBAT_ACTION_PLAY_CARD,
          .card_index = card,
          .target_index = target,
      };
    }

    if (!card_requires_target(&player->hand[card])) {
      view->mode = COMBAT_VIEW_MODE_CARD_SELECT;
      view->hand.selected = -1;
      view->target = -1;

      return (CombatAction){
          .type = COMBAT_ACTION_PLAY_CARD,
          .card_index = card,
      };
    }
  }

  if (IsKeyPressed(KEY_SPACE))
    return (CombatAction){.type = COMBAT_ACTION_END_TURN};

  return (CombatAction){0};
}

void combat_view_update(CombatView *view, Player *player, Combat *combat,
                        float delta_time) {
  for (int i = 0; i < arr_len(combat->events); i++) {
    CombatEvent event = combat->events[i];
    if (combat_event_view_exists(view->event_views, event.id))
      continue;
    CombatEventView event_view =
        combat_event_view_init(view->event_views, event);
    arr_push(view->event_views, event_view);
  }

  for (int i = 0; i < arr_len(view->event_views); i++)
    combat_event_view_update(&view->event_views[i], delta_time);

  if (combat_ended(combat))
    return;

  view->target = -1;

  if (view->mode == COMBAT_VIEW_MODE_CARD_SELECT)
    hand_view_update(&view->hand, player->hand);

  if (combat->phase == TURN_PLAYER) {
    if (view->mode == COMBAT_VIEW_MODE_ENEMY_SELECT) {
      for (int i = 0; i < arr_len(view->enemy_views); i++) {
        enemy_view_update(&view->enemy_views[i], combat->enemies[i]);
        if (view->enemy_views[i].selected)
          view->target = i;
      }
    }

    if (view->hand.selected != -1) {
      if (card_requires_target(&player->hand[view->hand.selected]))
        view->mode = COMBAT_VIEW_MODE_ENEMY_SELECT;
    }

    if (view->mode == COMBAT_VIEW_MODE_ENEMY_SELECT &&
        IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
      view->mode = COMBAT_VIEW_MODE_CARD_SELECT;
      view->hand.selected = -1;
    }

    CombatAction action = get_combat_action(view, player, combat);
    combat_turn(combat, player, action);
  } else {
    combat_turn(combat, player, (CombatAction){0});
  }
}

void combat_view_destroy(CombatView *view) {
  hand_view_destroy(&view->hand);
  arr_free(view->enemy_views);
  arr_free(view->event_views);
}
