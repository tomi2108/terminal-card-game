#include "entity.h"

void entity_take_damage(Entity *entity, int dmg) {
  entity->block -= dmg;
  if (entity->block < 0) {
    entity->hp -= -entity->block;
    entity->block = 0;
  }
}

Entity get_enemy(void) {
  return (Entity){.alive = true,
                  .energy = 3,
                  .max_energy = 3,
                  .hp = 30,
                  .max_hp = 30,
                  .name = "Goblin"};
}

void entity_add_block(Entity *target, int block) { target->block += block; }
void entity_heal(Entity *target, int heal) {
  target->hp += heal;
  if (target->hp > target->max_hp)
    target->hp = target->max_hp;
}
void entity_gain_energy(Entity *target, int energy) {
  target->energy += energy;
  if (target->energy > target->max_energy)
    target->energy = target->max_energy;
}
