#define _CRT_SECURE_NO_WARNINGS
/*=======================================================================


      [boss.cpp]


                                                      Author : Marin
                                                      Date   : 2025/01/27
========================================================================*/
#include "boss.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "direct3d.h"
#include "texture.h"
#include "sprite.h"
#include "sprite_anim.h"
#include "collision.h"
#include "effect.h"
#include "polygon.h"
#include "player.h"
#include "boss_bullet.h"
#include "bullet.h"
#include "camera.h"
#include "map.h"
//#include "debug_text.h"
#include <stdio.h>
#include <windows.h>
#include <random>

struct Boss
{
    XMFLOAT2 position;
    XMFLOAT2 velocity;
    XMFLOAT2 targetPosition;
    float offsetY;
    double lifeTime;
    int hp;
    int maxHp;
    bool isEnable;
    bool isDamage;
    float damageTimer; // 受傷效果持續時間
    bool isFacingRight;
    
    // 狀態機
    BossState state;
    double stateTimer;
    double attackCooldown;
    
    // 攻擊相關
    BossAttackPattern currentAttack;
    int attackPhase;
    double attackTimer;
    double attackDelay;
    
    // 移動相關
    bool isJumping;
    float jumpVelocity;
    float gravity;
    
    // 動畫相關
    float animationTimer;
    int animationFrame;
    bool isAttacking;
    bool isMoving;  // 新增：移動狀態
    
    // 新增：攻擊2冷卻控制
    bool canUseAttack2;  // 是否可以使用攻擊2
    // 招式1接近用衝刺旗標
    bool isApproachingForAttack1;
    float approachTimer; // 廢用：保留以相容
    float approachRemainDist; // 剩餘接近距離上限（視窗寬 * 0.75）
    
    // 招式4盾牌格擋相關
    int blockedBulletCount; // 已格擋的子彈數量
    bool isBlocking; // 是否正在格擋
    
    // 初始等待狀態
    bool isWaitingForPlayerAction; // 是否正在等待玩家動作
    bool hasUsedInitialAttack1; // 是否已經使用過初始招式一
};

static Boss g_Boss[BOSS_MAX]{};
static int g_BossTexId = -1;
static int g_BossBulletTexId = -1;
static int g_WhiteTexId = -1;
static int g_DashTexId = -1; // Dash.png 8幀 54x32
static int g_DashAnimPatternId = -1;
static int g_DashAnimPlayerId = -1;
// g_ShieldPtnId 在 effect.cpp 中定義

// Boss動畫相關
static int g_BossWalkAnimId = -1;
static int g_BossWalkAnimPlayerId = -1;
static constexpr float BOSS_WIDTH = 60.0f;   // 與player相同的寬度
static constexpr float BOSS_HEIGHT = 100.0f;  // 與player相同的高度

// Boss參數 - 更積極的攻擊設定
static constexpr int BOSS_MAX_HP = 300;
static constexpr float BOSS_MOVE_SPEED = 450.0f; // 增加移動速度 (300 -> 450)
static constexpr float BOSS_JUMP_SPEED = -800.0f;
static constexpr float BOSS_GRAVITY = 2000.0f;
static constexpr float BOSS_ATTACK_RANGE = 500.0f; // 暫時增加攻擊範圍 (300 -> 500) 用於測試
static constexpr double BOSS_ATTACK_COOLDOWN = 1.0; // 暫時設定每次攻擊間隔 1 秒
static constexpr double BOSS_STATE_TRANSITION_TIME = 0.3; // 減少狀態轉換時間 (0.5 -> 0.3)

// 攻擊參數 - 更快的攻擊
static constexpr double ATTACK1_DURATION = 2.0; // 招式一總時長，包含接近與延遲
static constexpr double ATTACK2_DURATION = 6.0; // 支援攻擊2多階段流程（兩輪各1.5秒射擊）
static constexpr double ATTACK3_DURATION = 3.0; // 增加攻擊持續時間以容納完整的攻擊流程
static constexpr double ATTACK4_DURATION = 4.0; // 增加攻擊持續時間以容納格擋和反擊階段
static constexpr double ATTACK5_DURATION = 1.8; // 減少攻擊持續時間 (2.5 -> 1.8)
// 招式1：特效近似半徑（2.5x 尺寸）與接近衝刺參數
static constexpr float ATTACK1_RANGE_RADIUS = 125.0f;
static constexpr float BOSS_DASH_APPROACH_SPEED = 900.0f;
static constexpr float ATTACK1_APPROACH_TIME = 0.5f;
static constexpr float ATTACK1_SLASH_DELAY = 0.15f; // 接近結束到斬擊的延遲

void Boss_Initialize()
{
    for (Boss& b : g_Boss) {
        b.isEnable = false;
        b.hp = BOSS_MAX_HP;
        b.maxHp = BOSS_MAX_HP;
        b.state = BOSS_STATE_IDLE;
        b.stateTimer = 0.0;
        b.attackCooldown = 0.0;
        b.isFacingRight = true;
        b.isJumping = false;
        b.jumpVelocity = 0.0f;
        b.isDamage = false;
        b.damageTimer = 0.0f;
        b.gravity = BOSS_GRAVITY;
        b.animationTimer = 0.0f;
        b.isWaitingForPlayerAction = false;
        b.hasUsedInitialAttack1 = false;
        b.animationFrame = 0;
        b.isAttacking = false;
        b.canUseAttack2 = true;  // 初始化時可以使用攻擊2
    }

    g_BossTexId = Texture_Load(L"bunny.png");
    g_BossBulletTexId = Texture_Load(L"bullet.png");
    g_WhiteTexId = Texture_Load(L"white.png");
    // Dash 素材與動畫（8 幀，單排，54x32）
    static int sDashTex = -1; if (sDashTex < 0) sDashTex = Texture_Load(L"Dash.png"); g_DashTexId = sDashTex;
    if (g_DashTexId >= 0) {
        g_DashAnimPatternId = SpriteAnim_RegisterPattern(g_DashTexId, 8, 8, 0.06, {54, 32}, {0, 0}, true);
        g_DashAnimPlayerId = SpriteAnim_CreatePlayer(g_DashAnimPatternId);
    }
    
    // 初始化Boss行走動畫
    g_BossWalkAnimId = SpriteAnim_RegisterPattern(
        g_BossTexId,           // 紋理ID
        2,                     // 總幀數 - 使用2幀動畫
        2,                     // 水平幀數
        0.2,                   // 每幀持續時間（秒）
        {15, 25},             // 每幀大小 - 每幀15x25
        {0, 0},               // 起始位置
        true                  // 循環播放
    );
    
    // 創建動畫播放器
    g_BossWalkAnimPlayerId = SpriteAnim_CreatePlayer(g_BossWalkAnimId);
    
    // 調試信息
    char debugMsg[256];
    sprintf(debugMsg, "=== BOSS INITIALIZE ===\n");
    OutputDebugStringA(debugMsg);
    sprintf(debugMsg, "Boss Initialize - Texture ID: %d\n", g_BossTexId);
    OutputDebugStringA(debugMsg);
    sprintf(debugMsg, "Boss Initialize - Anim Pattern ID: %d, Anim Player ID: %d\n", g_BossWalkAnimId, g_BossWalkAnimPlayerId);
    OutputDebugStringA(debugMsg);
    sprintf(debugMsg, "=== BOSS INITIALIZE COMPLETE ===\n");
    OutputDebugStringA(debugMsg);
}

void Boss_Finalize()
{
    // 清理動畫資源
    if (g_BossWalkAnimPlayerId >= 0) {
        SpriteAnim_DestroyPlayer(g_BossWalkAnimPlayerId);
        g_BossWalkAnimPlayerId = -1;
    }
}

void Boss_Update(double elapsed_time)
{
    // 調試變數
    char debugMsg[256]; // debugMsg定義
    
    for (Boss& boss : g_Boss) {
        if (!boss.isEnable) continue;

        // 更新計時器
        boss.lifeTime += elapsed_time;
        boss.stateTimer += elapsed_time;
        boss.attackCooldown -= elapsed_time;
        boss.animationTimer += static_cast<float>(elapsed_time);

        // 更新動畫幀
        if (boss.animationTimer >= 0.15f) { // 稍微放慢動畫速度
            boss.animationFrame = (boss.animationFrame + 1) % 4; // 使用下面4個圖片作為動畫
            boss.animationTimer = 0.0f;
        }

        // 重力影響 - 在攻擊2的空中射擊階段暫時忽略重力
        if (boss.isJumping) {
            // 在攻擊2的空中射擊階段（Phase 2和4）暫時忽略重力，讓BOSS停留在空中
            if (boss.state == BOSS_STATE_ATTACK2 && 
                (boss.attackPhase == 2 || boss.attackPhase == 4)) {
                // 空中射擊階段：保持當前高度，不應用重力
                // 可以稍微調整Y位置以模擬輕微的浮動效果
                boss.position.y += sin(boss.stateTimer * 3.0) * 2.0f * static_cast<float>(elapsed_time);
            } else {
                // 正常重力影響
                boss.jumpVelocity += boss.gravity * static_cast<float>(elapsed_time);
                boss.position.y += boss.jumpVelocity * static_cast<float>(elapsed_time);
                
                // 調試信息 - 每60幀輸出一次重力狀態
                static int gravityDebugCounter = 0;
                gravityDebugCounter++;
                if (gravityDebugCounter % 60 == 0 && boss.state == BOSS_STATE_ATTACK3) {
                    char debugMsg[256];
                    sprintf(debugMsg, "BOSS Gravity Update - Position: (%.1f, %.1f), Velocity: %.2f, isJumping: %s\n", 
                           boss.position.x, boss.position.y, boss.jumpVelocity, boss.isJumping ? "Yes" : "No");
                    OutputDebugStringA(debugMsg);
                }
            }
        }
        
        // 地板判定 - 使用與Player相同的方式
        // Boss的position是中心位置，碰撞箱應該以position為中心（與Player相同）
        Box bossBox = { {boss.position.x, boss.position.y}, 22.5f, 37.5f }; // 碰撞箱中心在position，高度37.5（從中心向上和向下各18.75f）
        float floor_top_y;
        float wall_side_x;
        bool is_wall_left;
        
        if (Map_HitJudgementBoxVSMap(bossBox, &floor_top_y, &wall_side_x, &is_wall_left)) {
            // 地板碰撞
            if (floor_top_y != FLT_MAX) {
                boss.position.y = floor_top_y - 37.5f; // 調整position到正確的中心位置（與Player相同）
                boss.isJumping = false;
                boss.jumpVelocity = 0.0f;
                
                // 落地後重新啟用攻擊2
                if (!boss.canUseAttack2) {
                    boss.canUseAttack2 = true;
                    // 調試信息
                    sprintf(debugMsg, "BOSS 落地，重新啟用攻擊2\n");
                    OutputDebugStringA(debugMsg);
                }
            }
            
            // 牆壁碰撞
            if (is_wall_left || wall_side_x > 0.0f) {
                if (is_wall_left) {
                    boss.position.x = wall_side_x + 22.5f; // Boss寬度45的一半
                } else {
                    boss.position.x = wall_side_x - 22.5f;
                }
            }
        }

        // 獲取玩家位置
        XMFLOAT2 playerPos = Player_GetPosition();
        // float distanceToPlayer = sqrtf(
        //     (playerPos.x - boss.position.x) * (playerPos.x - boss.position.x) +
        //     (playerPos.y - boss.position.y) * (playerPos.y - boss.position.y)
        // );

        // 面向玩家
        boss.isFacingRight = (playerPos.x > boss.position.x);
        
        // 更新受傷計時器
        if (boss.isDamage) {
            boss.damageTimer += (float)elapsed_time;
            if (boss.damageTimer >= 0.3f) { // 受傷效果持續0.3秒
                boss.isDamage = false;
                boss.damageTimer = 0.0f;
            }
        }
        
        // 檢測移動狀態（用於動畫控制）
        // Boss只有在實際移動時才播放動畫，攻擊時不播放
        boss.isMoving = false; // 預設為不移動
        
        // 檢查是否正在水平移動
        if (boss.state != BOSS_STATE_IDLE && boss.state != BOSS_STATE_DEAD) {
            // 只有在攻擊2和其他需要移動的攻擊時才設為移動
            if (boss.state == BOSS_STATE_ATTACK2 || 
                (boss.state != BOSS_STATE_ATTACK1 && boss.state != BOSS_STATE_ATTACK4)) {
                boss.isMoving = true;
            }
        }
        
        // 基本移動邏輯：更積極地追趕玩家
        float distanceToPlayer = abs(playerPos.x - boss.position.x);
        
        // 在待機狀態下也積極追趕玩家
        if (boss.state == BOSS_STATE_IDLE && distanceToPlayer > 50.0f && !boss.isJumping) {
            float moveDirection = boss.isFacingRight ? 1.0f : -1.0f;
            boss.position.x += BOSS_MOVE_SPEED * 0.8f * moveDirection * static_cast<float>(elapsed_time);
            boss.isMoving = true; // 設置移動狀態以播放動畫
        }
        // 在攻擊時向玩家方向移動
        else if (boss.isMoving && !boss.isJumping) {
            // 根據攻擊類型決定移動方式
            if (boss.state == BOSS_STATE_ATTACK1 || boss.state == BOSS_STATE_ATTACK4) {
                // 攻擊1和4：原地攻擊，不移動
            } else if (boss.state == BOSS_STATE_ATTACK2) {
                // 攻擊2：跳躍時可以水平移動
                float moveDirection = boss.isFacingRight ? 1.0f : -1.0f;
                boss.position.x += BOSS_MOVE_SPEED * 0.5f * moveDirection * static_cast<float>(elapsed_time);
            } else if (boss.state != BOSS_STATE_ATTACK3) {
                // 其他攻擊（除了Attack3）：向玩家方向移動
                float moveDirection = boss.isFacingRight ? 1.0f : -1.0f;
                boss.position.x += BOSS_MOVE_SPEED * moveDirection * static_cast<float>(elapsed_time);
            }
            // Attack3：瞬移後保持靜止，直到攻擊完成
        }

        // 狀態機更新
        // 調試變數 - 移到switch外面避免case標籤略過錯誤
        static double idleDebugTimer = 0.0;
        
        switch (boss.state) {
        case BOSS_STATE_IDLE:
            // 待機狀態：更積極的攻擊邏輯
            
            // 檢查是否正在等待玩家動作
            if (boss.isWaitingForPlayerAction) {
                // 調試信息 - 每2秒顯示一次等待狀態
                static double waitDebugTimer = 0.0;
                waitDebugTimer += elapsed_time;
                if (waitDebugTimer >= 2.0) {
                    sprintf(debugMsg, "BOSS - 正在等待玩家動作... 玩家位置: (%.1f, %.1f)\n", playerPos.x, playerPos.y);
                    OutputDebugStringA(debugMsg);
                    waitDebugTimer = 0.0;
                }
                
                // 檢查玩家是否已經攻擊或移動
                bool playerHasActed = false;
                
                // 檢查玩家是否發射了子彈（攻擊）
                for (int i = 0; i < BULLET_MAX; i++) {
                    if (Bullet_IsEnable(i)) {
                        playerHasActed = true;
                        sprintf(debugMsg, "BOSS - 檢測到玩家攻擊! 子彈索引: %d\n", i);
                        OutputDebugStringA(debugMsg);
                        break;
                    }
                }
                
                // 檢查玩家是否移動了
                static XMFLOAT2 lastPlayerPos = {0.0f, 0.0f};
                static bool firstFrame = true;
                
                if (firstFrame) {
                    lastPlayerPos = playerPos;
                    firstFrame = false;
                } else {
                    if (abs(playerPos.x - lastPlayerPos.x) > 5.0f || abs(playerPos.y - lastPlayerPos.y) > 5.0f) {
                        playerHasActed = true;
                        sprintf(debugMsg, "BOSS - 檢測到玩家移動! 從 (%.1f, %.1f) 到 (%.1f, %.1f)\n", 
                               lastPlayerPos.x, lastPlayerPos.y, playerPos.x, playerPos.y);
                        OutputDebugStringA(debugMsg);
                    }
                    lastPlayerPos = playerPos;
                }
                
                if (playerHasActed && !boss.hasUsedInitialAttack1) {
                    // 玩家已經動作，強制使用招式一
                    boss.isWaitingForPlayerAction = false;
                    boss.hasUsedInitialAttack1 = true;
                    boss.state = BOSS_STATE_ATTACK1;
                    boss.stateTimer = 0.0;
                    boss.attackPhase = 0;
                    boss.isAttacking = true;
                    sprintf(debugMsg, "BOSS - 玩家已動作，開始初始招式一!\n");
                    OutputDebugStringA(debugMsg);
                    break; // 跳出switch，不執行後續邏輯
                }
                
                // 如果還在等待，不執行攻擊邏輯
                break;
            }
            
            // 調試信息 - 檢查攻擊條件（簡化版本）
            idleDebugTimer += elapsed_time;
            if (idleDebugTimer >= 1.0) { // 每1秒檢查一次，更頻繁地顯示
                sprintf(debugMsg, "BOSS IDLE - 距離: %.1f, 攻擊範圍: %.1f, 冷卻: %.2f, 玩家位置: (%.1f, %.1f), BOSS位置: (%.1f, %.1f)\n", 
                       distanceToPlayer, BOSS_ATTACK_RANGE, boss.attackCooldown, playerPos.x, playerPos.y, boss.position.x, boss.position.y);
                OutputDebugStringA(debugMsg);
                idleDebugTimer = 0.0;
            }
            
            // 冷卻結束才發動攻擊（隨機選擇招式1-4）
            if (boss.attackCooldown <= 0.0) {
                // 隨機選擇攻擊模式（1-4）
                static std::random_device rd;
                static std::mt19937 gen(rd());
                static std::uniform_int_distribution<> dis(1, 4);
                int attackChoice = dis(gen);
                
                switch (attackChoice) {
                case 1:
                    boss.currentAttack = BOSS_ATTACK_PATTERN_1;
                    boss.state = BOSS_STATE_ATTACK1;
                    break;
                case 2:
                    boss.currentAttack = BOSS_ATTACK_PATTERN_2;
                    boss.state = BOSS_STATE_ATTACK2;
                    break;
                case 3:
                    boss.currentAttack = BOSS_ATTACK_PATTERN_3;
                    boss.state = BOSS_STATE_ATTACK3;
                    break;
                case 4:
                    boss.currentAttack = BOSS_ATTACK_PATTERN_4;
                    boss.state = BOSS_STATE_ATTACK4;
                    break;
                default:
                    boss.currentAttack = BOSS_ATTACK_PATTERN_1;
                    boss.state = BOSS_STATE_ATTACK1;
                    break;
                }

                // 調試信息 - 顯示攻擊選擇
                sprintf(debugMsg, "BOSS 開始攻擊! 選擇攻擊: %d (隨機選擇招式1-4)\n", boss.currentAttack);
                OutputDebugStringA(debugMsg);

                boss.stateTimer = 0.0;
                boss.attackPhase = 0;
                boss.attackTimer = 0.0;
                boss.isAttacking = true;

                // 調試信息
                sprintf(debugMsg, "BOSS 進入狀態: %d\n", boss.state);
                OutputDebugStringA(debugMsg);
            }
            break;

        case BOSS_STATE_ATTACK1:
            // 招式一：若玩家不在範圍內，先水平衝刺接近，再施放特效
            if (boss.stateTimer < ATTACK1_DURATION) {
                if (boss.attackPhase == 0) {
                    float dx = playerPos.x - boss.position.x;
                    float dy = playerPos.y - boss.position.y;
                    float dist = sqrtf(dx * dx + dy * dy);
                    if (dist > ATTACK1_RANGE_RADIUS) {
                        boss.isApproachingForAttack1 = true;
                        boss.approachTimer = ATTACK1_APPROACH_TIME; // 不再主用
                        boss.approachRemainDist = (float)Direct3D_GetBackBufferWidth() * 0.75f;
                        boss.attackPhase = 100; // 接近階段
                    } else {
                        boss.attackPhase = 1;
                        Effect_CreateBossAttack1(boss.position);
                    }
                }

                if (boss.attackPhase == 100 && boss.isApproachingForAttack1) {
                    float dir = (playerPos.x > boss.position.x) ? 1.0f : -1.0f;
                    boss.position.x += dir * BOSS_DASH_APPROACH_SPEED * static_cast<float>(elapsed_time);
                    boss.isMoving = true;
                    // 減少剩餘距離上限
                    boss.approachRemainDist -= fabsf(dir * BOSS_DASH_APPROACH_SPEED * static_cast<float>(elapsed_time));
                    float dx2 = playerPos.x - boss.position.x;
                    float dy2 = playerPos.y - boss.position.y;
                    float dist2 = sqrtf(dx2 * dx2 + dy2 * dy2);
                    // 完全貼近條件：必須進入攻擊半徑內；同時設置距離上限，超過 3/4 寬就停止並直接施放
                    if (dist2 <= ATTACK1_RANGE_RADIUS || boss.approachRemainDist <= 0.0f) {
                        boss.isApproachingForAttack1 = false;
                        boss.attackPhase = 110; // 接近完成，等待斬擊
                        boss.attackTimer = 0.0;  // 重用計時器作為延遲
                    }
                }

                // 接近完成後等待固定延遲再施放斬擊
                if (boss.attackPhase == 110) {
                    boss.attackTimer += elapsed_time;
                    if (boss.attackTimer >= ATTACK1_SLASH_DELAY) {
                        boss.attackPhase = 1;
                        Effect_CreateBossAttack1(boss.position);
                    }
                }

                if (boss.hp <= boss.maxHp / 2 && boss.attackPhase == 1 && boss.stateTimer >= 0.4) {
                    boss.attackPhase = 2;
                    Effect_CreateBossAttack1_Tail(boss.position);
                }
            } else {
                boss.state = BOSS_STATE_IDLE;
                boss.attackCooldown = BOSS_ATTACK_COOLDOWN;
                boss.isAttacking = false;
                boss.isApproachingForAttack1 = false;
                // 招式一結束後，不再等待玩家動作，恢復正常邏輯
                boss.isWaitingForPlayerAction = false;
            }
            break;

        case BOSS_STATE_ATTACK2:
            // 招式二：衝鋒槍掃射 - 停留在空中2秒持續射擊
            // 調試信息 - 追蹤攻擊2的執行
            if (boss.attackPhase == 0) {
                sprintf(debugMsg, "BOSS Attack2 開始執行! Timer: %.2f, Phase: %d\n", boss.stateTimer, boss.attackPhase);
                OutputDebugStringA(debugMsg);
            }
            
            if (boss.stateTimer < ATTACK2_DURATION) {
                if (boss.attackPhase == 0 && boss.stateTimer >= 0.2) {
                    // 跳起 - BOSS身高的3倍
                    boss.isJumping = true;
                    boss.jumpVelocity = -1095.0f; // 跳躍高度 = BOSS_HEIGHT * 3 = 300像素
                    boss.attackPhase = 1;
                    sprintf(debugMsg, "BOSS Attack2 - Phase 1: 跳起! 跳躍速度: %.1f\n", boss.jumpVelocity);
                    OutputDebugStringA(debugMsg);
                }
                else if (boss.attackPhase == 1 && boss.stateTimer >= 0.5) {
                    // 開始空中掃射階段
                    boss.attackPhase = 2;
                    boss.attackTimer = 0.0; // 重置射擊計時器
                    sprintf(debugMsg, "BOSS Attack2 - Phase 2: 開始空中掃射階段!\n");
                    OutputDebugStringA(debugMsg);
                }
                else if (boss.attackPhase == 2) {
                    // 空中持續射擊階段 - 每0.1秒發射一顆子彈，持續1.5秒
                    boss.attackTimer += elapsed_time;
                    
                                         if (boss.attackTimer >= 0.1) { // 每0.1秒發射一顆（更頻繁的射擊）
                         // 產生掃射效果
                         Effect_CreateBossAttack2(boss.position, boss.isFacingRight);
                         
                         // 計算朝向玩家的方向
                         float dx = playerPos.x - boss.position.x;
                         float dy = playerPos.y - boss.position.y;
                         float distance = sqrtf(dx * dx + dy * dy);
                         
                         if (distance > 0.0f) {
                             // 標準化方向向量
                             float bulletDirX = dx / distance;
                             float bulletDirY = dy / distance;
                             
                             // 發射BOSS專用子彈
                             BossBullet_Create({ boss.position.x, boss.position.y }, bulletDirX, bulletDirY);
                             
                             // 調試信息
                             sprintf(debugMsg, "BOSS Attack2 - 空中射擊! 位置: (%.1f, %.1f), 方向: (%.2f, %.2f), 射擊計時器: %.2f\n", 
                                    boss.position.x, boss.position.y, bulletDirX, bulletDirY, boss.attackTimer);
                             OutputDebugStringA(debugMsg);
                         }
                         
                         boss.attackTimer = 0.0; // 重置射擊計時器
                    }
                    
                    // 檢查是否結束空中射擊階段（1.5秒後）
                    if (boss.stateTimer >= 2.0) { // 0.2(跳起) + 0.3(準備) + 1.5(射擊) = 2.0秒
                        boss.attackPhase = 3;
                        sprintf(debugMsg, "BOSS Attack2 - Phase 3: 空中射擊階段結束!\n");
                        OutputDebugStringA(debugMsg);
                    }
                }
                else if (boss.hp <= boss.maxHp / 2 && boss.attackPhase == 3 && boss.stateTimer >= 3.0) {
                    // 半血以下：瞬移到另一邊再進行第二輪空中射擊
                    boss.position.x = playerPos.x + (boss.isFacingRight ? -200.0f : 200.0f);
                    boss.attackPhase = 4;
                    boss.attackTimer = 0.0; // 重置射擊計時器
                    sprintf(debugMsg, "BOSS Attack2 - Phase 4: 半血以下，瞬移到另一邊開始第二輪射擊!\n");
                    OutputDebugStringA(debugMsg);
                }
                else if (boss.attackPhase == 4) {
                    // 第二輪空中持續射擊階段（1.5秒）
                    boss.attackTimer += elapsed_time;
                    
                                         if (boss.attackTimer >= 0.1) { // 每0.1秒發射一顆（更頻繁的射擊）
                         // 產生第二次掃射效果
                         Effect_CreateBossAttack2(boss.position, boss.isFacingRight);
                         
                         // 計算朝向玩家的方向
                         float dx = playerPos.x - boss.position.x;
                         float dy = playerPos.y - boss.position.y;
                         float distance = sqrtf(dx * dx + dy * dy);
                         
                         if (distance > 0.0f) {
                             // 標準化方向向量
                             float bulletDirX = dx / distance;
                             float bulletDirY = dy / distance;
                             
                             // 發射第二輪BOSS專用子彈
                             BossBullet_Create({ boss.position.x, boss.position.y }, bulletDirX, bulletDirY);
                             
                             // 調試信息
                             sprintf(debugMsg, "BOSS Attack2 - 第二輪空中射擊! 位置: (%.1f, %.1f), 方向: (%.2f, %.2f), 射擊計時器: %.2f\n", 
                                    boss.position.x, boss.position.y, bulletDirX, bulletDirY, boss.attackTimer);
                             OutputDebugStringA(debugMsg);
                         }
                         
                         boss.attackTimer = 0.0; // 重置射擊計時器
                    }
                    
                    // 檢查是否結束第二輪空中射擊階段（1.5秒後）
                    if (boss.stateTimer >= 4.5) { // 3.0(第二輪開始) + 1.5(射擊) = 4.5秒
                        boss.attackPhase = 5;
                        sprintf(debugMsg, "BOSS Attack2 - Phase 5: 第二輪空中射擊階段結束!\n");
                        OutputDebugStringA(debugMsg);
                    }
                }
            } else {
                // 攻擊2結束，恢復重力影響讓BOSS落地
                if (boss.isJumping) {
                    // 恢復正常的跳躍速度，讓BOSS自然落地
                    boss.jumpVelocity = 0.0f; // 重置跳躍速度，讓重力自然作用
                }
                
                boss.state = BOSS_STATE_IDLE;
                boss.attackCooldown = BOSS_ATTACK_COOLDOWN;
                boss.isAttacking = false;
                sprintf(debugMsg, "BOSS Attack2 - 攻擊結束，恢復重力影響，返回待機狀態\n");
                OutputDebugStringA(debugMsg);
            }
            break;

        case BOSS_STATE_ATTACK3:
            // 招式三：背後刺擊 - 改良版本
            if (boss.stateTimer < ATTACK3_DURATION) {
                if (boss.attackPhase == 0 && boss.stateTimer >= 0.1) {
                    // 第一階段：瞬移到玩家身後
                    // 身後的定義為玩家與boss相對位置的後方
                    float teleportDistance = 150.0f; // 瞬移距離
                    
                    // 判斷boss在玩家的哪一側，然後順移到另一側
                    bool bossIsOnLeft = (boss.position.x < playerPos.x);
                    float teleportX;
                    if (bossIsOnLeft) {
                        // boss在玩家左邊，順移到玩家右邊
                        teleportX = playerPos.x + teleportDistance;
                    } else {
                        // boss在玩家右邊，順移到玩家左邊
                        teleportX = playerPos.x - teleportDistance;
                    }
                    
                    // 確保瞬移位置不會超出地圖邊界
                    if (teleportX < 50.0f) teleportX = 50.0f;
                    if (teleportX > 1550.0f) teleportX = 1550.0f;
                    
                    boss.position.x = teleportX;
                    
                    // 提高至1個玩家高度的空中（假設玩家高度為100像素）
                    float playerHeight = 100.0f;
                    boss.position.y = playerPos.y - playerHeight * 1.0f;
                    
                    // 暫時不設置跳躍狀態，等攻擊完成後再開始下墜
                    boss.isJumping = false;
                    boss.jumpVelocity = 0.0f;
                    
                    boss.attackPhase = 1;
                    boss.attackTimer = 0.0; // 重置延遲計時器
                    
                    // 調試信息
                    sprintf(debugMsg, "BOSS Attack3 - Phase 1: Teleported to player's side! Position: (%.1f, %.1f), Height: %.1f\n", 
                           boss.position.x, boss.position.y, playerHeight * 1.0f);
                    OutputDebugStringA(debugMsg);
                }
                else if (boss.attackPhase == 1) {
                    // 第二階段：延遲0.3秒後使出斬擊
                    boss.attackTimer += elapsed_time;
                    
                    // 調試信息 - 檢查延遲計時器（更頻繁的輸出）
                    static int delayDebugCounter = 0;
                    delayDebugCounter++;
                    if (delayDebugCounter % 30 == 0) { // 每30幀輸出一次（更頻繁）
                        sprintf(debugMsg, "BOSS Attack3 - Phase 1: Delay Timer: %.3f/0.3f, elapsed_time: %.3f\n", 
                               boss.attackTimer, elapsed_time);
                        OutputDebugStringA(debugMsg);
                    }
                    
                    if (boss.attackTimer >= 0.3f) {
                        // 強制調試信息 - 確保我們看到Phase轉換
                        sprintf(debugMsg, "BOSS Attack3 - Entering Phase 2! attackTimer: %.3f\n", boss.attackTimer);
                        OutputDebugStringA(debugMsg);
                        
                        boss.attackPhase = 2;
                        
                        // 產生斬擊效果（使用motion3.png）
                        Effect_CreateBossAttack3(boss.position, boss.isFacingRight);
                        
                        // 設置特效開始播放的標記，但不立即開始下墜
                        boss.attackTimer = 0.0f; // 重置計時器用於追蹤特效播放時間
                        
                        // 調試信息
                        sprintf(debugMsg, "BOSS Attack3 - Phase 2: Delay finished, performing slash! Position: (%.1f, %.1f), Phase: %d\n", 
                               boss.position.x, boss.position.y, boss.attackPhase);
                        OutputDebugStringA(debugMsg);
                    }
                }
                else if (boss.attackPhase == 2) {
                    // 第三階段：等待特效播放完畢（1.0秒）
                    boss.attackTimer += elapsed_time;
                    
                    // 調試信息 - 追蹤Phase 2的進度
                    static int phase2DebugCounter = 0;
                    phase2DebugCounter++;
                    if (phase2DebugCounter % 60 == 0) { // 每60幀輸出一次
                        sprintf(debugMsg, "BOSS Attack3 - Phase 2: Effect playing... Timer: %.3f/0.4f\n", boss.attackTimer);
                        OutputDebugStringA(debugMsg);
                    }
                    
                    if (boss.attackTimer >= 0.4f) { // 改為0.4秒，與特效實際播放時間匹配
                        // 強制調試信息 - 確保我們看到Phase 3轉換
                        sprintf(debugMsg, "BOSS Attack3 - Entering Phase 3! attackTimer: %.3f\n", boss.attackTimer);
                        OutputDebugStringA(debugMsg);
                        
                        // 特效播放完畢，開始下墜
                        boss.isJumping = true;
                        boss.jumpVelocity = 0.0f; // 初始速度為0，讓重力自然作用
                        boss.attackPhase = 3;
                        
                        // 調試信息
                        sprintf(debugMsg, "BOSS Attack3 - Phase 3: Effect finished, starting to fall! Position: (%.1f, %.1f), isJumping: %s\n", 
                               boss.position.x, boss.position.y, boss.isJumping ? "Yes" : "No");
                        OutputDebugStringA(debugMsg);
                    }
                }
                else if (boss.attackPhase == 3) {
                    // 第四階段：下墜階段，等待落地或超時
                    // 檢查是否已經落地（通過重力系統自動處理）
                    // 或者等待一段時間後強制結束攻擊
                    if (boss.stateTimer >= ATTACK3_DURATION) {
                        // 攻擊時間結束，回到待機狀態
                        boss.state = BOSS_STATE_IDLE;
                        boss.attackCooldown = BOSS_ATTACK_COOLDOWN;
                        boss.isAttacking = false;
                        
                        // 調試信息
                        sprintf(debugMsg, "BOSS Attack3 - 攻擊結束，回到待機狀態\n");
                        OutputDebugStringA(debugMsg);
                    }
                }
                else if (boss.hp <= boss.maxHp / 2 && boss.attackPhase == 4 && boss.stateTimer >= 1.0) {
                    // 半血以下：踢擊（暫時不改動）
                    boss.attackPhase = 5;
                    // 產生踢擊效果
                    Effect_CreateBossAttack3(boss.position, boss.isFacingRight);
                }
            } else {
                boss.state = BOSS_STATE_IDLE;
                boss.attackCooldown = BOSS_ATTACK_COOLDOWN;
                boss.isAttacking = false;
            }
            break;

        case BOSS_STATE_ATTACK4:
            // 招式四：盾牌格擋反擊
            {
                // 調試信息 - 追蹤Attack4進度
                static int attack4DebugCounter = 0;
                attack4DebugCounter++;
                if (attack4DebugCounter % 60 == 0) { // 每60幀輸出一次
                    sprintf(debugMsg, "BOSS Attack4 - Timer: %.2f/%.1f, Phase: %d, Blocked: %d\n", 
                           boss.stateTimer, ATTACK4_DURATION, boss.attackPhase, boss.blockedBulletCount);
                    OutputDebugStringA(debugMsg);
                }
                
                if (boss.stateTimer < ATTACK4_DURATION) {
                if (boss.attackPhase == 0) {
                    // 第一階段：舉起盾牌開始格擋
                    boss.isBlocking = true;
                    boss.blockedBulletCount = 0;
                    boss.attackPhase = 1;
                    
                    // 調試信息
                    sprintf(debugMsg, "BOSS Attack4 - Phase 1: Started blocking with shield!\n");
                    OutputDebugStringA(debugMsg);
                }
                else if (boss.attackPhase == 1 && boss.stateTimer >= 2.0) {
                    // 第二階段：2秒後發射光波反擊
                    boss.isBlocking = false;
                    boss.attackPhase = 2;
                    
                    // 根據格擋的子彈數量決定光波傷害
                    int damageBonus = (boss.blockedBulletCount >= 7) ? 1 : 0;
                    
                    // 產生光波反擊效果
                    Effect_CreateBossAttack4(boss.position, boss.isFacingRight);
                    
                    // 調試信息
                    sprintf(debugMsg, "BOSS Attack4 - Phase 2: Counter attack! Blocked bullets: %d, Damage bonus: %d\n", 
                           boss.blockedBulletCount, damageBonus);
                    OutputDebugStringA(debugMsg);
                }
            } else {
                // 攻擊結束
                boss.isBlocking = false;
                boss.state = BOSS_STATE_IDLE;
                boss.attackCooldown = BOSS_ATTACK_COOLDOWN;
                boss.isAttacking = false;
                
                // 調試信息
                sprintf(debugMsg, "BOSS Attack4 - Attack finished, returning to idle\n");
                OutputDebugStringA(debugMsg);
            }
            }
            break;



        // BOSS_STATE_DAMAGED 已移除，boss不再產生硬直

        case BOSS_STATE_DEAD:
            // 死亡狀態
            break;
        }

        // 檢查子彈格擋（在Attack4的格擋階段）
        if (boss.isBlocking && boss.state == BOSS_STATE_ATTACK4) {
            for (int i = 0; i < BULLET_MAX; i++) {
                if (!Bullet_IsEnable(i)) continue;
                
                Circle bulletCollision = Bullet_GetCollision(i);
                Circle bossCollision = Boss_GetCollision(0); // 假設boss索引為0
                
                if (Collision_IsOverlapCircle(bulletCollision, bossCollision)) {
                    // 格擋成功，銷毀子彈並增加計數
                    Bullet_Destroy(i);
                    boss.blockedBulletCount++;
                    
                    // 調試信息
                    sprintf(debugMsg, "BOSS Attack4 - Blocked bullet! Count: %d\n", boss.blockedBulletCount);
                    OutputDebugStringA(debugMsg);
                }
            }
        }
        
        // 檢查死亡
        if (boss.hp <= 0 && boss.state != BOSS_STATE_DEAD) {
            boss.state = BOSS_STATE_DEAD;
            boss.stateTimer = 0.0;
        }

        // 調試信息 - 每5秒顯示一次boss狀態
        static double debugTimer = 0.0;
        debugTimer += elapsed_time;
        if (debugTimer >= 5.0) {
            sprintf(debugMsg, "Boss Status - HP: %d/%d, State: %d, Position: (%.1f, %.1f), Animation Frame: %d\n", 
                   boss.hp, boss.maxHp, boss.state, boss.position.x, boss.position.y, boss.animationFrame);
            OutputDebugStringA(debugMsg);
            
            debugTimer = 0.0;
        }
    }
}



void Boss_Draw()
{
    for (const Boss& boss : g_Boss) {
        if (!boss.isEnable) continue;

        // 獲取攝影機偏移（在循環開始時獲取一次）
        XMFLOAT2 camera_offset = Camera_GetWorldOffset();

        // 繪製boss精靈
        if (g_BossTexId >= 0) {
            // 根據實際圖片大小修正繪製方式
            // Boss: 每幀15x25，3倍放大後為45x75
            float screen_x = boss.position.x - camera_offset.x - 22.5f; // 45/2 = 22.5
            float screen_y = boss.position.y - camera_offset.y - 37.5f; // 75/2 = 37.5
            
            // 根據移動狀態選擇繪製方式
            bool flipX = !boss.isFacingRight;
            
            // 受傷時的顏色效果
            XMFLOAT4 bossColor = {1.0f, 1.0f, 1.0f, 1.0f};
            if (boss.isDamage) {
                // 受傷時閃爍紅色
                bossColor = {1.0f, 0.5f, 0.5f, 0.8f};
            }
            
            // 使用sprite_anim系統進行動畫
            if (boss.isMoving && g_BossWalkAnimPlayerId >= 0) {
                // 移動時使用動畫系統（暫時不使用顏色，因為SpriteAnim_Draw不支援）
                SpriteAnim_Draw(g_BossWalkAnimPlayerId, screen_x, screen_y, 45.0f, 75.0f, flipX);
            } else {
                // 靜止時使用第一幀
                Sprite_Draw(g_BossTexId, screen_x, screen_y,
                    45.0f, 75.0f, 0, 0, 15, 25, flipX, bossColor);
            }
        }

        // 繪製盾牌（在Attack4格擋階段）
        if (boss.isBlocking && boss.state == BOSS_STATE_ATTACK4) {
            // 盾牌位置：在boss前方
            float shieldOffsetX = boss.isFacingRight ? 30.0f : -30.0f;
            float shieldX = boss.position.x + shieldOffsetX - camera_offset.x - 64.0f; // 128/2 = 64
            float shieldY = boss.position.y - camera_offset.y - 64.0f; // 提高盾牌位置
            
                            // 使用shield.png動畫
                static int shieldAnimPlayerId = -1;
                if (shieldAnimPlayerId == -1 && g_ShieldPtnId >= 0) {
                    shieldAnimPlayerId = SpriteAnim_CreatePlayer(g_ShieldPtnId);
                    // 調試信息
                    char debugMsg[256];
                    sprintf(debugMsg, "BOSS Draw - Created shield anim player: %d\n", shieldAnimPlayerId);
                    OutputDebugStringA(debugMsg);
                }
            
            if (shieldAnimPlayerId >= 0) {
                SpriteAnim_Draw(shieldAnimPlayerId, shieldX, shieldY, 128.0f, 128.0f, !boss.isFacingRight);
            } else {
                // 如果動畫失敗，繪製一個簡單的藍色矩形作為盾牌
                DirectX::XMFLOAT4 shieldColor = { 0.0f, 0.0f, 1.0f, 0.8f }; // 藍色
                Sprite_Draw(g_WhiteTexId, shieldX, shieldY, 128.0f, 128.0f, shieldColor);
            }
        }

        // 繪製接近衝刺的足跡（Dash.png）
        if (g_DashAnimPlayerId >= 0 && boss.isApproachingForAttack1) {
            // 放大為 2 倍（108x64），並確保底邊不低於地面（Boss 腳部）
            const float dashW = 54.0f * 2.0f;
            const float dashH = 32.0f * 2.0f;
            const float halfDashW = dashW * 0.5f; // 54
            const float halfDashH = dashH * 0.5f; // 32
            const float halfBossW = 22.5f;        // Boss 繪製半寬 45/2
            const float footBottomY = boss.position.y - camera_offset.y + 37.5f; // Boss 腳部螢幕座標

            // 中心 X：向右時在左側，向左時在右側
            const float centerX = boss.position.x - camera_offset.x + (boss.isFacingRight ? -(halfBossW + halfDashW) : +(halfBossW + halfDashW));
            // 使底邊貼齊地面：top-left Y = 腳底 - dashH
            const float topLeftY = footBottomY - dashH;

            // 轉為左上角座標
            const float topLeftX = centerX - halfDashW;
            const bool flipX = !boss.isFacingRight;
            SpriteAnim_Draw(g_DashAnimPlayerId, topLeftX, topLeftY, dashW, dashH, flipX);
        }

        // 繪製血條
        if (boss.state != BOSS_STATE_DEAD) {
            // 實際畫面尺寸：1600x900
            float screenWidth = 1600.0f;
            float screenHeight = 900.0f;
            float barWidth = screenWidth * 0.75f; // 畫面的3/4
            float barHeight = 25.0f; // 血條高度
            float barX = screenWidth / 2.0f - barWidth / 2.0f; // 水平置中
            float barY = screenHeight - 30.0f; // 距離底部50像素，下移64像素，再往上30像素
            
            // 血條背景 - 深灰色
            Sprite_Draw(g_WhiteTexId, barX, barY, barWidth, barHeight, {0.2f, 0.2f, 0.2f, 1.0f});
            
            // 血條 - 紅色（確保血量大於0時才繪製）
            if (boss.hp > 0) {
                float healthRatio = static_cast<float>(boss.hp) / static_cast<float>(boss.maxHp);
                float healthBarWidth = barWidth * healthRatio;
                
                // 使用更鮮豔的紅色
                DirectX::XMFLOAT4 redColor = { 1.0f, 0.0f, 0.0f, 1.0f };
                Sprite_Draw(g_WhiteTexId, barX, barY, healthBarWidth, barHeight, redColor);
                
                // 調試信息 - 每5秒顯示一次血條狀態
                static double debugTimer2 = 0.0;
                debugTimer2 += 0.016; // 假設60FPS
                if (debugTimer2 >= 5.0) {
                    char debugMsg2[256];
                    sprintf(debugMsg2, "Boss HP: %d/%d, Ratio: %.2f, BarWidth: %.1f/%.1f\n", 
                           boss.hp, boss.maxHp, healthRatio, healthBarWidth, barWidth);
                    OutputDebugStringA(debugMsg2);
                    debugTimer2 = 0.0;
                }
            }
            
            // 血條邊框 - 白色（只在血條上方繪製，避免覆蓋紅色血條）
            // 繪製上邊框
            Sprite_Draw(g_WhiteTexId, barX, barY, barWidth, 2.0f, {1.0f, 1.0f, 1.0f, 1.0f});
            // 繪製下邊框
            Sprite_Draw(g_WhiteTexId, barX, barY + barHeight - 2.0f, barWidth, 2.0f, {1.0f, 1.0f, 1.0f, 1.0f});
            // 繪製左邊框
            Sprite_Draw(g_WhiteTexId, barX, barY, 2.0f, barHeight, {1.0f, 1.0f, 1.0f, 1.0f});
            // 繪製右邊框
            Sprite_Draw(g_WhiteTexId, barX + barWidth - 2.0f, barY, 2.0f, barHeight, {1.0f, 1.0f, 1.0f, 1.0f});
        }
    }
}

void Boss_Create(const DirectX::XMFLOAT2& position)
{
    for (Boss& boss : g_Boss) {
        if (!boss.isEnable) {
            boss.position = position;
            boss.velocity = { 0.0f, 0.0f };
            boss.targetPosition = position;
            boss.offsetY = position.y;
            boss.lifeTime = 0.0;
            boss.hp = BOSS_MAX_HP;
            boss.maxHp = BOSS_MAX_HP;
            boss.isEnable = true;
            boss.isDamage = false;
            boss.damageTimer = 0.0f;
            boss.isFacingRight = true;
            boss.isJumping = false;
            boss.jumpVelocity = 0.0f;
            boss.gravity = BOSS_GRAVITY;
            boss.state = BOSS_STATE_IDLE;
            boss.stateTimer = 0.0;
            boss.attackCooldown = 0.0;
            boss.animationTimer = 0.0f;
            boss.isWaitingForPlayerAction = true; // 設置為等待玩家動作狀態
            boss.hasUsedInitialAttack1 = false; // 重置初始招式一標記
            boss.animationFrame = 0;
                    boss.isAttacking = false;
        boss.isMoving = false;
        boss.canUseAttack2 = true;  // 創建時可以使用攻擊2
        boss.blockedBulletCount = 0; // 初始化格擋子彈計數
        boss.isBlocking = false; // 初始化格擋狀態
            
            // 調試信息
            char debugMsg[256];
            sprintf(debugMsg, "Boss created at position: (%.1f, %.1f)\n", position.x, position.y);
            OutputDebugStringA(debugMsg);
            
            // 移除測試特效，因為繪製系統已經確認正常
            // 現在專注於調試招式三的特效
            
            break;
        }
    }
}

bool Boss_IsEnable(int index)
{
    if (index < 0 || index >= BOSS_MAX) return false;
    return g_Boss[index].isEnable;
}

Circle Boss_GetCollision(int index)
{
    if (index < 0 || index >= BOSS_MAX) return { {0.0f, 0.0f}, 0.0f };
    const Boss& boss = g_Boss[index];
    return { {boss.position.x, boss.position.y}, 22.5f }; // 調整碰撞半徑為22.5，與3倍放大後的圖片寬度一致
}

void Boss_Destroy(int index)
{
    if (index < 0 || index >= BOSS_MAX) return;
    g_Boss[index].isEnable = false;
}

void Boss_Damage(int index, int damage)
{
    if (index < 0 || index >= BOSS_MAX) return;
    Boss& boss = g_Boss[index];
    
    if (boss.state != BOSS_STATE_DEAD) {
        int oldHp = boss.hp;
        boss.hp -= damage;
        
        // 只設置受傷視覺效果，不產生任何硬直
        boss.isDamage = true;
        boss.damageTimer = 0.0f;
        
        // 調試信息 - 顯示血量變化
        char debugMsg[256];
        sprintf(debugMsg, "Boss damaged! HP: %d -> %d (Damage: %d), State: %d (No Stun)\n", oldHp, boss.hp, damage, boss.state);
        OutputDebugStringA(debugMsg);
    }
}

bool Boss_IsDead(int index)
{
    if (index < 0 || index >= BOSS_MAX) return false;
    return g_Boss[index].state == BOSS_STATE_DEAD;
}

XMFLOAT2 Boss_GetPosition(int index)
{
    if (index < 0 || index >= BOSS_MAX || !g_Boss[index].isEnable) {
        return { 0.0f, 0.0f };
    }
    return g_Boss[index].position;
}
