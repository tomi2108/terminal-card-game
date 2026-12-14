#include "card.hpp"
#include "enemy.hpp"
#include "player.hpp"

void Card::use(Player *player, Enemy *enemy) { enemy->take_damage(40); }
