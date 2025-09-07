#define _CRT_SECURE_NO_WARNINGS
/*=======================================================================


     Q[{[game.cpp]


                                                      Author : Marin
                                                      Date   : 2025/06/27
========================================================================*/
#include "game.h"
#include "player.h"
#include "runner.h"
#include "bg.h"
#include "bullet.h"
#include "boss_bullet.h"
#include "enemy.h"
#include "enemy_spawner.h"
#include "boss.h"
#include "texture.h"
#include "effect.h"
#include "key_logger.h"
#include "Audio.h"
#include "score.h"
#include "fade.h"
#include "map.h"
#include "camera.h"
#include "collision.h"
#include "scene.h"
#include "sprite.h"
#include "direct3d.h"
#include "mouse.h"
#include <stdio.h>

void hitJudgementBulletVSEnemy();
void hitJudgementPlayerVSEnemy();
void hitJudgementBulletVSBoss();
void hitJudgementPlayerVSBoss();
void hitJudgementBossBulletVSPlayer();

static int g_BgmId = -1;
static bool g_GameStart = false;
static bool g_IsVictory = false;
static bool g_IsDeath = false;

void Game_Initialize()
{
    // 發送到Visual Studio輸出視窗
    char debugMsg[256];
    sprintf(debugMsg, "Game_Initialize: Starting...\n");
    OutputDebugStringA(debugMsg);
    
    Bg_Initialize();
    Map_Initialize();
    sprintf(debugMsg, "Game_Initialize: Map initialized\n");
    OutputDebugStringA(debugMsg);
    
    Player_Initialize({ 800.0f, 927.0f }); // Y=960Player66Y=960-66=894
    sprintf(debugMsg, "Game_Initialize: Player initialized\n");
    OutputDebugStringA(debugMsg);
    
    // 
    Camera_Initialize();
    Camera_SetTarget(Player_GetPosition());
    sprintf(debugMsg, "Game_Initialize: Camera initialized\n");
    OutputDebugStringA(debugMsg);
    
    //Runner_Initialize({ 64.0f,-100.0f });
    Bullet_Initialize();
    BossBullet_Initialize();
    //Enemy_Initialize();
    //EnemySpawner_Initialize();
    Boss_Initialize();
    Effect_Initialize();
    sprintf(debugMsg, "Game_Initialize: All systems initialized\n");
    OutputDebugStringA(debugMsg);
    //Score_Initialize(1000.0f, 0.0f, 6);

    //EnemySpawner_Create({ 1600, 450 - 64 }, ENEMY_TYPE_CHEST01, 1.0f, 0.5, 5);
    //EnemySpawner_Create({ 1600, 450 - 64 }, ENEMY_TYPE_CHEST02, 1.0f, 0.5, 5);

    // 創建boss
    Boss_Create({ 1200.0f, 927.0f }); // 使用與玩家相同的Y座標
    sprintf(debugMsg, "Game_Initialize: Boss created\n");
    OutputDebugStringA(debugMsg);

    g_BgmId = LoadAudio("bgm.wav");
    //PlayAudio(g_BgmId, true);
    Fade_Start(1.0, false);
    g_GameStart = false;
    
    sprintf(debugMsg, "Game_Initialize: Complete\n");
    OutputDebugStringA(debugMsg);
}

void Game_Finalize()
{
    UnloadAudio(g_BgmId);

    Score_Finalize();
    Effect_Finalize();
    EnemySpawner_Finalize();
    Enemy_Finalize();
    Boss_Finalize();
    Bullet_Finalize();
    //Runner_Finalize();
    Player_Finalize();
    Map_Finalize();
    Camera_Finalize();
    Bg_Finalize();
    //Texture_AllRelease();
    
}

void Game_Update(double elapsed_time)
{
    // 如果處於勝利狀態，只處理勝利選單輸入，不處理其他遊戲邏輯
    if (g_IsVictory) {
        Game_HandleVictoryInput();
        return;
    }
    
    // 如果處於死亡狀態，只處理死亡選單輸入，不處理其他遊戲邏輯
    if (g_IsDeath) {
        Game_HandleDeathInput();
        return;
    }
    
    // ESC - 只有在非勝利和死亡狀態下才能進入暫停選單
    if (KeyLogger_IsTrigger(KK_ESCAPE)) {
        Scene_Change(SCENE_PAUSE);
        return; // 
    }
    
    if (!g_GameStart && Fade_GetState() == FADE_STATE_FINISHED_IN) {
        PlayAudio(g_BgmId, true);
        SetAudioVolume(g_BgmId, 0.5f); // 設置BGM音量為50%
        g_GameStart = true;
    }
    if (KeyLogger_IsTrigger(KK_F)) {
        Fade_Start(1.0, true, { 1.0f, 1.0f, 1.0f
            });
    }
    if (g_GameStart && Fade_GetState() == FADE_STATE_FINISHED_OUT) {
        UnloadAudio(g_BgmId);
        g_GameStart = false;
    }

    EnemySpawner_Update(elapsed_time);
    //Bg_Update(elapsed_time);
    Player_Update(elapsed_time);
    //Runner_Update(elapsed_time);
    Bullet_Update(elapsed_time);
    BossBullet_Update(elapsed_time);
    Enemy_Update(elapsed_time);
    Boss_Update(elapsed_time);
    Effect_Update();
    Camera_Update(elapsed_time);
    Camera_SetTarget(Player_GetPosition());

    //hitJudgementBulletVSEnemy();
    // hitJudgementPlayerVSEnemy(); // 暫時禁用玩家與敵人碰撞
    hitJudgementBulletVSBoss();
    // hitJudgementPlayerVSBoss(); // 暫時禁用玩家與BOSS碰撞
    hitJudgementBossBulletVSPlayer(); // 啟用玩家與BOSS子彈碰撞
    
    // Boss招式傷害檢測
    {
        Circle pc = Player_GetCollision();
        if (Effect_IsPlayerHitByBossAttack1(pc)) {
            Player_Damage(1); // 招式1造成1點傷害
        }
        // 移除招式2的固定矩形傷害判定，改為使用boss子彈碰撞檢測
        if (Effect_IsPlayerHitByBossAttack3(pc)) {
            Player_Damage(1); // 招式3造成1點傷害
        }
        if (Effect_IsPlayerHitByBossAttack4(pc)) {
            Player_Damage(1); // 招式4造成1點傷害
        }
    }

    Score_Update();
    
    // 檢查玩家是否死亡
    if (Player_IsDead()) {
        Game_SetDeath(true);
        return;
    }
    
    // 檢查BOSS是否死亡（勝利條件）
    for (int bossi = 0; bossi < BOSS_MAX; bossi++) {
        if (Boss_IsEnable(bossi) && Boss_IsDead(bossi)) {
            Game_SetVictory(true);
            // 調試信息
            OutputDebugStringA("Victory condition triggered! Boss is dead.\n");
            return;
        }
    }
}

void Game_Draw()
{
    // 繪製多層背景（從最遠景到最近景）
    Bg_Draw();
    
    // 繪製地圖
    Map_Draw();
    
    // 繪製遊戲物件
    Player_Draw();
    //Runner_Draw();  // Runner_Update
    Bullet_Draw();
    BossBullet_Draw();
    //Enemy_Draw();
    Boss_Draw();
    Effect_Draw();
    //Score_Draw();
    
    // 如果處於勝利狀態，繪製勝利選單
    if (g_IsVictory) {
        Game_DrawVictoryMenu();
    }
    
    // 如果處於死亡狀態，繪製死亡選單
    if (g_IsDeath) {
        Game_DrawDeathMenu();
    }
}

void hitJudgementBulletVSEnemy()
{
    for (int bi = 0;bi < BULLET_MAX;bi++) {
        if (!Bullet_IsEnable(bi)) continue;

        for (int ei = 0;ei < ENEMY_MAX;ei++) {

            if (!Enemy_IsEnable(ei)) continue;

            if (Collision_IsOverlapCircle(Bullet_GetCollision(bi), Enemy_GetCollision(ei))) {
                
                //HIT
                Bullet_Destroy(bi);
                Enemy_Damege(ei);
            }
        }
    }
}

void hitJudgementPlayerVSEnemy()
{
    if (!Player_IsEnable()) return;
    
    // 衝刺時跳過與敵人的碰撞檢測
    if (Player_IsDashing()) return;

    for (int ei = 0;ei < ENEMY_MAX;ei++) {

        if (!Enemy_IsEnable(ei)) continue;

        if (Collision_IsOverlapCircle(Player_GetCollision(), Enemy_GetCollision(ei))) {

            //HIT
            Player_Destroy();
            Enemy_Destory(ei);
            
        }
    }
}

void hitJudgementBulletVSBoss()
{
    for (int bi = 0; bi < BULLET_MAX; bi++) {
        if (!Bullet_IsEnable(bi)) continue;

        for (int bossi = 0; bossi < BOSS_MAX; bossi++) {
            if (!Boss_IsEnable(bossi)) continue;

            if (Collision_IsOverlapCircle(Bullet_GetCollision(bi), Boss_GetCollision(bossi))) {
                // HIT（暫時取消音效：僅扣血與銷毀子彈，不觸發爆炸效果音）
                Bullet_Destroy(bi);
                Boss_Damage(bossi, 1); // 每顆子彈造成1點傷害
                // 原本如有 Effect_Create() 或 PlayAudio() 的呼叫，此處暫不觸發
            }
        }
    }
}

void hitJudgementPlayerVSBoss()
{
    if (!Player_IsEnable()) return;
    
    // 衝刺時跳過與Boss的碰撞檢測
    if (Player_IsDashing()) return;

    for (int bossi = 0; bossi < BOSS_MAX; bossi++) {
        if (!Boss_IsEnable(bossi)) continue;

        if (Collision_IsOverlapCircle(Player_GetCollision(), Boss_GetCollision(bossi))) {
            // HIT - 玩家碰到boss會受傷，扣除1點血量
            Player_Damage(1);
            OutputDebugStringA("Player hit boss! Damage taken.\n");
        }
    }
}

void hitJudgementBossBulletVSPlayer()
{
    if (!Player_IsEnable()) return;
    
    // 衝刺時跳過與BOSS子彈的碰撞檢測
    if (Player_IsDashing()) return;

    for (int bi = 0; bi < BOSS_BULLET_MAX; bi++) {
        if (!BossBullet_IsEnable(bi)) continue;

        if (Collision_IsOverlapCircle(BossBullet_GetCollision(bi), Player_GetCollision())) {
            // HIT - 玩家被BOSS子彈擊中，扣除1點血量
            BossBullet_Destroy(bi);
            Player_Damage(1);
            OutputDebugStringA("Player hit by boss bullet! Damage taken.\n");
        }
    }
}

// 勝利選單相關函數實現
static int g_VictoryFontTexId = -1;
static int g_VictoryMenuOption = 0; // 0: RETRY, 1: BACK TO TITLE
static bool g_VictoryInitialized = false;
static bool g_RetryRequested = false;
static bool g_BackToTitleRequested = false;

bool Game_IsVictory()
{
    return g_IsVictory;
}

void Game_SetVictory(bool victory)
{
    g_IsVictory = victory;
    if (victory) {
        // 初始化勝利選單
        if (!g_VictoryInitialized) {
            g_VictoryFontTexId = Texture_Load(L"consolab_ascii_512.png");
            g_VictoryInitialized = true;
        }
        g_VictoryMenuOption = 0;
        g_RetryRequested = false;
        g_BackToTitleRequested = false;
        
        // 調試信息
        char debugMsg[256];
        sprintf(debugMsg, "Game_SetVictory: Victory set to true, Font texture ID = %d, Menu option = %d\n", 
                g_VictoryFontTexId, g_VictoryMenuOption);
        OutputDebugStringA(debugMsg);
        
        // 檢查字體紋理是否載入成功
        if (g_VictoryFontTexId == -1) {
            OutputDebugStringA("Game_SetVictory: WARNING - Font texture failed to load!\n");
        } else {
            OutputDebugStringA("Game_SetVictory: Font texture loaded successfully\n");
        }
    } else {
        OutputDebugStringA("Game_SetVictory: Victory set to false\n");
    }
}

// 計算文字寬度
float Game_GetVictoryTextWidth(const char* text)
{
    if (!text) return 0.0f;
    
    const float FONT_WIDTH = 32.0f;
    int length = 0;
    while (text[length]) length++;
    
    return length * FONT_WIDTH * 0.75f;
}

// 繪製文字
void Game_DrawVictoryText(const char* text, float x, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text || g_VictoryFontTexId == -1) {
        OutputDebugStringA("Game_DrawVictoryText: Invalid parameters\n");
        return;
    }

    const float FONT_WIDTH = 32.0f;
    const float FONT_HEIGHT = 32.0f;
    
    // 設定顏色
    DirectX::XMFLOAT4 color = { r, g, b, 1.0f };

    float currentX = x;
    while (*text) {
        char c = *text;
        if (c >= ' ' && c <= '~') {
            int index = c - ' ';
            int tex_x = (index % 16) * 32;
            int tex_y = (index / 16) * 32;
            
            // 繪製字符
            Sprite_Draw(g_VictoryFontTexId, currentX, y, FONT_WIDTH, FONT_HEIGHT, 
                       tex_x, tex_y, 32, 32, color);
        }
        currentX += FONT_WIDTH * 0.75f; // 字符間距
        text++;
    }
}

// 繪製置中文字
void Game_DrawVictoryTextCentered(const char* text, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text) return;
    
    float textWidth = Game_GetVictoryTextWidth(text);
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float x = (screenWidth - textWidth) * 0.5f;
    
    Game_DrawVictoryText(text, x, y, r, g, b);
}

void Game_HandleVictoryInput()
{
    // 調試信息
    static int debugCounter = 0;
    debugCounter++;
    if (debugCounter % 60 == 0) { // 每秒輸出一次
        char debugMsg[256];
        sprintf(debugMsg, "Victory Input: Current option = %d\n", g_VictoryMenuOption);
        OutputDebugStringA(debugMsg);
    }
    
    // 鍵盤選單操作
    if (KeyLogger_IsTrigger(KK_UP) || KeyLogger_IsTrigger(KK_W)) {
        g_VictoryMenuOption = (g_VictoryMenuOption - 1 + 2) % 2;
        OutputDebugStringA("Victory Input: UP pressed, option changed\n");
    }
    
    if (KeyLogger_IsTrigger(KK_DOWN) || KeyLogger_IsTrigger(KK_S)) {
        g_VictoryMenuOption = (g_VictoryMenuOption + 1) % 2;
        OutputDebugStringA("Victory Input: DOWN pressed, option changed\n");
    }
    
    // 鍵盤確定
    if (KeyLogger_IsTrigger(KK_ENTER) || KeyLogger_IsTrigger(KK_SPACE)) {
        OutputDebugStringA("Victory Input: ENTER/SPACE pressed\n");
        if (g_VictoryMenuOption == 0) {
            // 重新開始遊戲
            OutputDebugStringA("Victory Input: Retry selected\n");
            g_RetryRequested = true;
            Fade_Start(1.0, true);
        } else {
            // 返回標題
            OutputDebugStringA("Victory Input: Back to title selected\n");
            g_BackToTitleRequested = true;
            Fade_Start(1.0, true);
        }
    }
    
    // ESC鍵返回標題
    if (KeyLogger_IsTrigger(KK_ESCAPE)) {
        OutputDebugStringA("Victory Input: ESC pressed, returning to title\n");
        g_BackToTitleRequested = true;
        Fade_Start(1.0, true);
    }

    // 滑鼠移動/點擊選單（參考暫停選單的邏輯）
    {
        static bool prevLeft = false;
        Mouse_State ms{};
        Mouse_GetState(&ms);

        float screenWidth = (float)Direct3D_GetBackBufferWidth();
        float screenHeight = (float)Direct3D_GetBackBufferHeight();

        const char* menuTexts[2] = { "RETRY", "BACK TO TITLE" };
        const float MENU_SPACING = 80.0f;
        const float FONT_HEIGHT = 32.0f;

        float totalMenuHeight = (2 - 1) * MENU_SPACING + FONT_HEIGHT;
        float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;

        for (int i = 0; i < 2; ++i) {
            float y = menuStartY + i * MENU_SPACING;
            float textWidth = Game_GetVictoryTextWidth(menuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float x0 = textX - 10.0f;
            float y0 = y;
            float x1 = textX + textWidth + 10.0f;
            float y1 = y + FONT_HEIGHT;

            if (ms.x >= x0 && ms.x <= x1 && ms.y >= y0 && ms.y <= y1) {
                g_VictoryMenuOption = i; // 滑鼠懸停即高亮
                bool leftTrigger = ms.leftButton && !prevLeft;
                if (leftTrigger) {
                    OutputDebugStringA("Victory Input: Mouse clicked on option\n");
                    if (g_VictoryMenuOption == 0) {
                        // 重新開始遊戲
                        OutputDebugStringA("Victory Input: Retry selected\n");
                        g_RetryRequested = true;
                        Fade_Start(1.0, true);
                    } else {
                        // 返回標題
                        OutputDebugStringA("Victory Input: Back to title selected\n");
                        g_BackToTitleRequested = true;
                        Fade_Start(1.0, true);
                    }
                }
            }
        }

        prevLeft = ms.leftButton;
    }
    
    // 淡出完成後切換場景
    if (Fade_GetState() == FADE_STATE_FINISHED_OUT) {
        if (g_RetryRequested) {
            // 重置勝利狀態
            g_IsVictory = false;
            g_RetryRequested = false;
            g_BackToTitleRequested = false;
            // 重新初始化遊戲
            Game_Finalize();
            Game_Initialize();
            // 重置淡入淡出狀態，確保遊戲場景能正確初始化
            Fade_Start(1.0, false);
        } else if (g_BackToTitleRequested) {
            // 重置勝利狀態
            g_IsVictory = false;
            g_RetryRequested = false;
            g_BackToTitleRequested = false;
            Scene_Change(SCENE_TITLE);
            // 重置淡入淡出狀態，確保標題場景能正確初始化
            Fade_Start(1.0, false);
        }
    }
}

void Game_DrawVictoryMenu()
{
    // 調試信息
    static int drawCounter = 0;
    drawCounter++;
    if (drawCounter % 60 == 0) { // 每秒輸出一次
        char debugMsg[256];
        sprintf(debugMsg, "Game_DrawVictoryMenu: Drawing with option %d\n", g_VictoryMenuOption);
        OutputDebugStringA(debugMsg);
    }
    
    // 獲取螢幕尺寸
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float screenHeight = (float)Direct3D_GetBackBufferHeight();
    
    // 繪製半透明背景
    static int g_WhiteTexId = -1;
    if (g_WhiteTexId == -1) {
        g_WhiteTexId = Texture_Load(L"white.png");
    }
    
    if (g_WhiteTexId >= 0) {
        // 繪製半透明黑色背景覆蓋整個螢幕
        DirectX::XMFLOAT4 bgColor = { 0.0f, 0.0f, 0.0f, 0.7f }; // 70%透明度
        Sprite_Draw(g_WhiteTexId, 0.0f, 0.0f, screenWidth, screenHeight, bgColor);
    }
    
    // 繪製勝利標題
    float titleY = (screenHeight * 0.25f);
    Game_DrawVictoryTextCentered("YOU WIN", titleY, 0.0f, 1.0f, 0.0f); // 綠色勝利文字
    
    // 選單選項
    const char* menuTexts[2] = { "RETRY", "BACK TO TITLE" };
    const float MENU_SPACING = 80.0f;
    const float FONT_HEIGHT = 32.0f;
    
    float totalMenuHeight = (2 - 1) * MENU_SPACING + FONT_HEIGHT;
    float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;
    
    // 繪製選單選項
    for (int i = 0; i < 2; i++) {
        float y = menuStartY + i * MENU_SPACING;
        
        // 檢查是否為當前選中選項
        if (i == g_VictoryMenuOption) {
            // 選中選項 - 黃色（跟暫停選單一致）
            Game_DrawVictoryTextCentered(menuTexts[i], y, 1.0f, 1.0f, 0.0f); // 黃色
            // 正確對齊的選中指示器
            float textWidth = Game_GetVictoryTextWidth(menuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float arrowSpacing = 50.0f;
            
            // 左箭頭 - 對齊文字左側
            Game_DrawVictoryText(">", textX - arrowSpacing, y, 1.0f, 1.0f, 0.0f); // 黃色
            // 右箭頭 - 對齊文字右側
            Game_DrawVictoryText("<", textX + textWidth + arrowSpacing - Game_GetVictoryTextWidth("<"), y, 1.0f, 1.0f, 0.0f); // 黃色
        } else {
            // 未選中選項 - 灰色
            Game_DrawVictoryTextCentered(menuTexts[i], y, 0.8f, 0.8f, 0.8f); // 灰色
        }
    }
    
    // 繪製操作提示
    Game_DrawVictoryTextCentered("Use UP/DOWN or W/S to select", screenHeight - 100.0f, 0.6f, 0.6f, 0.6f);
    Game_DrawVictoryTextCentered("Press ENTER/SPACE to confirm or ESC to return to title", screenHeight - 70.0f, 0.6f, 0.6f, 0.6f);
}

// 死亡選單相關函數實現
static int g_DeathFontTexId = -1;
static int g_DeathMenuOption = 0; // 0: RETRY, 1: BACK TO TITLE
static bool g_DeathInitialized = false;
static bool g_DeathRetryRequested = false;
static bool g_DeathBackToTitleRequested = false;

bool Game_IsDeath()
{
    return g_IsDeath;
}

void Game_SetDeath(bool death)
{
    g_IsDeath = death;
    if (death) {
        // 初始化死亡選單
        if (!g_DeathInitialized) {
            g_DeathFontTexId = Texture_Load(L"consolab_ascii_512.png");
            g_DeathInitialized = true;
        }
        g_DeathMenuOption = 0;
        g_DeathRetryRequested = false;
        g_DeathBackToTitleRequested = false;
        
        // 調試信息
        char debugMsg[256];
        sprintf(debugMsg, "Game_SetDeath: Death set to true, Font texture ID = %d, Menu option = %d\n", 
                g_DeathFontTexId, g_DeathMenuOption);
        OutputDebugStringA(debugMsg);
        
        // 檢查字體紋理是否載入成功
        if (g_DeathFontTexId == -1) {
            OutputDebugStringA("Game_SetDeath: WARNING - Font texture failed to load!\n");
        } else {
            OutputDebugStringA("Game_SetDeath: Font texture loaded successfully\n");
        }
    } else {
        OutputDebugStringA("Game_SetDeath: Death set to false\n");
    }
}

// 計算文字寬度
float Game_GetDeathTextWidth(const char* text)
{
    if (!text) return 0.0f;
    
    const float FONT_WIDTH = 32.0f;
    int length = 0;
    while (text[length]) length++;
    
    return length * FONT_WIDTH * 0.75f;
}

// 繪製文字
void Game_DrawDeathText(const char* text, float x, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text || g_DeathFontTexId == -1) {
        OutputDebugStringA("Game_DrawDeathText: Invalid parameters\n");
        return;
    }

    const float FONT_WIDTH = 32.0f;
    const float FONT_HEIGHT = 32.0f;
    
    // 設定顏色
    DirectX::XMFLOAT4 color = { r, g, b, 1.0f };

    float currentX = x;
    while (*text) {
        char c = *text;
        if (c >= ' ' && c <= '~') {
            int index = c - ' ';
            int tex_x = (index % 16) * 32;
            int tex_y = (index / 16) * 32;
            
            // 繪製字符
            Sprite_Draw(g_DeathFontTexId, currentX, y, FONT_WIDTH, FONT_HEIGHT, 
                       tex_x, tex_y, 32, 32, color);
        }
        currentX += FONT_WIDTH * 0.75f; // 字符間距
        text++;
    }
}

// 繪製置中文字
void Game_DrawDeathTextCentered(const char* text, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text) return;
    
    float textWidth = Game_GetDeathTextWidth(text);
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float x = (screenWidth - textWidth) * 0.5f;
    
    Game_DrawDeathText(text, x, y, r, g, b);
}

void Game_HandleDeathInput()
{
    // 調試信息
    static int debugCounter = 0;
    debugCounter++;
    if (debugCounter % 60 == 0) { // 每秒輸出一次
        char debugMsg[256];
        sprintf(debugMsg, "Death Input: Current option = %d\n", g_DeathMenuOption);
        OutputDebugStringA(debugMsg);
    }
    
    // 鍵盤選單操作
    if (KeyLogger_IsTrigger(KK_UP) || KeyLogger_IsTrigger(KK_W)) {
        g_DeathMenuOption = (g_DeathMenuOption - 1 + 2) % 2;
        OutputDebugStringA("Death Input: UP pressed, option changed\n");
    }
    
    if (KeyLogger_IsTrigger(KK_DOWN) || KeyLogger_IsTrigger(KK_S)) {
        g_DeathMenuOption = (g_DeathMenuOption + 1) % 2;
        OutputDebugStringA("Death Input: DOWN pressed, option changed\n");
    }
    
    // 鍵盤確定
    if (KeyLogger_IsTrigger(KK_ENTER) || KeyLogger_IsTrigger(KK_SPACE)) {
        OutputDebugStringA("Death Input: ENTER/SPACE pressed\n");
        if (g_DeathMenuOption == 0) {
            // 重新開始遊戲
            OutputDebugStringA("Death Input: Retry selected\n");
            g_DeathRetryRequested = true;
            Fade_Start(1.0, true);
        } else {
            // 返回標題
            OutputDebugStringA("Death Input: Back to title selected\n");
            g_DeathBackToTitleRequested = true;
            Fade_Start(1.0, true);
        }
    }
    
    // ESC鍵返回標題
    if (KeyLogger_IsTrigger(KK_ESCAPE)) {
        OutputDebugStringA("Death Input: ESC pressed, returning to title\n");
        g_DeathBackToTitleRequested = true;
        Fade_Start(1.0, true);
    }

    // 滑鼠移動/點擊選單（參考暫停選單的邏輯）
    {
        static bool prevLeft = false;
        Mouse_State ms{};
        Mouse_GetState(&ms);

        float screenWidth = (float)Direct3D_GetBackBufferWidth();
        float screenHeight = (float)Direct3D_GetBackBufferHeight();

        const char* menuTexts[2] = { "RETRY", "BACK TO TITLE" };
        const float MENU_SPACING = 80.0f;
        const float FONT_HEIGHT = 32.0f;

        float totalMenuHeight = (2 - 1) * MENU_SPACING + FONT_HEIGHT;
        float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;

        for (int i = 0; i < 2; ++i) {
            float y = menuStartY + i * MENU_SPACING;
            float textWidth = Game_GetDeathTextWidth(menuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float x0 = textX - 10.0f;
            float y0 = y;
            float x1 = textX + textWidth + 10.0f;
            float y1 = y + FONT_HEIGHT;

            if (ms.x >= x0 && ms.x <= x1 && ms.y >= y0 && ms.y <= y1) {
                g_DeathMenuOption = i; // 滑鼠懸停即高亮
                bool leftTrigger = ms.leftButton && !prevLeft;
                if (leftTrigger) {
                    OutputDebugStringA("Death Input: Mouse clicked on option\n");
                    if (g_DeathMenuOption == 0) {
                        // 重新開始遊戲
                        OutputDebugStringA("Death Input: Retry selected\n");
                        g_DeathRetryRequested = true;
                        Fade_Start(1.0, true);
                    } else {
                        // 返回標題
                        OutputDebugStringA("Death Input: Back to title selected\n");
                        g_DeathBackToTitleRequested = true;
                        Fade_Start(1.0, true);
                    }
                }
            }
        }

        prevLeft = ms.leftButton;
    }
    
    // 淡出完成後切換場景
    if (Fade_GetState() == FADE_STATE_FINISHED_OUT) {
        if (g_DeathRetryRequested) {
            // 重置死亡狀態
            g_IsDeath = false;
            g_DeathRetryRequested = false;
            g_DeathBackToTitleRequested = false;
            // 重新初始化遊戲
            Game_Finalize();
            Game_Initialize();
            // 重置淡入淡出狀態，確保遊戲場景能正確初始化
            Fade_Start(1.0, false);
        } else if (g_DeathBackToTitleRequested) {
            // 重置死亡狀態
            g_IsDeath = false;
            g_DeathRetryRequested = false;
            g_DeathBackToTitleRequested = false;
            Scene_Change(SCENE_TITLE);
            // 重置淡入淡出狀態，確保標題場景能正確初始化
            Fade_Start(1.0, false);
        }
    }
}

void Game_DrawDeathMenu()
{
    // 調試信息
    static int drawCounter = 0;
    drawCounter++;
    if (drawCounter % 60 == 0) { // 每秒輸出一次
        char debugMsg[256];
        sprintf(debugMsg, "Game_DrawDeathMenu: Drawing with option %d\n", g_DeathMenuOption);
        OutputDebugStringA(debugMsg);
    }
    
    // 獲取螢幕尺寸
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float screenHeight = (float)Direct3D_GetBackBufferHeight();
    
    // 繪製半透明背景
    static int g_DeathWhiteTexId = -1;
    if (g_DeathWhiteTexId == -1) {
        g_DeathWhiteTexId = Texture_Load(L"white.png");
    }
    
    if (g_DeathWhiteTexId >= 0) {
        // 繪製半透明黑色背景覆蓋整個螢幕
        DirectX::XMFLOAT4 bgColor = { 0.0f, 0.0f, 0.0f, 0.7f }; // 70%透明度
        Sprite_Draw(g_DeathWhiteTexId, 0.0f, 0.0f, screenWidth, screenHeight, bgColor);
    }
    
    // 繪製死亡標題
    float titleY = (screenHeight * 0.25f);
    Game_DrawDeathTextCentered("YOU DIE", titleY, 1.0f, 0.0f, 0.0f); // 紅色死亡文字
    
    // 選單選項
    const char* menuTexts[2] = { "RETRY", "BACK TO TITLE" };
    const float MENU_SPACING = 80.0f;
    const float FONT_HEIGHT = 32.0f;
    
    // 計算選單位置
    float totalMenuHeight = (2 - 1) * MENU_SPACING + FONT_HEIGHT;
    float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;
    
    // 繪製選單選項
    for (int i = 0; i < 2; i++) {
        float y = menuStartY + i * MENU_SPACING;
        
        // 檢查是否為當前選中選項
        if (i == g_DeathMenuOption) {
            // 繪製選中指示器
            float textWidth = Game_GetDeathTextWidth(menuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float arrowSpacing = 50.0f;
            
            // 左箭頭
            Game_DrawDeathText(">", textX - arrowSpacing, y, 1.0f, 1.0f, 0.0f); // 黃色
            // 選單文字
            Game_DrawDeathTextCentered(menuTexts[i], y, 1.0f, 1.0f, 0.0f); // 黃色
            // 右箭頭
            Game_DrawDeathText("<", textX + textWidth + arrowSpacing - Game_GetDeathTextWidth("<"), y, 1.0f, 1.0f, 0.0f); // 黃色
        } else {
            // 未選中選項
            Game_DrawDeathTextCentered(menuTexts[i], y, 0.8f, 0.8f, 0.8f); // 灰色
        }
    }
    
    // 繪製操作提示
    Game_DrawDeathTextCentered("Use UP/DOWN or W/S to select", screenHeight - 100.0f, 0.6f, 0.6f, 0.6f);
    Game_DrawDeathTextCentered("Press ENTER/SPACE to confirm or ESC to return to title", screenHeight - 70.0f, 0.6f, 0.6f, 0.6f);
}
