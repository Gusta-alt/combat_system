#include "combat.h"
#include <stdio.h>
#include <stdlib.h>

void startCombat(Character* heroes[3], Enemy* enemies[3], Combatant Combatants[6]) {
    for (int i = 0; i < 3; i++) {
        Combatants[i].type = 1; // Hero
        Combatants[i].entity = heroes[i];
        rollDex(&Combatants[i]);
    }

    for (int i = 3; i < 6; i++) {
        Combatants[i].type = 2; // Enemy
        Combatants[i].entity = enemies[i - 3];
        rollDex(&Combatants[i]);
    }

    // Order the combatants based on dexterity
    orderQueue(Combatants, 6);
}

void characterBehavior(Character* character, Combatant Combatants[6]) {
    for (int i = 0; i < 6; i++) {
        if (Combatants[i].type == 1) { // Hero
            Character* currentCharacter = (Character*)Combatants[i].entity;
            if (currentCharacter == character) {
                if (currentCharacter->classes == 1) { // Warrior
                    Enemy* target = NULL;
                    for (int j = 0; j < 6; j++) {
                        if (Combatants[j].type == 2 && Combatants[j].entity) {
                            target = (Enemy*)Combatants[j].entity;
                            break;
                        }
                    }
                    if (target) {
                        warriorAttack(currentCharacter, target);
                    }
                } else if (currentCharacter->classes == 2) { // Mage
                    mageAttack(currentCharacter, (Enemy*)Combatants[3].entity, (Enemy*)Combatants[4].entity, (Enemy*)Combatants[5].entity);
                } else if (currentCharacter->classes == 3) { // Cleric
                    heal(currentCharacter);
                }
            }
        }
    }
}

void doDamage(void* entity, int amount) {
    if (entity == NULL) return;

    // Check if the entity is a Character
    Character* character = (Character*)entity;
    if (character->currentHp > 0) {
        character->currentHp -= amount;
        if (character->currentHp < 0) {
            character->currentHp = 0;
        }
    }
}

void runCombatTurns(Combatant Combatants[6]) {
    for (int i = 0; i < 6; i++) {
        if (Combatants[i].type == 1) { // Hero turn
            Character* character = (Character*)Combatants[i].entity;
            if (character != NULL && character->currentHp > 0) {
                characterBehavior(character, Combatants);
            }
        } else if (Combatants[i].type == 2) { // Enemy turn
            Enemy* enemy = (Enemy*)Combatants[i].entity;
            if (enemy != NULL && enemy->currentHp > 0) {
                Character* target = NULL;
                int aliveHeroes = 0;

                for (int j = 0; j < 6; j++) {
                    if (Combatants[j].type == 1) {
                        Character* hero = (Character*)Combatants[j].entity;
                        if (hero != NULL && hero->currentHp > 0) {
                            aliveHeroes++;
                        }
                    }
                }

                if (aliveHeroes > 0) {
                    int chosenHero = rand() % aliveHeroes;
                    int currentHero = 0;

                    for (int j = 0; j < 6; j++) {
                        if (Combatants[j].type == 1) {
                            Character* hero = (Character*)Combatants[j].entity;
                            if (hero != NULL && hero->currentHp > 0) {
                                if (currentHero == chosenHero) {
                                    target = hero;
                                    break;
                                }
                                currentHero++;
                            }
                        }
                    }
                }

                if (target != NULL) {
                    doDamage(target, 2);
                    printf("%s attacks %s for 2 damage!\n", enemy->name, target->name);
                }
            }
        }
    }
}

void removeDeadCombatants(Combatant Combatants[6]) {
    for (int i = 0; i < 6; i++) {
        if (Combatants[i].type == 1) { // Hero
            Character* character = (Character*)Combatants[i].entity;
            if (character != NULL && character->currentHp <= 0) {
                Combatants[i].entity = NULL;
            }
        } else if (Combatants[i].type == 2) { // Enemy
            Enemy* enemy = (Enemy*)Combatants[i].entity;
            if (enemy != NULL && enemy->currentHp <= 0) {
                Combatants[i].entity = NULL;
            }
        }
    }
}




