/*=======================================================================


      e[bullet.h]


                                                      Author : Marin
                                                      Date   : 2025/07/01
========================================================================*/
#ifndef BULLET_H
#define BULLET_H

#include "collision.h"
#include <DirectXMath.h>

static constexpr unsigned int BULLET_MAX = 1024;

void Bullet_Initialize();
void Bullet_Finalize();

void Bullet_Update(double elapsed_time);
void Bullet_Draw();

void Bullet_Create(const DirectX::XMFLOAT2& position,
                   float direction_x, float direction_y,
                   int shot_count,
                   const DirectX::XMFLOAT2& inherit_velocity,
                   float inherit_lead_seconds);

void Bullet_CreateCurved(const DirectX::XMFLOAT2& position,
                        const DirectX::XMFLOAT2& target_position,
                        int shot_count);

bool Bullet_IsEnable(int index);
Circle Bullet_GetCollision(int index);

void Bullet_Destroy(int index);

#endif // !BULLET_H
