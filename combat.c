#include "combat.h"

void startCombat(Character* player, Enemy* enemy, Combatant* Combatants[6]) {
  for(int i = 0; i < 3; i++) {
        combatants[i].type = 1; // Hero
        combatants[i].entity = characters[i];
        combatants[i].dexterity = 0;
        rollDex(&combatants[i]);
    }

    for(int i = 3; i < 6; i++) {
        combatants[i].type = 2; // Enemy
        combatants[i].entity = enemies[i - 3];
        combatants[i].dexterity = 0;
        rollDex(&combatants[i]);
    }

    orderQueue(combatants, 6);
}
