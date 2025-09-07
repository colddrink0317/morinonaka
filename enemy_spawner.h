/*=======================================================================


      G[enemy_spawner.h]


                                                      Author : Marin
                                                      Date   : 2025/07/02
========================================================================*/
#ifndef ENEMY_SPAWNER
#define ENEMY_SPAWNER

#include <DirectXMath.h>
#include "enemy.h"

void EnemySpawner_Initialize();
void EnemySpawner_Finalize();

void EnemySpawner_Update(double elapsed_time);

void EnemySpawner_Create(const DirectX::XMFLOAT2& position, 
    EnemyTypeID id, double spawn_time, double spawn_rate, int spawn_count);

#endif // !ENEMY_SPAWNER

