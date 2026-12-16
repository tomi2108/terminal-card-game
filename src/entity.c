#include "entity.h"
#include <assert.h>

void entity_take_damage(Entity *entity, int dmg) {
  entity->block -= dmg;
  if (entity->block < 0) {
    entity->hp -= -entity->block;
    entity->block = 0;
  }
  if (entity->hp <= 0) {
    entity->alive = false;
    entity->hp = 0;
  }
}

void entity_add_block(Entity *entity, int block) { entity->block += block; }
void entity_heal(Entity *entity, int heal) {
  entity->hp += heal;
  if (entity->hp > entity->max_hp)
    entity->hp = entity->max_hp;
}
void entity_gain_energy(Entity *entity, int energy) {
  entity->energy += energy;
  if (entity->energy > entity->max_energy)
    entity->energy = entity->max_energy;
}

void entity_deduct_energy(Entity *entity, int energy) {
  assert(entity->energy >= energy);
  entity->energy -= energy;
}

bool entity_is_alive(Entity *entity) { return entity->alive && entity->hp > 0; }
