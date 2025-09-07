/*=======================================================================


      [boss.h]


                                                      Author : Marin
                                                      Date   : 2025/01/27
========================================================================*/
#ifndef BOSS_H
#define BOSS_H

#include "collision.h"
#include <DirectXMath.h>

static constexpr unsigned int BOSS_MAX = 1;

void Boss_Initialize();
void Boss_Finalize();

void Boss_Update(double elapsed_time);
void Boss_Draw();

void Boss_Create(const DirectX::XMFLOAT2& position);

bool Boss_IsEnable(int index);
Circle Boss_GetCollision(int index);

void Boss_Destroy(int index);
void Boss_Damage(int index, int damage);

// 檢查BOSS是否死亡
bool Boss_IsDead(int index);

// 獲取BOSS位置
DirectX::XMFLOAT2 Boss_GetPosition(int index);

// Boss狀態枚舉
enum BossState
{
    BOSS_STATE_IDLE,           // 待機狀態
    BOSS_STATE_ATTACK1,        // 招式一：圓形劍氣
    BOSS_STATE_ATTACK2,        // 招式二：衝鋒槍掃射
    BOSS_STATE_ATTACK3,        // 招式三：背後刺擊
    BOSS_STATE_ATTACK4,        // 招式四：衝刺斬擊
    BOSS_STATE_DEAD            // 死亡狀態
};

// Boss攻擊模式枚舉
enum BossAttackPattern
{
    BOSS_ATTACK_PATTERN_1,     // 招式一
    BOSS_ATTACK_PATTERN_2,     // 招式二
    BOSS_ATTACK_PATTERN_3,     // 招式三
    BOSS_ATTACK_PATTERN_4      // 招式四
};

#endif // !BOSS_H
