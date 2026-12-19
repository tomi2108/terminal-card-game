#include "src/ui/combat.h"
#include "da.h"
#include "src/combat.h"
#include "src/ui/fonts.h"
#include "src/ui/hand.h"

#include <raylib.h>

void combat_view_draw(CombatView *view, Player *player, Combat *combat) {
  DrawTextEx(*font_get(FONT_UI), player->entity.name, (Vector2){40, 40}, 32, 5,
             RAYWHITE);
  hand_view_draw(&view->hand, player->hand);
}

CombatAction get_combat_action(CombatView *view, Player *player,
                               Combat *combat) {
  if (view->hand.selected_card != -1) {
    return (CombatAction){.type = COMBAT_ACTION_PLAY_CARD,
                          .card_index = view->hand.selected_card,
                          .target_index = 0};
  }

  if (IsKeyPressed(KEY_SPACE))
    return (CombatAction){.type = COMBAT_ACTION_END_TURN};

  return (CombatAction){0};
}

void combat_view_update(CombatView *view, Player *player, Combat *combat) {
  hand_view_update(&view->hand, player->hand);

  if (combat->phase == TURN_PLAYER) {
    CombatAction action = get_combat_action(view, player, combat);
    combat_turn(combat, player, action);
  } else {
    combat_turn(combat, player, (CombatAction){0});
  }
}

void combat_view_destroy(CombatView *view) { hand_view_destroy(&view->hand); }
