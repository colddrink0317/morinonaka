#pragma once
#include <DirectXMath.h>

#define BOSS_BULLET_MAX 50

void BossBullet_Initialize();
void BossBullet_Finalize();
void BossBullet_Update(double elapsed_time);
void BossBullet_Draw();
void BossBullet_Create(const DirectX::XMFLOAT2& position, float direction_x, float direction_y);
bool BossBullet_IsEnable(int index);
void BossBullet_Destroy(int index);
struct Circle BossBullet_GetCollision(int index);
