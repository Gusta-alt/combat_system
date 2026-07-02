#ifndef CHARACTERS_H
#define CHARACTERS_H

typedef struct Enemy Enemy;

typedef struct Character {
  char name[50];
  int damage;
  int maxHp;
  int currentHp;
  int dexterity;
  int classes;
} Character;

extern Character Warrior;
extern Character Mage;
extern Character Cleric;

void warriorAttack(Character* character, Enemy* target);
void mageAttack(Character* character, Enemy* target1, Enemy* target2, Enemy* target3);
void heal(Character* character);
void doDamage(void* entity, int amount);
int isCharacterAlive(Character* character);

#endif