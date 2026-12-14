#ifndef CARD_HPP
#define CARD_HPP

class Player;
class Enemy;

class Card {
public:
  char name[40] = "Fire ball";
  int mana_cost = 1;

  void use(Player *player, Enemy *enemy);
};

#endif
