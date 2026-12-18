#include "src/ui/combat.h"
#include "src/ui/card.h"

#include <raylib.h>

void combat_draw(Player player, Combat combat) {
  // TODO: draw the combat ui
  card_draw(player.hand[0], (Vector2){400, 500});
  DrawText(player.entity.name, 40, 40, 32, RAYWHITE);
}
