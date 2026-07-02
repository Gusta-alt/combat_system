#include "queue.h"
#include <stdlib.h>

void rollDex(Combatant* combatant) {
    int roll = 1 + (rand() % 20); // Roll a d20, keeping the result between 1 and 20
    combatant->dexterity = roll;
}

void orderQueue(Combatant* combatants, int size) {
    // Simple bubble sort based on dexterity
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (combatants[j].dexterity < combatants[j + 1].dexterity) {
                Combatant temp = combatants[j];
                combatants[j] = combatants[j + 1];
                combatants[j + 1] = temp;
            }
        }
    }
}