#include "src/ui/combat.h"
#include "da.h"
#include "src/combat.h"
#include "src/ui/entity.h"
#include "src/ui/fonts.h"
#include "src/ui/hand.h"

#include <raylib.h>

CombatView combat_view_init(void) {
  return (CombatView){.hand = hand_view_init()};
}

void combat_view_draw(CombatView *view, Player *player, Combat *combat) {
  draw_entity_header(40, 40, player->entity);
  draw_health_bar(40, 90, player->entity);
  draw_entity_statuses(40, 145, player->entity);
  draw_energy(40, 200, *player);

  for (int i = 0; i < arr_len(combat->enemies); i++) {
    Enemy *enemy = &combat->enemies[i];
    int x = 600 + i * 450;
    draw_entity_header(x, 40, enemy->entity);
    draw_enemy_intent(x, 60, *enemy);
    draw_health_bar(x, 125, enemy->entity);
    draw_entity_statuses(x, 180, enemy->entity);
  }

  hand_view_draw(&view->hand, player->hand);
}

CombatAction get_combat_action(CombatView *view, Player *player,
                               Combat *combat) {
  if (view->hand.selected != -1) {
    return (CombatAction){.type = COMBAT_ACTION_PLAY_CARD,
                          .card_index = view->hand.selected,
                          .target_index = 0};
  }

  if (IsKeyPressed(KEY_SPACE))
    return (CombatAction){.type = COMBAT_ACTION_END_TURN};

  return (CombatAction){0};
}

void combat_view_update(CombatView *view, Player *player, Combat *combat) {
  if (combat_ended(combat))
    return;
  hand_view_update(&view->hand, player->hand);

  if (combat->phase == TURN_PLAYER) {
    CombatAction action = get_combat_action(view, player, combat);
    combat_turn(combat, player, action);
  } else {
    combat_turn(combat, player, (CombatAction){0});
  }
}

void combat_view_destroy(CombatView *view) { hand_view_destroy(&view->hand); }
