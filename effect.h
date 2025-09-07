/*=======================================================================


      G[effect.h]


                                                      Author : Marin
                                                      Date   : 2025/07/04
========================================================================*/
#ifndef EFFECT_H
#define EFFECT_H

#include <DirectXMath.h>
#include "collision.h"

void Effect_Initialize();
void Effect_Finalize();
      
void Effect_Update();
void Effect_Draw();

void Effect_Create(const DirectX::XMFLOAT2& position);
void Effect_Create_NoSound(const DirectX::XMFLOAT2& position);
void Effect_CreateDoubleJump(const DirectX::XMFLOAT2& position);
void Effect_CreateDash(const DirectX::XMFLOAT2& position, bool facingRight);

// Boss招式效果
void Effect_CreateBossAttack1(const DirectX::XMFLOAT2& position); // 招式1特效（motion1.png 基本序列 4 張）
void Effect_CreateBossAttack1_Tail(const DirectX::XMFLOAT2& position); // 招式1特效（半血追加：再播放第3、4張）

// 判定：玩家是否被招式1的特效範圍擊中（以特效實際尺寸為半徑的近似圓形）
bool Effect_IsPlayerHitByBossAttack1(const Circle& playerCollision);
// 判定：玩家是否被招式2的特效範圍擊中（矩形區域）
bool Effect_IsPlayerHitByBossAttack2(const Circle& playerCollision);
// 判定：玩家是否被招式3的特效範圍擊中（以特效實際尺寸為半徑的近似圓形）
bool Effect_IsPlayerHitByBossAttack3(const Circle& playerCollision);
// 判定：玩家是否被招式4的特效範圍擊中（矩形區域）
bool Effect_IsPlayerHitByBossAttack4(const Circle& playerCollision);

void Effect_CreateBossAttack2(const DirectX::XMFLOAT2& position, bool facingRight); // 衝鋒槍掃射
void Effect_CreateBossAttack3(const DirectX::XMFLOAT2& position, bool facingRight); // 背後刺擊
void Effect_CreateBossAttack4(const DirectX::XMFLOAT2& position, bool facingRight); // 衝刺斬擊

// 外部變數宣告
extern int g_ShieldPtnId; // shield.png 動畫模式ID

#endif // !EFFECT_H

