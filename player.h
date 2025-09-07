/*=======================================================================


      vC[[player.h]


                                                      Author : Marin
                                                      Date   : 2025/06/27
========================================================================*/
#ifndef PLAYER_H
#define PLAYER_H

#include "collision.h"
#include <DirectXMath.h>

void Player_Initialize(const DirectX::XMFLOAT2& position);
     
void Player_Finalize();
     
void Player_Update(double elapsed_time);
void Player_Draw();

bool Player_IsEnable();
DirectX::XMFLOAT2 Player_GetPosition();
Circle Player_GetCollision();
void Player_Destroy();

bool Player_IsDashing();
bool Player_IsInvincible();
bool Player_IsGuarding();
bool Player_IsFacingRight();
bool Player_IsJustGuarding();

// 血量系統相關函數
int Player_GetHP();
int Player_GetMaxHP();
void Player_Damage(int damage);
bool Player_IsDead();

#endif // !PLAYER_H

