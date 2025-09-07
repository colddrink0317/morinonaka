/*=======================================================================


      G[enemy.h]


                                                      Author : Marin
                                                      Date   : 2025/07/02
========================================================================*/
#ifndef ENEMY_H
#define ENEMY_H

#include "collision.h"
#include <DirectXMath.h>

static constexpr unsigned int ENEMY_MAX = 256;

void Enemy_Initialize();
void Enemy_Finalize();

void Enemy_Update(double elapsed_time);
void Enemy_Draw();

enum EnemyTypeID :int
{
    ENEMY_TYPE_CHEST01,
    ENEMY_TYPE_CHEST02,
};

void Enemy_Create(EnemyTypeID id, const DirectX::XMFLOAT2& position);

bool Enemy_IsEnable(int index);
Circle Enemy_GetCollision(int index);

void Enemy_Destory(int index);

void Enemy_Damege(int index);

#endif // !ENEMY_H
