#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "card.hpp"

class Player {
  int level = 0;
  int mana = 1;
  Card *cards[5];

public:
  int hp = 50;
  char name[50] = "Tomi";

  Player();
  int max_hp();
  int max_energy();

  void level_up();

  void use_card(int idx, Enemy *enemy);
  void take_damage(int dmg);

  void end_of_turn();
};

#endif
