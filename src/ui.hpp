#ifndef UI_HPP
#define UI_HPP

#include "enemy.hpp"
#include "player.hpp"

void clear_screen();
void show_ui(Player player, Enemy enemy);
char wait_for_input();

#endif
