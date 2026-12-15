#include "combat.h"

void enemy_turn(Entity *player) { entity_take_damage(player, 10); };

void player_turn(char input, Player *player, Entity *enemy) {
  player_start_turn(player);
  switch (input) {
  case '1':
    entity_take_damage(enemy, 20);
    break;
  }
};

void victory(Entity *enemy) { *enemy = get_enemy(); };
