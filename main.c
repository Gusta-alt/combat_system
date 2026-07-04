#include "characters.h"
#include "enemies.h"
#include "structs/queue.h"
#include "combat.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main() {
    /* Initialize random seed for any rollDex/random behavior */
    srand((unsigned)time(NULL) + (unsigned)clock());

    Combatant combatants[6];
    Character* characters[3] = {&Warrior, &Mage, &Cleric};
    Enemy* enemies[3] = {&Goblin, &Goblin, &Goblin};

    startCombat(characters, enemies, combatants);

    printf("Turn order:\n");
    for (int i = 0; i < 6; i++) {
        if (combatants[i].type == 1) {
            Character* character = (Character*)combatants[i].entity;
            printf("%s (Dexterity: %d)\n", character->name, combatants[i].dexterity);
        } else {
            Enemy* enemy = (Enemy*)combatants[i].entity;
            printf("%s (Dexterity: %d)\n", enemy->name, combatants[i].dexterity);
        }
    }

    printf("\nRunning a full round of turns...\n");
    runCombatTurns(combatants);

    system("pause");
    return 0;
}

