#include <cstdio>

void clear_screen() { printf("\033[2J\033[H"); }

class Player;
class Enemy;
class Card;

class Enemy {
  int m_hp = 300;

public:
  int hp = m_hp;
  char name[50] = "Goblin";

  int max_hp() { return m_hp; }
  void take_damage(int dmg) { hp -= dmg; }
};

class Player {
  int level = 0;
  int mana = 1;
  Card *cards[5];

public:
  int hp = 50;
  char name[50] = "Tomi";

  Player();

  int max_hp() { return level + 50; }
  int max_energy() { return level * 0.5 + 5; }

  void level_up() {
    hp += 1;
    level += 1;
  }

  void take_damage(int dmg) { hp -= dmg; }
  void end_of_turn();

  void use_card(int idx, Enemy *enemy);
};

class Card {
public:
  char name[40] = "Fire ball";
  int mana_cost = 1;

  void use(Player *player, Enemy *enemy) { enemy->take_damage(40); }
};

Player::Player() {
  for (int i = 0; i < 5; i++) {
    cards[i] = new Card();
  }
}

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

void show_ui(Player player, Enemy enemy) {
  printf("PLAYER: %s        ENEMY: %s\n", player.name, enemy.name);
  printf("\n");
  printf("HP: %d/%d         HP: %d/%d\n", player.hp, player.max_hp(), enemy.hp,
         enemy.max_hp());
}

char wait_for_input() {
  printf("Choose a card [1-4]: ");
  char input;
  scanf(" %c", &input);
  return input;
}

int main() {
  Player *player = new Player();
  Enemy *enemy = new Enemy();

  while (true) {
    clear_screen();
    show_ui(*player, *enemy);


    char input = wait_for_input();
    if (input >= '1' && input <= '4')
      player->use_card(input - '1', enemy);

    player->end_of_turn();

    if (enemy->hp <= 0) {
      player->level_up();
      delete enemy;
      enemy = new Enemy();
    }
  }

  delete player;
  delete enemy;
  return 0;
}
