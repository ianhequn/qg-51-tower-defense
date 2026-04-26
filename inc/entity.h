#ifndef __ENTITY_H__
#define __ENTITY_H__

#include "config.h"

typedef struct {
    unsigned char alive;
    unsigned char type;
    unsigned char row;
    unsigned char x;
    unsigned char hp;
    unsigned char atk_cd;
} Enemy;

typedef struct {
    unsigned char alive;
    unsigned char row;
    unsigned char x;
    unsigned char damage;
} Bullet;

void Entity_Init(void);
void Enemy_Spawn(unsigned char type, unsigned char row, unsigned char x, unsigned char hp);
void Bullet_Spawn(unsigned char row, unsigned char x, unsigned char damage);
void Enemy_UpdateAll(void);
void Bullet_UpdateAll(void);
void Collision_Check(unsigned char plant_type[ROWS][COLS], unsigned char plant_hp[ROWS][COLS], unsigned int *score);
bit Enemy_HasAlive(void);
Enemy* Enemy_GetArray(void);
Bullet* Bullet_GetArray(void);

#endif

