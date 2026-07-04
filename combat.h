#include "characters.h"
#include "enemies.h"
#include "structs/queue.h"

void startCombat(Character* heroes[3], Enemy* enemies[3], Combatant Combatants[6]);
void characterBehavior(Character* character, Combatant Combatants[6]);
void runCombatTurns(Combatant Combatants[6]);
void doDamage(void* entity, int amount);
void removeDeadCombatants(Combatant Combatants[6]);
