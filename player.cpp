#define _CRT_SECURE_NO_WARNINGS
/*=======================================================================


      [player.cpp]


                                                      Author : Marin
                                                      Date   : 2025/06/27
========================================================================*/
#include "player.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "sprite.h"
#include "texture.h"
#include "sprite_anim.h"
#include "camera.h"
#include "key_logger.h"
#include "bullet.h"
#include "collision.h"
#include "map.h"
#include "effect.h"
#include "boss.h"
#include "Audio.h"
#include <stdio.h>
#include <windows.h>
#include "mouse.h"

static XMFLOAT2 g_PlayerPosition{ 0.0f, 0.0f };
static XMFLOAT2 g_PlayerVelocity{ 0.0f, 0.0f }; //x
static int g_PlayerTexId = -1;
static Circle g_PlayerCollision{ {0.0f,0.0f},22.5f };
static bool g_PlayerEnable = true;

// 動畫相關
static int g_PlayerWalkAnimId = -1;
static int g_PlayerWalkAnimPlayerId = -1;
static bool g_PlayerIsMoving = false;

static bool g_PlayerOnGround = false;
static int g_PlayerJumpCount = 0;
static constexpr int PLAYER_MAX_JUMP = 2;
static constexpr float PLAYER_JUMP_SPEED = -900.0f;
static constexpr float PLAYER_GRAVITY = 2000.0f;

static bool g_PlayerDashing = false;
static float g_PlayerDashTimer = 0.0f;
static constexpr float PLAYER_DASH_TIME = 0.3f;
static constexpr float PLAYER_DASH_SPEED = 1200.0f;
static float g_PlayerDashCooldown = 0.0f;
static constexpr float PLAYER_DASH_COOLDOWN_TIME = 0.5f;
static bool g_PlayerInvincible = false;
static bool g_PlayerGodMode = false; // 解除全域無敵
static bool g_PlayerDashUsedInAir = false; // 

static bool g_PlayerGuarding = false;

static bool g_PlayerFacingRight = true;

// 滑鼠瞄準用（簡化版，只用於面向boss）
static DirectX::XMFLOAT2 g_PlayerAimDir{ 1.0f, 0.0f };
static bool g_MouseLeftPrev = false;
static bool g_MouseRightPrev = false;

static constexpr float PLAYER_JUST_GUARD_WINDOW = 0.15f; // 0.15
static float g_PlayerJustGuardTimer = 0.0f;

static int g_PlayerShotCount = 0;
static float g_PlayerShootCooldown = 0.0f;
static constexpr float PLAYER_SHOOT_COOLDOWN_TIME = 0.143f; // 0.143 (70%頻率)

// 追蹤上一次射擊時玩家位置，用於消除由玩家移動造成的子彈聚集
static bool g_PlayerHasLastShot = false;
static DirectX::XMFLOAT2 g_PlayerLastShotPos{ 0.0f, 0.0f };

// 血量系統
static int g_PlayerHP = 5;
static int g_PlayerMaxHP = 5;
static int g_PlayerHealthTexId = -1; // bread.png 貼圖ID
static bool g_PlayerIsDead = false;
static float g_PlayerDamageInvincibleTimer = 0.0f; // 受傷後無敵時間
static constexpr float PLAYER_DAMAGE_INVINCIBLE_TIME = 1.0f; // 受傷後1秒無敵

// 音效系統
static int g_PlayerHitSoundId = -1; // hit.wav 音效ID

void Player_Initialize(const XMFLOAT2& position)
{
    g_PlayerPosition = position;
    g_PlayerVelocity = { 0.0f, 0.0f };
    g_PlayerEnable = true;
    g_PlayerTexId = Texture_Load(L"Fox.png");
    
    // 檢查紋理載入是否成功
    char debugMsg[256];
    sprintf(debugMsg, "=== PLAYER INITIALIZE ===\n");
    OutputDebugStringA(debugMsg);
    sprintf(debugMsg, "Player Initialize - Texture ID: %d\n", g_PlayerTexId);
    OutputDebugStringA(debugMsg);
    
    g_PlayerOnGround = false;
    g_PlayerJumpCount = 0;
    g_PlayerDashing = false;
    g_PlayerDashTimer = 0.0f;
    g_PlayerInvincible = false;
    g_PlayerDashUsedInAir = false;
    g_PlayerGuarding = false;
    g_PlayerFacingRight = true;
    g_PlayerJustGuardTimer = 0.0f;
    g_PlayerShotCount = 0;
    g_PlayerShootCooldown = 0.0f;
    g_PlayerAimDir = { 1.0f, 0.0f };

    // 瞄準指示器已移除，不再載入相關資源
    
    // 初始化血量系統
    g_PlayerHP = g_PlayerMaxHP;
    g_PlayerIsDead = false;
    g_PlayerDamageInvincibleTimer = 0.0f;
    g_PlayerHealthTexId = Texture_Load(L"bread.png");
    
    // 載入音效
    g_PlayerHitSoundId = LoadAudio("hit.wav");
    
    sprintf(debugMsg, "Player Initialize - Health Texture ID: %d\n", g_PlayerHealthTexId);
    OutputDebugStringA(debugMsg);
    
    // 初始化行走動畫
    // 先嘗試2幀動畫，確保沒有空白幀
    g_PlayerWalkAnimId = SpriteAnim_RegisterPattern(
        g_PlayerTexId,           // 紋理ID
        2,                       // 總幀數 - 先試2幀
        2,                       // 水平幀數 - 先試2幀
        0.2,                     // 每幀持續時間（秒）- 稍微慢一點
        {15, 22},               // 每幀大小
        {0, 0},                 // 起始位置
        true                    // 循環播放
    );
    
    // 創建動畫播放器
    g_PlayerWalkAnimPlayerId = SpriteAnim_CreatePlayer(g_PlayerWalkAnimId);
    
    sprintf(debugMsg, "Player Initialize - Anim Pattern ID: %d, Anim Player ID: %d\n", g_PlayerWalkAnimId, g_PlayerWalkAnimPlayerId);
    OutputDebugStringA(debugMsg);
    sprintf(debugMsg, "=== PLAYER INITIALIZE COMPLETE ===\n");
    OutputDebugStringA(debugMsg);
    
    g_PlayerIsMoving = false;
}

void Player_Finalize()
{
    // 清理動畫資源
    if (g_PlayerWalkAnimPlayerId >= 0) {
        SpriteAnim_DestroyPlayer(g_PlayerWalkAnimPlayerId);
        g_PlayerWalkAnimPlayerId = -1;
    }
    
    // 清理音效資源
    if (g_PlayerHitSoundId >= 0) {
        UnloadAudio(g_PlayerHitSoundId);
        g_PlayerHitSoundId = -1;
    }
}

void Player_Update(double elapsed_time)
{
    if (!g_PlayerEnable) return;

    // XMFLOAT2XMVECTOR
    XMFLOAT2 pos = g_PlayerPosition;
    XMFLOAT2 vel = g_PlayerVelocity;

    // WASD 水平移動（A/D）
    float move = 0.0f;
    if (KeyLogger_IsPressed(KK_A)) {
        move -= 1.0f;
    }
    if (KeyLogger_IsPressed(KK_D)) {
        move += 1.0f;
    }
    if (!g_PlayerDashing) {
        vel.x = move * 400.0f; // 400
    }
    
    // 更新移動狀態（用於動畫控制）
    g_PlayerIsMoving = (abs(move) > 0.1f && g_PlayerOnGround && !g_PlayerDashing);
    
    // 更新受傷後無敵時間
    if (g_PlayerDamageInvincibleTimer > 0.0f) {
        g_PlayerDamageInvincibleTimer -= (float)elapsed_time;
        if (g_PlayerDamageInvincibleTimer <= 0.0f) {
            g_PlayerDamageInvincibleTimer = 0.0f;
        }
    }
    
    // 調試信息 - 每3秒顯示一次移動狀態（已確認正常，可註釋）
    /*
    static double debugTimer = 0.0;
    debugTimer += elapsed_time;
    if (debugTimer >= 3.0) {
        printf("Player Debug - Moving: %s, Position: (%.1f, %.1f), OnGround: %s, Anim Player ID: %d, Texture ID: %d\n", 
               g_PlayerIsMoving ? "Yes" : "No", pos.x, pos.y, g_PlayerOnGround ? "Yes" : "No", g_PlayerWalkAnimPlayerId, g_PlayerTexId);
        debugTimer = 0.0;
    }
    */

    // 
    if (!g_PlayerDashing) {
        vel.y += PLAYER_GRAVITY * (float)elapsed_time;
    }

    // 取得滑鼠狀態（用於射擊和衝刺）
    Mouse_State mouseState{};
    Mouse_GetState(&mouseState);
    
    // 讓角色永遠面向boss
    {
        XMFLOAT2 bossPos = Boss_GetPosition(0);
        if (bossPos.x != 0.0f || bossPos.y != 0.0f) {
            // 計算從角色到boss的方向
            float aimX = bossPos.x - pos.x;
            float aimY = bossPos.y - pos.y;
            float len = sqrtf(aimX * aimX + aimY * aimY);
            if (len > 0.001f) {
                g_PlayerAimDir.x = aimX / len;
                g_PlayerAimDir.y = aimY / len;
            }
            
            // 角色翻面以面向boss為主
            g_PlayerFacingRight = (g_PlayerAimDir.x >= 0.0f);
        }
    }

    // 跳躍：W、Left Alt 或 Space 皆可（保留舊鍵位以相容）
    if ((KeyLogger_IsTrigger(KK_W) || KeyLogger_IsTrigger(KK_LEFTALT) || KeyLogger_IsTrigger(KK_SPACE)) && g_PlayerJumpCount < PLAYER_MAX_JUMP) {
        if (g_PlayerJumpCount == 0) {
            // 
            vel.y = PLAYER_JUMP_SPEED;
        } else {
            // 50%
            vel.y = PLAYER_JUMP_SPEED * 0.5f;
            // 1/3
            XMFLOAT2 effectPos = { pos.x, pos.y + 22.0f }; // 661/322
            Effect_CreateDoubleJump(effectPos);
        }
        g_PlayerJumpCount++;
        g_PlayerOnGround = false;
    }

    // 衝刺：方向以鍵盤為優先（A/D），無鍵時依面向；加入0.5秒冷卻；同時播放Dash特效
    bool rightTrigger = mouseState.rightButton && !g_MouseRightPrev;
    bool dashRequested = rightTrigger || KeyLogger_IsTrigger(KK_L); // 右鍵或L鍵觸發
    if (g_PlayerDashCooldown > 0.0f) {
        g_PlayerDashCooldown -= (float)elapsed_time;
    }
    if (!g_PlayerDashing && !g_PlayerDashUsedInAir && dashRequested && g_PlayerDashCooldown <= 0.0f) {
        g_PlayerDashing = true;
        g_PlayerDashTimer = PLAYER_DASH_TIME;
        g_PlayerInvincible = true;
        g_PlayerDashUsedInAir = true; // 
        // 方向：鍵盤 A/D 優先，否則依面向
        float dashDir = 0.0f;
        if (KeyLogger_IsPressed(KK_A)) dashDir -= 1.0f;
        if (KeyLogger_IsPressed(KK_D)) dashDir += 1.0f;
        if (dashDir == 0.0f) dashDir = g_PlayerFacingRight ? 1.0f : -1.0f;
        vel.x = dashDir * PLAYER_DASH_SPEED;
        vel.y = 0.0f; // 
        // 特效：依最終方向決定朝向
        Effect_CreateDash(pos, dashDir > 0.0f);
        // 設定冷卻
        g_PlayerDashCooldown = PLAYER_DASH_COOLDOWN_TIME;
    }
    if (g_PlayerDashing) {
        g_PlayerDashTimer -= (float)elapsed_time;
        if (g_PlayerDashTimer <= 0.0f) {
            g_PlayerDashing = false;
            g_PlayerInvincible = false;
        }
    }

    // Left Shift
    g_PlayerGuarding = KeyLogger_IsPressed(KK_LEFTSHIFT);

    // Just Guard
    if (KeyLogger_IsTrigger(KK_LEFTSHIFT)) {
        g_PlayerJustGuardTimer = PLAYER_JUST_GUARD_WINDOW;
    }
    if (g_PlayerJustGuardTimer > 0.0f) {
        g_PlayerJustGuardTimer -= (float)elapsed_time;
        if (g_PlayerJustGuardTimer < 0.0f) g_PlayerJustGuardTimer = 0.0f;
    }

    // 射擊：滑鼠左鍵或K鍵按住連發（受冷卻時間限制），自動瞄準boss
    if (g_PlayerShootCooldown <= 0.0f && (mouseState.leftButton || KeyLogger_IsPressed(KK_K))) {
        // 獲取boss位置
        XMFLOAT2 bossPos = Boss_GetPosition(0); // 假設boss索引為0
        
        // 如果boss存在且未死亡，則發射曲線子彈
        if (bossPos.x != 0.0f || bossPos.y != 0.0f) {
            Bullet_CreateCurved(pos, bossPos, g_PlayerShotCount);
            g_PlayerShotCount++;
            g_PlayerShootCooldown = PLAYER_SHOOT_COOLDOWN_TIME;
        }
    }
    
    // 
    if (g_PlayerShootCooldown > 0.0f) {
        g_PlayerShootCooldown -= (float)elapsed_time;
    }

    // 
    pos.x += vel.x * (float)elapsed_time;
    pos.y += vel.y * (float)elapsed_time;
    
    //  - 
    Box playerBox = { {pos.x, pos.y}, 22.5f, 33.0f };
    
    float floor_top_y;
    float wall_side_x;
    bool is_wall_left;
    

    
    if (Map_HitJudgementBoxVSMap(playerBox, &floor_top_y, &wall_side_x, &is_wall_left)) {
        
        // 
        if (floor_top_y != FLT_MAX) {
            pos.y = floor_top_y - 33.0f; // player66
            g_PlayerOnGround = true;
            // 
            if (vel.y >= 0.0f) {
                g_PlayerJumpCount = 0;
                g_PlayerDashUsedInAir = false; // 
            }
            vel.y = 0.0f;
            

        }
        
        //  - 
        if (is_wall_left || wall_side_x > 0.0f) {
            if (is_wall_left) {
                // 
                pos.x = wall_side_x + 22.5f; // player45
            } else {
                // 
                pos.x = wall_side_x - 22.5f;
            }
            vel.x = 0.0f;
            

        }
    } else {
        g_PlayerOnGround = false;
    }
    
    // 與Boss的碰撞檢測 - 衝刺時跳過碰撞檢測
    if (!g_PlayerDashing) {
        for (int i = 0; i < BOSS_MAX; i++) {
            if (Boss_IsEnable(i)) {
                Circle bossCollision = Boss_GetCollision(i);
                Circle playerCollision = { {pos.x, pos.y}, 22.5f };
                
                // 檢查是否重疊
                float dx = pos.x - bossCollision.center.x;
                float dy = pos.y - bossCollision.center.y;
                float distance = sqrtf(dx * dx + dy * dy);
                float minDistance = playerCollision.radius + bossCollision.radius;
                
                if (distance < minDistance) {
                    // 發生碰撞，將Player推開
                    if (distance > 0.0f) {
                        float pushDistance = minDistance - distance;
                        float pushX = (dx / distance) * pushDistance;
                        float pushY = (dy / distance) * pushDistance;
                        
                        pos.x += pushX;
                        pos.y += pushY;
                    } else {
                        // 如果完全重疊，向隨機方向推開
                        pos.x += 5.0f;
                        pos.y += 5.0f;
                    }
                }
            }
        }
    }
    
    // 
    g_PlayerPosition = pos;
    g_PlayerVelocity = vel;

    // 更新滑鼠前一幀狀態（用於觸發判斷）
    g_MouseLeftPrev = mouseState.leftButton;
    g_MouseRightPrev = mouseState.rightButton;
}

void Player_Draw()
{
    if (!g_PlayerEnable) return;
    
    // Player - g_PlayerPosition
    XMFLOAT2 camera_offset = Camera_GetWorldOffset();
    float screen_x = g_PlayerPosition.x - camera_offset.x - 22.5f;
    float screen_y = g_PlayerPosition.y - camera_offset.y - 33.0f;
    
    // 根據移動狀態選擇繪製方式
    bool flipX = !g_PlayerFacingRight;
    
    // 受傷時閃爍效果
    XMFLOAT4 playerColor = {1.0f, 1.0f, 1.0f, 1.0f};
    if (g_PlayerDamageInvincibleTimer > 0.0f) {
        // 受傷時閃爍（每0.1秒切換一次）
        float flashTime = (float)((int)(g_PlayerDamageInvincibleTimer * 10.0f) % 2);
        if (flashTime > 0.5f) {
            playerColor = {1.0f, 0.5f, 0.5f, 0.7f}; // 紅色閃爍
        }
    }
    
    // 使用sprite_anim系統進行動畫
    if (g_PlayerIsMoving && g_PlayerWalkAnimPlayerId >= 0) {
        // 移動時使用動畫系統（暫時不使用顏色，因為SpriteAnim_Draw不支援）
        SpriteAnim_Draw(g_PlayerWalkAnimPlayerId, screen_x, screen_y, 45.0f, 66.0f, flipX);
    } else {
        // 靜止時使用第一幀
        Sprite_Draw(g_PlayerTexId, screen_x, screen_y,
            45.0f, 66.0f, 0, 0, 15, 22, flipX, playerColor);
    }

    // 瞄準指示器已移除
    
    // 血量顯示（在左上角）
    if (g_PlayerHealthTexId >= 0) {
        const float healthIconSize = 32.0f * 1.5f; // 每個血量圖示的大小，放大1.5倍
        const float healthSpacing = 5.0f * 1.5f;   // 血量圖示之間的間距，也放大1.5倍
        const float healthStartX = 20.0f;          // 從左邊開始，留20像素邊距
        const float healthStartY = 20.0f;          // 距離頂部20像素
        
        for (int i = 0; i < g_PlayerHP; i++) {
            float x = healthStartX + (i * (healthIconSize + healthSpacing));
            Sprite_Draw(g_PlayerHealthTexId, x, healthStartY, healthIconSize, healthIconSize);
        }
    }
    
#if defined(DEBUG) || defined(_DEBUG)
    Collision_DebugDraw(Player_GetCollision(), camera_offset);
#endif
}

bool Player_IsEnable()
{
    return g_PlayerEnable;
}

DirectX::XMFLOAT2 Player_GetPosition()
{
    return g_PlayerPosition;
}

Circle Player_GetCollision()
{
    // Player
    return { {g_PlayerPosition.x, g_PlayerPosition.y}, g_PlayerCollision.radius };
}

void Player_Destroy()
{
    g_PlayerEnable = false;
}

bool Player_IsDashing() { return g_PlayerDashing; }
bool Player_IsInvincible() { return g_PlayerInvincible || g_PlayerGodMode; }
bool Player_IsGuarding() { return g_PlayerGuarding; }
bool Player_IsFacingRight() { return g_PlayerFacingRight; }
bool Player_IsJustGuarding() {
    return g_PlayerJustGuardTimer > 0.0f;
}

// 血量系統相關函數實現
int Player_GetHP()
{
    return g_PlayerHP;
}

int Player_GetMaxHP()
{
    return g_PlayerMaxHP;
}

void Player_Damage(int damage)
{
    if (g_PlayerIsDead || g_PlayerInvincible || g_PlayerGodMode || g_PlayerDamageInvincibleTimer > 0.0f) return;
    
    g_PlayerHP -= damage;
    if (g_PlayerHP < 0) g_PlayerHP = 0;
    
    // 播放受傷音效
    if (g_PlayerHitSoundId >= 0) {
        PlayAudio(g_PlayerHitSoundId, false);
    }
    
    // 設置受傷後無敵時間
    g_PlayerDamageInvincibleTimer = PLAYER_DAMAGE_INVINCIBLE_TIME;
    
    if (g_PlayerHP <= 0) {
        g_PlayerIsDead = true;
        g_PlayerEnable = false;
    }
    
    // 調試信息
    char debugMsg[256];
    sprintf(debugMsg, "Player damaged! HP: %d/%d (Damage: %d)\n", g_PlayerHP, g_PlayerMaxHP, damage);
    OutputDebugStringA(debugMsg);
}

bool Player_IsDead()
{
    return g_PlayerIsDead;
}
