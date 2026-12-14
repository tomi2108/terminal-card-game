#include "enemy.hpp"

int Enemy::max_hp() { return m_hp; }
void Enemy::take_damage(int dmg) { hp -= dmg; }
