#ifndef ENEMIES_H
#define ENEMIES_H

typedef struct Character Character;

typedef struct Enemy {
  char name[50];
  int damage;
  int maxHp;
  int currentHp;
  int dexterity;
} Enemy;

extern Enemy Goblin;

int isEnemyAlive(Enemy* enemy);
void enemyAttack(Enemy* enemy, Character* target);

#endif
