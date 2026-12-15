#include "entity.h"

void entity_take_damage(Entity *entity, int dmg) { entity->hp -= dmg; }

Entity get_enemy(void) {
  return (Entity){.alive = true,
                  .energy = 3,
                  .max_energy = 3,
                  .hp = 30,
                  .max_hp = 30,
                  .name = "Goblin"};
}
