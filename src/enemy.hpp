#ifndef ENEMY_HPP
#define ENEMY_HPP

class Enemy {
  int m_hp = 300;

public:
  int hp = m_hp;
  char name[50] = "Goblin";

  int max_hp();
  void take_damage(int dmg);
};

#endif
