#include "src/combat.h"
#include "da.h"
#include "src/card.h"
#include "src/game.h"
#include "src/ui/assets/sprites.h"
#include "src/ui/combat_event.h"
#include "src/ui/components/hand.h"
#include "src/ui/enemy.h"
#include "src/ui/entity.h"
#include "src/ui/screen.h"
#include "src/ui/screens/card_selection.h"
#include "src/ui/screens/combat.h"

#include <math.h>
#include <raylib.h>

// TODO: maybe move inside self.ctx?
Combat current_combat;

static void on_enter(Screen *self, Game *game) {
  self->ctx = malloc(sizeof(CombatView));
  CombatView *view = self->ctx;
  view->event_views = NULL;
  view->enemy_views = NULL;
  view->mode = COMBAT_VIEW_MODE_CARD_SELECT;
  view->target = -1;
  view->hand = hand_view_init();

  for (int i = 0; i < arr_len(current_combat.enemies); i++) {
    int enemy_x = GetScreenWidth() / 2 + i * GetScreenWidth() * 3 / 24;
    int enemy_y = GetScreenHeight() / 2;
    EnemyView enemy_view = enemy_view_init(enemy_x, enemy_y);
    arr_push(view->enemy_views, enemy_view);
  }
}

static void on_leave(Screen *self, Game *game) {
  CombatView *view = self->ctx;
  hand_view_destroy(&view->hand);
  arr_free(view->enemy_views);
  arr_free(view->event_views);
  free(self->ctx);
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

static void render(Screen *self, Game *game) {
  Player *player = &game->player;
  CombatView *view = self->ctx;

  draw_background();
  int x = GetScreenWidth() * 3 / 24;
  int y = GetScreenHeight() / 2;

  draw_entity_header(x, y, player->entity);
  draw_health_bar(x, y + 50, player->entity);
  draw_entity_statuses(x, y + 105, player->entity);
  draw_energy(x, y + 160, *player);

  for (int i = 0; i < arr_len(current_combat.enemies); i++) {
    Enemy *enemy = &current_combat.enemies[i];
    enemy_view_draw(&view->enemy_views[i], *enemy);
  }

  hand_view_draw(&view->hand, player->hand);

  for (int i = 0; i < arr_len(view->event_views); i++)
    combat_event_view_draw(&view->event_views[i], player, &current_combat);
}

CombatAction get_combat_action(CombatView *view, Player *player) {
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

static void update(Screen *self, Game *game) {
  Player *player = &game->player;
  CombatView *view = self->ctx;

  for (int i = 0; i < arr_len(current_combat.events); i++) {
    CombatEvent event = current_combat.events[i];
    if (combat_event_view_exists(view->event_views, event.id))
      continue;
    CombatEventView event_view =
        combat_event_view_init(view->event_views, event);
    arr_push(view->event_views, event_view);
  }

  for (int i = 0; i < arr_len(view->event_views); i++)
    combat_event_view_update(&view->event_views[i], game->delta_time);

  if (combat_ended(&current_combat))
    return;

  view->target = -1;

  if (view->mode == COMBAT_VIEW_MODE_CARD_SELECT)
    hand_view_update(&view->hand, player->hand);

  if (current_combat.phase == TURN_PLAYER) {
    if (view->mode == COMBAT_VIEW_MODE_ENEMY_SELECT) {
      for (int i = 0; i < arr_len(view->enemy_views); i++) {
        enemy_view_update(&view->enemy_views[i], current_combat.enemies[i]);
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

    CombatAction action = get_combat_action(view, player);
    combat_turn(&current_combat, player, action);
  } else {
    combat_turn(&current_combat, player, (CombatAction){0});
  }

  if (combat_won(&current_combat))
    card_selection_start(game);
}

Screen combat_screen = {
    .on_enter = on_enter,
    .on_leave = on_leave,
    .update = update,
    .render = render,
};

Enemy *get_random_wave(void) {
  // TODO: replace when we have multiple combats
  EnemyDefinition *definitions = data_manager_get_enemies();
  int definitions_count = data_manager_get_enemies_count();

  Enemy *wave = NULL;
  int enemy_count = (rand() % 3) + 1;
  for (int i = 0; i < enemy_count; i++) {
    int enemy = rand() % definitions_count;
    arr_push(wave, enemy_init(&definitions[enemy]));
  }
  return wave;
}

void combat_screen_start(Game *game) {
  current_combat = combat_start(&game->player, get_random_wave());
  screen_push(game, combat_screen);
}
