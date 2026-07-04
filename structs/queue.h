#ifndef QUEUE_H
#define QUEUE_H

#include "../characters.h"
#include "../enemies.h"

typedef struct {
  int type; //1 for hero, 2 for enemy
  void* entity; // Pointer to either a Character or Enemy
  int dexterity; // Used for turn order
} Combatant;

void rollDex(Combatant* combatant);
void orderQueue(Combatant* combatants, int size);

#endif