#include "entity.h"

static Enemy enemies[MAX_ENEMY];
static Bullet bullets[MAX_BULLET];

void Entity_Init(void)
{
    unsigned char i;
    /* TODO: 清空敌人池和子弹池 */
    i = i;
}

void Enemy_Spawn(unsigned char type, unsigned char row, unsigned char x, unsigned char hp)
{
    /* TODO: 找空位生成敌人 */
    type = type;
    row = row;
    x = x;
    hp = hp;
}

void Bullet_Spawn(unsigned char row, unsigned char x, unsigned char damage)
{
    /* TODO: 找空位生成子弹 */
    row = row;
    x = x;
    damage = damage;
}

void Enemy_UpdateAll(void)
{
    /* TODO: 敌人前进 / 攻击植物 */
}

void Bullet_UpdateAll(void)
{
    /* TODO: 子弹前进，超界销毁 */
}

void Collision_Check(unsigned char plant_type[ROWS][COLS], unsigned char plant_hp[ROWS][COLS], unsigned int *score)
{
    /* TODO: 子弹打敌人、敌人打植物 */
    plant_type = plant_type;
    plant_hp = plant_hp;
    score = score;
}

bit Enemy_HasAlive(void)
{
    /* TODO */
    return 0;
}

Enemy* Enemy_GetArray(void)
{
    return enemies;
}

Bullet* Bullet_GetArray(void)
{
    return bullets;
}

