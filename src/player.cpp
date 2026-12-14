#include "player.hpp"

Player::Player() {
  for (int i = 0; i < 5; i++) {
    cards[i] = new Card();
  }
}

int Player::max_hp() { return level + 50; }
int Player::max_energy() { return level * 0.5 + 5; }

void Player::level_up() {
  hp += 1;
  level += 1;
}

void Player::take_damage(int dmg) { hp -= dmg; }

void Player::end_of_turn() {
  mana = 3;
  // draw new card
}

void Player::use_card(int idx, Enemy *enemy) {
  if (idx < 0 || idx >= 5)
    return;

  if (mana < cards[idx]->mana_cost)
    return;

  mana -= cards[idx]->mana_cost;
  cards[idx]->use(this, enemy);
}
