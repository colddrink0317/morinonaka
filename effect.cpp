#define _CRT_SECURE_NO_WARNINGS
/*=======================================================================


      [effect.cpp]


                                                      Author : Marin
                                                      Date   : 2025/01/27
========================================================================*/
#include "effect.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "direct3d.h"
#include "texture.h"
#include "sprite.h"
#include "sprite_anim.h"
#include "collision.h"
#include "polygon.h"
#include "camera.h"
#include "audio.h"
#include <stdio.h>
#include <windows.h>
#include <algorithm>


struct Effect
{
    XMFLOAT2 position;
    float width;
    float height;
    int sprite_anim_id;
    bool isEnable;
    float timer; // 添加計時器字段
    bool facingRight; // 添加面向方向字段
};

struct DoubleJumpEffect
{
    XMFLOAT2 position;
    float timer;
    float scale;
    bool isEnable;
};

struct DashEffect
{
    XMFLOAT2 position;
    float timer;
    float length;
    bool facingRight;
    bool isEnable;
};

// Boss招式效果結構
struct BossAttack1Effect // 圓形劍氣
{
    XMFLOAT2 position;
    float timer;
    float radius;
    bool isEnable;
};

struct BossAttack2Effect // 衝鋒槍掃射
{
    XMFLOAT2 position;
    float timer;
    float angle;
    bool facingRight;
    bool isEnable;
};

struct BossAttack3Effect // 背後刺擊
{
    XMFLOAT2 position;
    float timer;
    float length;
    bool facingRight;
    bool isEnable;
    int sprite_anim_id; // 添加動畫ID以支援motion3.png
};

struct BossAttack4Effect // 衝刺斬擊
{
    XMFLOAT2 position;
    float timer;
    float length;
    bool facingRight;
    bool isEnable;
    int sprite_anim_id; // 動畫播放器ID
};



static constexpr int EFFECT_MAX = 256;
static Effect g_Effects[EFFECT_MAX]{};
static int g_EffectTexId;
static int g_AnimPatternId = -1;
static int g_EffectSoundId = -1;
static int g_Motion1TexId = -1;
static int g_Motion1PtnBase = -1; // 4 張（149x100）基礎序列
static int g_Motion1PtnTail = -1; // 2 張（第3、4張）
static int g_Motion3TexId = -1; // motion3.png 用於招式三斬擊特效
static int g_Motion3PtnId = -1; // motion3.png 的動畫模式
static int g_ShieldTexId = -1; // shield.png 用於招式四盾牌
int g_ShieldPtnId = -1; // shield.png 的動畫模式
static int g_Motion4TexId = -1; // motion4.png 用於招式四光波
static int g_Motion4PtnId = -1; // motion4.png 的動畫模式

static constexpr int DOUBLE_JUMP_EFFECT_MAX = 32;
static DoubleJumpEffect g_DoubleJumpEffects[DOUBLE_JUMP_EFFECT_MAX]{};
static constexpr int DASH_EFFECT_MAX = 32;
static DashEffect g_DashEffects[DASH_EFFECT_MAX]{};
static int g_WhiteTexId = -1;

// Boss招式效果陣列
static constexpr int BOSS_ATTACK1_EFFECT_MAX = 16;
static BossAttack1Effect g_BossAttack1Effects[BOSS_ATTACK1_EFFECT_MAX]{};
// 追蹤最近一次招式1特效的顯示參數，供碰撞近似
static XMFLOAT2 g_LastAttack1Center{0.0f, 0.0f};
static float g_LastAttack1Width = 0.0f;
static float g_LastAttack1Height = 0.0f;
static bool g_LastAttack1Active = false; // 標記招式1是否正在使用

// 追蹤最近一次招式2特效的顯示參數，供碰撞近似
static XMFLOAT2 g_LastAttack2Center{0.0f, 0.0f};
static float g_LastAttack2Width = 0.0f;
static float g_LastAttack2Height = 0.0f;
static bool g_LastAttack2FacingRight = true;
static bool g_LastAttack2Active = false; // 標記招式2是否正在使用

// 追蹤最近一次招式3特效的顯示參數，供碰撞近似
static XMFLOAT2 g_LastAttack3Center{0.0f, 0.0f};
static float g_LastAttack3Width = 0.0f;
static float g_LastAttack3Height = 0.0f;
static bool g_LastAttack3Active = false; // 標記招式3是否正在使用

// 追蹤最近一次招式4特效的顯示參數，供碰撞近似
static XMFLOAT2 g_LastAttack4Center{0.0f, 0.0f};
static float g_LastAttack4Width = 0.0f;
static float g_LastAttack4Height = 0.0f;
static bool g_LastAttack4FacingRight = true;
static bool g_LastAttack4Active = false; // 標記招式4是否正在使用
static constexpr int BOSS_ATTACK2_EFFECT_MAX = 16;
static BossAttack2Effect g_BossAttack2Effects[BOSS_ATTACK2_EFFECT_MAX]{};
static constexpr int BOSS_ATTACK3_EFFECT_MAX = 16;
static BossAttack3Effect g_BossAttack3Effects[BOSS_ATTACK3_EFFECT_MAX]{};
static constexpr int BOSS_ATTACK4_EFFECT_MAX = 16;
static BossAttack4Effect g_BossAttack4Effects[BOSS_ATTACK4_EFFECT_MAX]{};


void Effect_Initialize()
{
    for (Effect& e : g_Effects) {
        e.isEnable = false;
        e.width = 64.0f;
        e.height = 64.0f;
        e.timer = 0.0f;
        e.facingRight = true;
        e.sprite_anim_id = -1;
    }
    
    for (DoubleJumpEffect& dj : g_DoubleJumpEffects) {
        dj.isEnable = false;
    }
    
    for (DashEffect& dash : g_DashEffects) {
        dash.isEnable = false;
    }
    
    // 初始化Boss招式效果
    for (BossAttack1Effect& effect : g_BossAttack1Effects) {
        effect.isEnable = false;
    }
    for (BossAttack2Effect& effect : g_BossAttack2Effects) {
        effect.isEnable = false;
    }
    for (BossAttack3Effect& effect : g_BossAttack3Effects) {
        effect.isEnable = false;
        effect.sprite_anim_id = -1; // 初始化動畫ID
    }
    for (BossAttack4Effect& effect : g_BossAttack4Effects) {
        effect.isEnable = false;
        effect.sprite_anim_id = -1; // 初始化動畫ID
    }
    
    // 初始化招式active標記
    g_LastAttack1Active = false;
    g_LastAttack2Active = false;
    g_LastAttack3Active = false;
    g_LastAttack4Active = false;


    g_EffectTexId = Texture_Load(L"Explosion.png");
    g_Motion1TexId = Texture_Load(L"motion1.png");
    g_Motion3TexId = Texture_Load(L"motion3.png"); // 載入motion3.png用於招式三
    g_WhiteTexId = Texture_Load(L"white.png");
    g_EffectSoundId = LoadAudio("maou_se_battle_explosion03.wav");
    
    // 調試信息
    char debugMsg[256];
    sprintf(debugMsg, "Effect_Initialize - Motion3 Texture ID: %d\n", g_Motion3TexId);
    OutputDebugStringA(debugMsg);
    
    g_AnimPatternId = SpriteAnim_RegisterPattern(g_EffectTexId,16, 4, 0.05,{256, 256},{0,0}, false);
    // motion1.png：每張 149x100，水平 4 張
    g_Motion1PtnBase = SpriteAnim_RegisterPattern(g_Motion1TexId, 4, 4, 0.08, {149, 100}, {0, 0}, false);
    // tail：取第3、4張（索引 2、3）— 透過分開註冊一個 2 張序列
    // SpriteAnim 的介面沒有子序列 API：用起始偏移來處理（假設支援）若不支援則重複註冊整張並在播放時跳段
    g_Motion1PtnTail = SpriteAnim_RegisterPattern(g_Motion1TexId, 2, 2, 0.08, {149, 100}, {149*2, 0}, false);
    // motion3.png：註冊動畫模式（8幀，每幀64x64）
    // 嘗試不同的參數設定
    g_Motion3PtnId = SpriteAnim_RegisterPattern(g_Motion3TexId, 8, 8, 0.05, {64, 64}, {0, 0}, true);
    
    // 調試信息
    sprintf(debugMsg, "Effect_Initialize - Motion3 Pattern ID: %d (修改參數)\n", g_Motion3PtnId);
    OutputDebugStringA(debugMsg);
    
    // 測試動畫模式是否正確
    if (g_Motion3PtnId >= 0) {
        int testPlayerId = SpriteAnim_CreatePlayer(g_Motion3PtnId);
        sprintf(debugMsg, "Effect_Initialize - Motion3 測試播放器 ID: %d\n", testPlayerId);
        OutputDebugStringA(debugMsg);
        if (testPlayerId >= 0) {
            SpriteAnim_DestroyPlayer(testPlayerId);
        }
    }
    
    // shield.png：載入紋理
    g_ShieldTexId = Texture_Load(L"shield.png");
    
    // 調試信息 - 檢查shield.png載入
    sprintf(debugMsg, "Effect_Initialize - Shield Texture ID: %d (should be >= 0)\n", g_ShieldTexId);
    OutputDebugStringA(debugMsg);
    
    // shield.png：註冊動畫模式（3幀，每幀64x64）
    if (g_ShieldTexId >= 0) {
        g_ShieldPtnId = SpriteAnim_RegisterPattern(g_ShieldTexId, 3, 3, 0.1, {64, 64}, {0, 0}, true);
        sprintf(debugMsg, "Effect_Initialize - Shield Pattern ID: %d (should be >= 0)\n", g_ShieldPtnId);
        OutputDebugStringA(debugMsg);
    } else {
        g_ShieldPtnId = -1;
        sprintf(debugMsg, "Effect_Initialize - Shield texture failed to load!\n");
        OutputDebugStringA(debugMsg);
    }
    
    // motion4.png：載入紋理
    g_Motion4TexId = Texture_Load(L"motion4.png");
    
    // motion4.png：註冊動畫模式（7幀，每幀64x64）
    g_Motion4PtnId = SpriteAnim_RegisterPattern(g_Motion4TexId, 7, 7, 0.15, {64, 64}, {0, 0}, false);
    
    // 調試信息
    sprintf(debugMsg, "Effect_Initialize - Shield Texture ID: %d\n", g_ShieldTexId);
    OutputDebugStringA(debugMsg);
    sprintf(debugMsg, "Effect_Initialize - Shield Pattern ID: %d\n", g_ShieldPtnId);
    OutputDebugStringA(debugMsg);
    sprintf(debugMsg, "Effect_Initialize - Motion4 Texture ID: %d\n", g_Motion4TexId);
    OutputDebugStringA(debugMsg);
    sprintf(debugMsg, "Effect_Initialize - Motion4 Pattern ID: %d\n", g_Motion4PtnId);
    OutputDebugStringA(debugMsg);
    
    // 移除永久測試特效，因為繪製系統已經確認正常
    // 現在專注於調試Boss招式三的特效
}

void Effect_Finalize()
{
    UnloadAudio(g_EffectSoundId);
}

void Effect_Update()
{
    // 調試信息 - 檢查啟用的通用Effect數量
    static int globalUpdateCounter = 0;
    globalUpdateCounter++;
    if (globalUpdateCounter % 60 == 0) { // 每60幀輸出一次
        int activeEffects = 0;
        for (const Effect& e : g_Effects) {
            if (e.isEnable) activeEffects++;
        }
        char debugMsg[256];
        sprintf(debugMsg, "Effect_Update [GLOBAL] - Active generic effects: %d\n", activeEffects);
        OutputDebugStringA(debugMsg);
    }
    
    for (Effect& e : g_Effects) {

        if (!e.isEnable) continue;

        // 檢查計時器（如果有設置）
        if (e.timer > 0.0f) {
            e.timer -= 0.016f; // 60FPS
            
            // 調試信息 - 檢查動畫播放狀態
            static int updateCounter = 0;
            updateCounter++;
            if (updateCounter % 60 == 0) { // 每60幀輸出一次
                char debugMsg[256];
                sprintf(debugMsg, "Effect_Update [GENERIC] - Timer: %.2f, Anim ID: %d, IsStopped: %s, Position: (%.1f, %.1f)\n", 
                       e.timer, e.sprite_anim_id, SpriteAnim_IsStopped(e.sprite_anim_id) ? "Yes" : "No", e.position.x, e.position.y);
                OutputDebugStringA(debugMsg);
            }
            
            // 當計時器結束時，停止特效
            if (e.timer <= 0.0f) {
                if (e.sprite_anim_id >= 0) {
                    SpriteAnim_DestroyPlayer(e.sprite_anim_id);
                    e.sprite_anim_id = -1;
                }
                e.isEnable = false;
                
                // 重置對應招式的active標記（根據位置或其他特徵判斷）
                // 這裡需要根據實際情況判斷是哪個招式的特效
                // 暫時先重置所有active標記，確保安全
                g_LastAttack1Active = false;
                g_LastAttack3Active = false;
                g_LastAttack4Active = false;
                
                // 調試信息
                char debugMsg[256];
                sprintf(debugMsg, "Effect_Update - Effect finished! Timer: %.2f\n", e.timer);
                OutputDebugStringA(debugMsg);
            }
        } else {
            // 如果沒有設置計時器，使用原有的邏輯
            if (SpriteAnim_IsStopped(e.sprite_anim_id)) { 
                e.isEnable = false; 
            }
        }
    }
    
    // 
    for (DoubleJumpEffect& dj : g_DoubleJumpEffects) {
        if (!dj.isEnable) continue;
        
        dj.timer -= 0.016f; //  60FPS
        dj.scale += 1.5f * 0.016f; // 
        
        if (dj.timer <= 0.0f) {
            dj.isEnable = false;
        }
    }
    
    // 更新Boss招式效果
    for (BossAttack1Effect& effect : g_BossAttack1Effects) {
        if (!effect.isEnable) continue;
        
        effect.timer -= 0.016f;
        effect.radius += 50.0f * 0.016f; // 圓形劍氣擴散
        
        if (effect.timer <= 0.0f) {
            effect.isEnable = false;
        }
    }
    
    for (BossAttack2Effect& effect : g_BossAttack2Effects) {
        if (!effect.isEnable) continue;
        
        effect.timer -= 0.016f;
        effect.angle += 90.0f * 0.016f; // 掃射角度變化
        
        if (effect.timer <= 0.0f) {
            effect.isEnable = false;
        }
    }
    
    for (BossAttack3Effect& effect : g_BossAttack3Effects) {
        if (!effect.isEnable) continue;
        
        effect.timer -= 0.016f;
        effect.length += 100.0f * 0.016f; // 刺擊長度延伸
        
        // 調試信息 - 檢查計時器更新
        static int updateCounter = 0;
        updateCounter++;
        if (updateCounter % 60 == 0) { // 每60幀輸出一次
            char debugMsg[256];
            sprintf(debugMsg, "Effect_Update Attack3 - 計時器更新! 剩餘時間: %.2f, 位置: (%.1f, %.1f)\n", 
                   effect.timer, effect.position.x, effect.position.y);
            OutputDebugStringA(debugMsg);
        }
        
        if (effect.timer <= 0.0f) {
            // 清理動畫資源
            if (effect.sprite_anim_id >= 0) {
                SpriteAnim_DestroyPlayer(effect.sprite_anim_id);
                effect.sprite_anim_id = -1;
            }
            effect.isEnable = false;
            
            // 調試信息 - 特效結束
            char debugMsg[256];
            sprintf(debugMsg, "Effect_Update Attack3 - 特效結束! 位置: (%.1f, %.1f)\n", 
                   effect.position.x, effect.position.y);
            OutputDebugStringA(debugMsg);
        }
    }
    
    for (BossAttack4Effect& effect : g_BossAttack4Effects) {
        if (!effect.isEnable) continue;
        
        effect.timer -= 0.016f;
        effect.length += 80.0f * 0.016f; // 斬擊長度延伸
        
        if (effect.timer <= 0.0f) {
            effect.isEnable = false;
        }
    }
    

    
    // 
    for (DashEffect& dash : g_DashEffects) {
        if (!dash.isEnable) continue;
        
        dash.timer -= 0.016f; //  60FPS
        dash.length += 100.0f * 0.016f; // 
        
        if (dash.timer <= 0.0f) {
            dash.isEnable = false;
        }
    }
}

void Effect_Draw()
{
    // 攝影機偏移
    XMFLOAT2 camera_offset = Camera_GetWorldOffset();
    
    for (Effect& e : g_Effects) {
        if (!e.isEnable) continue;
        
        float sx = e.position.x - camera_offset.x - e.width * 0.5f;
        float sy = e.position.y - camera_offset.y - e.height * 0.5f;
        
        // 如果是測試標記（sprite_anim_id為-1），繪製藍色矩形
        if (e.sprite_anim_id == -1) {
            DirectX::XMFLOAT4 testColor = { 0.0f, 0.0f, 1.0f, 1.0f }; // 藍色
            Sprite_Draw(g_WhiteTexId, sx, sy, e.width, e.height, testColor);
        } else {
                    // 根據面向方向決定是否翻轉
        bool flipX = false;
        if (e.facingRight == false) { // 如果面向左邊，則翻轉
            flipX = true;
        }
        
        // 調試信息 - 檢查繪製
        static int drawCounter = 0;
        drawCounter++;
        if (drawCounter % 60 == 0) { // 每60幀輸出一次
            char debugMsg[256];
            sprintf(debugMsg, "Effect_Draw [GENERIC] - Drawing effect! Timer: %.2f, Anim ID: %d, Pos: (%.1f, %.1f), Flip: %s\n", 
                   e.timer, e.sprite_anim_id, sx, sy, flipX ? "Yes" : "No");
            OutputDebugStringA(debugMsg);
        }
        
        SpriteAnim_Draw(e.sprite_anim_id, sx, sy, e.width, e.height, flipX);
        }
    }
    for (DoubleJumpEffect& dj : g_DoubleJumpEffects) {
        if (!dj.isEnable) continue;
        
        // 
        float alpha = dj.timer / 0.6f; // 0.6
        
        // 
        float screen_x = dj.position.x - camera_offset.x;
        float screen_y = dj.position.y - camera_offset.y;
        
        // 
        for (int i = 0; i < 4; i++) {
            float size = 15.0f + (i * 10.0f) * dj.scale;
            float currentAlpha = alpha * (1.0f - i * 0.2f);
            if (currentAlpha > 0.0f) {
                DirectX::XMFLOAT4 color = { 1.0f, 1.0f, 0.3f, currentAlpha }; // 
                Sprite_Draw(g_WhiteTexId, 
                           screen_x - size/2, screen_y - size/2, 
                           size, size, color);
            }
        }
    }
    
    // 
    for (DashEffect& dash : g_DashEffects) {
        if (!dash.isEnable) continue;
        
        // 
        float screen_x = dash.position.x - camera_offset.x;
        float screen_y = dash.position.y - camera_offset.y;
        
        // 
        float alpha = dash.timer / 0.4f; // 0.4
        
        // 
        for (int i = 0; i < 5; i++) {
            float offset = i * 20.0f;
            float width = 40.0f - (i * 6.0f);
            float height = 15.0f;
            float currentAlpha = alpha * (1.0f - i * 0.15f);
            
            if (currentAlpha > 0.0f) {
                float effectX = screen_x + (dash.facingRight ? -offset : offset);
                DirectX::XMFLOAT4 color = { 1.0f, 0.5f, 0.0f, currentAlpha }; // 
                Sprite_Draw(g_WhiteTexId, 
                           effectX - width/2, screen_y - height/2, 
                           width, height, color);
            }
        }
    }
    
    // 繪製Boss招式效果
    for (BossAttack1Effect& effect : g_BossAttack1Effects) {
        if (!effect.isEnable) continue;
        
        float screen_x = effect.position.x - camera_offset.x;
        float screen_y = effect.position.y - camera_offset.y;
        float alpha = effect.timer / 0.5f; // 0.5秒持續時間
        
        // 圓形劍氣效果 - 多層圓圈
        for (int i = 0; i < 3; i++) {
            float radius = effect.radius + (i * 20.0f);
            float currentAlpha = alpha * (1.0f - i * 0.3f);
            if (currentAlpha > 0.0f) {
                DirectX::XMFLOAT4 color = { 0.8f, 0.2f, 0.8f, currentAlpha }; // 紫色劍氣
                Sprite_Draw(g_WhiteTexId, 
                           screen_x - radius, screen_y - radius, 
                           radius * 2, radius * 2, color);
            }
        }
    }
    
    for (BossAttack2Effect& effect : g_BossAttack2Effects) {
        if (!effect.isEnable) continue;
        
        float screen_x = effect.position.x - camera_offset.x;
        float screen_y = effect.position.y - camera_offset.y;
        float alpha = effect.timer / 0.8f; // 0.8秒持續時間
        
        // 衝鋒槍掃射效果 - 扇形區域
        // float angle = effect.angle * 3.14159f / 180.0f; // 轉弧度（暫時不使用）
        float length = 150.0f;
        float width = 60.0f;
        
        DirectX::XMFLOAT4 color = { 1.0f, 0.5f, 0.0f, alpha * 0.7f }; // 橙色掃射
        // 簡化為矩形區域
        float offsetX = effect.facingRight ? length/2 : -length/2;
        Sprite_Draw(g_WhiteTexId, 
                   screen_x + offsetX - width/2, screen_y - width/2, 
                   length, width, color);
    }
    
    for (BossAttack3Effect& effect : g_BossAttack3Effects) {
        if (!effect.isEnable) continue;
        
        float screen_x = effect.position.x - camera_offset.x;
        float screen_y = effect.position.y - camera_offset.y;
        float alpha = effect.timer / 0.4f; // 0.4秒持續時間
        
        // 調試信息 - 檢查鏡頭偏移和螢幕座標
        static int debugCounter = 0;
        debugCounter++;
        if (debugCounter % 180 == 0) { // 每3秒輸出一次，減少頻率
            char debugMsg[256];
            sprintf(debugMsg, "Effect_Draw Attack3 - 特效位置: 世界(%.1f, %.1f), 螢幕(%.1f, %.1f), 計時器: %.2f, Alpha: %.2f\n", 
                   effect.position.x, effect.position.y, screen_x, screen_y, effect.timer, alpha);
            OutputDebugStringA(debugMsg);
        }
        
        // 使用motion3.png的動畫效果
        if (effect.sprite_anim_id >= 0) { // 恢復動畫使用
            // 使用動畫系統繪製motion3.png（64x64）
            bool flipX = !effect.facingRight;
            
            // 調試信息 - 檢查動畫播放器狀態
            static int animDebugCounter = 0;
            animDebugCounter++;
            if (animDebugCounter % 120 == 0) { // 每2秒輸出一次
                char debugMsg[256];
                sprintf(debugMsg, "Effect_Draw Attack3 - 動畫播放器! ID: %d, 位置: (%.1f, %.1f), 螢幕: (%.1f, %.1f), 翻轉: %s\n", 
                       effect.sprite_anim_id, effect.position.x, effect.position.y, screen_x, screen_y, flipX ? "是" : "否");
                OutputDebugStringA(debugMsg);
            }
            
            SpriteAnim_Draw(effect.sprite_anim_id, 
                           screen_x - 32.0f, screen_y - 32.0f, // 64x64的中心位置
                           64.0f, 64.0f, flipX);
        } else {
            // 備用：簡單的矩形效果
            DirectX::XMFLOAT4 color = { 1.0f, 0.0f, 0.0f, alpha }; // 紅色矩形，更容易看到
            
            // 使用計算出的螢幕座標，並讓特效更大更明顯
            float effectSize = 150.0f; // 增大特效尺寸
            Sprite_Draw(g_WhiteTexId, 
                       screen_x - effectSize/2, screen_y - effectSize/2, 
                       effectSize, effectSize, color);
            
            // 額外的調試信息 - 檢查繪製範圍
            static int drawCounter = 0;
            drawCounter++;
            if (drawCounter % 120 == 0) { // 每2秒輸出一次
                char debugMsg[256];
                sprintf(debugMsg, "Effect_Draw Attack3 - 繪製大矩形! 世界位置(%.1f, %.1f), 螢幕位置(%.1f, %.1f), 左上角(%.1f, %.1f), 大小(%.0fx%.0f), Alpha: %.2f\n", 
                       effect.position.x, effect.position.y, screen_x, screen_y, 
                       screen_x - effectSize/2, screen_y - effectSize/2, effectSize, effectSize, alpha);
                OutputDebugStringA(debugMsg);
            }
        }
    }
    
    for (BossAttack4Effect& effect : g_BossAttack4Effects) {
        if (!effect.isEnable) continue;
        
        // 光波位置：在boss前方，考慮橫向放大後的尺寸
        float lightWaveOffsetX = effect.facingRight ? 800.0f : -800.0f; // 大幅增加偏移量
        float world_x = effect.position.x + lightWaveOffsetX;
        float world_y = effect.position.y;
        
        float screen_x = world_x - camera_offset.x;
        float screen_y = world_y - camera_offset.y;
        
        // 使用motion4.png動畫作為光波效果
        if (g_Motion4PtnId >= 0) {
            // 創建動畫播放器（如果還沒有的話）
            if (effect.sprite_anim_id == -1) {
                effect.sprite_anim_id = SpriteAnim_CreatePlayer(g_Motion4PtnId);
            }
            
            if (effect.sprite_anim_id >= 0) {
                // 根據面向方向決定是否翻轉
                bool flipX = !effect.facingRight;
                // 將招式4光波的橫向放大為現在的7倍
                SpriteAnim_Draw(effect.sprite_anim_id, screen_x - 672.0f, screen_y - 96.0f, 1344.0f, 192.0f, flipX);
            }
        } else {
            // 備用：簡單的矩形效果
            float alpha = effect.timer / 0.6f; // 0.6秒持續時間
            DirectX::XMFLOAT4 color = { 1.0f, 0.2f, 0.2f, alpha }; // 紅色斬擊
            float offsetX = effect.facingRight ? effect.length/2 : -effect.length/2;
            Sprite_Draw(g_WhiteTexId, 
                       screen_x + offsetX - 15.0f, screen_y - 15.0f, 
                       effect.length, 30.0f, color);
        }
    }
    

}



void Effect_Create(const DirectX::XMFLOAT2& position)
{
    for (Effect& e : g_Effects) {

        if (e.isEnable) continue;

        e.isEnable = true;
        e.position = position;
        // 重置為通用爆炸預設尺寸，避免沿用大型特效的寬高
        e.width = 64.0f;
        e.height = 64.0f;
        e.sprite_anim_id = SpriteAnim_CreatePlayer(g_AnimPatternId);
        PlayAudio(g_EffectSoundId);
        break;
    }
}

// 僅產生爆炸影像，不播放音效（供命中Boss時使用）
void Effect_Create_NoSound(const DirectX::XMFLOAT2& position)
{
    for (Effect& e : g_Effects) {
        if (e.isEnable) continue;
        e.isEnable = true;
        e.position = position;
        // 重置為通用爆炸預設尺寸，避免沿用大型特效的寬高
        e.width = 64.0f;
        e.height = 64.0f;
        e.sprite_anim_id = SpriteAnim_CreatePlayer(g_AnimPatternId);
        break;
    }
}

void Effect_CreateDoubleJump(const DirectX::XMFLOAT2& position)
{
    for (DoubleJumpEffect& dj : g_DoubleJumpEffects) {
        if (dj.isEnable) continue;
        
        dj.isEnable = true;
        dj.position = position;
        dj.timer = 0.6f; // 0.6
        dj.scale = 1.0f;
        break;
    }
}

void Effect_CreateDash(const DirectX::XMFLOAT2& position, bool facingRight)
{
    for (DashEffect& dash : g_DashEffects) {
        if (dash.isEnable) continue;
        
        dash.isEnable = true;
        dash.position = position;
        dash.timer = 0.4f; // 0.4
        dash.length = 0.0f;
        dash.facingRight = facingRight;
        break;
    }
}

// Boss招式效果創建函數
void Effect_CreateBossAttack1(const DirectX::XMFLOAT2& position)
{
    int pattern = (g_Motion1PtnBase >= 0) ? g_Motion1PtnBase : g_AnimPatternId;
    for (Effect& e : g_Effects) {
        if (e.isEnable) continue;
        e.isEnable = true;
        e.position = position;
        e.width = 149.0f * 2.5f;
        e.height = 100.0f * 2.5f;
        // 上移使底部不低於Boss腳（Boss半高為 37.5）
        {
            float offset = e.height * 0.5f - 37.5f;
            if (offset > 0.0f) e.position.y -= offset;
        }
        e.sprite_anim_id = SpriteAnim_CreatePlayer(pattern);
        e.timer = 0.8f; // 設置計時器，0.8秒持續時間
        e.facingRight = true; // 設置面向方向（招式1不需要翻轉）
        g_LastAttack1Center = e.position;
        g_LastAttack1Width = e.width;
        g_LastAttack1Height = e.height;
        g_LastAttack1Active = true; // 標記招式1正在使用
        break;
    }
}

void Effect_CreateBossAttack1_Tail(const DirectX::XMFLOAT2& position)
{
    int pattern = (g_Motion1PtnTail >= 0) ? g_Motion1PtnTail : g_AnimPatternId;
    for (Effect& e : g_Effects) {
        if (e.isEnable) continue;
        e.isEnable = true;
        e.position = position;
        e.width = 149.0f * 2.5f;
        e.height = 100.0f * 2.5f;
        // 上移使底部不低於Boss腳
        {
            float offset = e.height * 0.5f - 37.5f;
            if (offset > 0.0f) e.position.y -= offset;
        }
        e.sprite_anim_id = SpriteAnim_CreatePlayer(pattern);
        e.timer = 0.6f; // 設置計時器，0.6秒持續時間（尾擊較短）
        e.facingRight = true; // 設置面向方向（招式1不需要翻轉）
        g_LastAttack1Center = e.position;
        g_LastAttack1Width = e.width;
        g_LastAttack1Height = e.height;
        g_LastAttack1Active = true; // 標記招式1正在使用
        break;
    }
}

bool Effect_IsPlayerHitByBossAttack1(const Circle& playerCollision)
{
    // 檢查招式1是否正在使用
    if (!g_LastAttack1Active) return false;
    
    // 以特效寬高中較小者/2 為半徑的近似圓形碰撞
    float radius = 0.5f * (g_LastAttack1Width < g_LastAttack1Height ? g_LastAttack1Width : g_LastAttack1Height);
    Circle a = { g_LastAttack1Center, radius };
    return Collision_IsOverlapCircle(a, playerCollision);
}

void Effect_CreateBossAttack2(const DirectX::XMFLOAT2& position, bool facingRight)
{
    for (BossAttack2Effect& effect : g_BossAttack2Effects) {
        if (effect.isEnable) continue;
        
        effect.isEnable = true;
        effect.position = position;
        effect.timer = 0.8f; // 0.8秒持續時間
        effect.angle = 0.0f; // 初始角度
        effect.facingRight = facingRight;
        
        // 更新招式2的追蹤參數（矩形區域：150.0f x 60.0f）
        g_LastAttack2Center = position;
        g_LastAttack2Width = 150.0f;
        g_LastAttack2Height = 60.0f;
        g_LastAttack2FacingRight = facingRight;
        g_LastAttack2Active = true; // 標記招式2正在使用
        break;
    }
}

void Effect_CreateBossAttack3(const DirectX::XMFLOAT2& position, bool facingRight)
{
    // 立即調試輸出
    char debugMsg[256];
    sprintf(debugMsg, "Effect_CreateBossAttack3 - 函數被調用! 位置: (%.1f, %.1f), 面向: %s\n", 
           position.x, position.y, facingRight ? "右" : "左");
    OutputDebugStringA(debugMsg);
    
    // 使用通用的Effect結構，與招式一相同的方式
    int pattern = (g_Motion3PtnId >= 0) ? g_Motion3PtnId : g_AnimPatternId;
    for (Effect& e : g_Effects) {
        if (e.isEnable) continue;
        e.isEnable = true;
        e.position = position;
        e.width = 64.0f * 5.0f;  // 放大5倍
        e.height = 64.0f * 5.0f; // 放大5倍
        e.sprite_anim_id = SpriteAnim_CreatePlayer(pattern);
        e.timer = 1.0f; // 1.0秒持續時間
        e.facingRight = facingRight; // 設置面向方向
        
        // 更新招式3的追蹤參數（320.0f x 320.0f）
        g_LastAttack3Center = e.position;
        g_LastAttack3Width = e.width;
        g_LastAttack3Height = e.height;
        g_LastAttack3Active = true; // 標記招式3正在使用
        
        sprintf(debugMsg, "Effect_CreateBossAttack3 - 使用通用Effect結構! Pattern ID: %d, Player ID: %d, 面向: %s\n", 
               pattern, e.sprite_anim_id, facingRight ? "右" : "左");
        OutputDebugStringA(debugMsg);
        break;
    }
    
    // 同時也創建BossAttack3Effect作為備用
    for (BossAttack3Effect& effect : g_BossAttack3Effects) {
        if (effect.isEnable) continue;
        
        effect.isEnable = true;
        effect.position = position;
        effect.timer = 0.4f; // 0.4秒持續時間
        effect.length = 0.0f; // 初始長度
        effect.facingRight = facingRight;
        
        // 使用motion3.png的動畫
        if (g_Motion3PtnId >= 0) {
            effect.sprite_anim_id = SpriteAnim_CreatePlayer(g_Motion3PtnId);
            // 調試信息
            sprintf(debugMsg, "Effect_CreateBossAttack3 - 創建動畫播放器成功! Pattern ID: %d, Player ID: %d\n", 
                   g_Motion3PtnId, effect.sprite_anim_id);
            OutputDebugStringA(debugMsg);
        } else {
            effect.sprite_anim_id = -1;
            // 調試信息
            sprintf(debugMsg, "Effect_CreateBossAttack3 - 動畫模式ID無效: %d\n", g_Motion3PtnId);
            OutputDebugStringA(debugMsg);
        }
        
        // 調試信息
        sprintf(debugMsg, "Effect_CreateBossAttack3 - 特效創建成功! 位置: (%.1f, %.1f), 面向: %s, 計時器: %.2f, 啟用狀態: %s\n", 
               position.x, position.y, facingRight ? "右" : "左", effect.timer, effect.isEnable ? "是" : "否");
        OutputDebugStringA(debugMsg);
        
        break;
    }
}

void Effect_CreateBossAttack4(const DirectX::XMFLOAT2& position, bool facingRight)
{
    // 使用通用的Effect結構來顯示motion4.png光波
    int pattern = (g_Motion4PtnId >= 0) ? g_Motion4PtnId : g_AnimPatternId;
    
    // 調試信息 - 檢查通用Effect陣列狀態
    int availableSlots = 0;
    for (const Effect& e : g_Effects) {
        if (!e.isEnable) availableSlots++;
    }
    char debugMsg[256];
    sprintf(debugMsg, "Effect_CreateBossAttack4 - Available slots in g_Effects: %d\n", availableSlots);
    OutputDebugStringA(debugMsg);
    
    for (Effect& e : g_Effects) {
        if (e.isEnable) continue;
        e.isEnable = true;
        
        // 光波位置：在boss前方，考慮橫向放大後的尺寸
        // 光波寬度為1344.0f，半寬為672.0f，需要確保光波不會穿過boss
        float lightWaveOffsetX = facingRight ? 800.0f : -800.0f; // 大幅增加偏移量
        e.position = {position.x + lightWaveOffsetX, position.y};
        
        e.width = 64.0f * 21.0f;  // 橫向放大7倍（3 * 7 = 21）
        e.height = 64.0f * 3.0f; // 保持原來的3倍高度
        e.sprite_anim_id = SpriteAnim_CreatePlayer(pattern);
        e.timer = 1.2f; // 1.2秒持續時間，確保動畫完整播放
        e.facingRight = facingRight; // 設置面向方向
        
        // 更新招式4的追蹤參數（1344.0f x 192.0f）
        g_LastAttack4Center = e.position;
        g_LastAttack4Width = e.width;
        g_LastAttack4Height = e.height;
        g_LastAttack4FacingRight = facingRight;
        g_LastAttack4Active = true; // 標記招式4正在使用
        
        // 調試信息
        char debugMsg[256];
        sprintf(debugMsg, "Effect_CreateBossAttack4 - Created light wave effect! Pattern ID: %d, Player ID: %d, Timer: %.2f, Position: (%.1f, %.1f), IsEnable: %s\n", 
               pattern, e.sprite_anim_id, e.timer, e.position.x, e.position.y, e.isEnable ? "Yes" : "No");
        OutputDebugStringA(debugMsg);
        
        // 立即檢查通用Effect陣列狀態
        int activeEffects = 0;
        for (const Effect& checkE : g_Effects) {
            if (checkE.isEnable) activeEffects++;
        }
        sprintf(debugMsg, "Effect_CreateBossAttack4 - IMMEDIATE CHECK: Active generic effects: %d\n", activeEffects);
        OutputDebugStringA(debugMsg);
        break;
    }
    
    // 同時也創建BossAttack4Effect作為備用
    for (BossAttack4Effect& effect : g_BossAttack4Effects) {
        if (effect.isEnable) continue;
        
        effect.isEnable = true;
        effect.position = position;
        effect.timer = 1.2f; // 1.2秒持續時間，確保動畫完整播放
        effect.length = 0.0f; // 初始長度
        effect.facingRight = facingRight;
        effect.sprite_anim_id = -1; // 初始化動畫ID
        break;
    }
}



// 招式2傷害檢測：矩形區域碰撞
bool Effect_IsPlayerHitByBossAttack2(const Circle& playerCollision)
{
    // 計算矩形區域的邊界
    float rectLeft = g_LastAttack2Center.x - g_LastAttack2Width * 0.5f;
    float rectRight = g_LastAttack2Center.x + g_LastAttack2Width * 0.5f;
    float rectTop = g_LastAttack2Center.y - g_LastAttack2Height * 0.5f;
    float rectBottom = g_LastAttack2Center.y + g_LastAttack2Height * 0.5f;
    
    // 根據面向方向調整矩形位置
    if (g_LastAttack2FacingRight) {
        rectLeft = g_LastAttack2Center.x;
        rectRight = g_LastAttack2Center.x + g_LastAttack2Width;
    } else {
        rectLeft = g_LastAttack2Center.x - g_LastAttack2Width;
        rectRight = g_LastAttack2Center.x;
    }
    
    // 圓形與矩形的碰撞檢測
    float closestX = std::max(rectLeft, std::min(playerCollision.center.x, rectRight));
    float closestY = std::max(rectTop, std::min(playerCollision.center.y, rectBottom));
    
    float distanceX = playerCollision.center.x - closestX;
    float distanceY = playerCollision.center.y - closestY;
    float distanceSquared = distanceX * distanceX + distanceY * distanceY;
    
    return distanceSquared <= playerCollision.radius * playerCollision.radius;
}

// 招式3傷害檢測：圓形區域碰撞
bool Effect_IsPlayerHitByBossAttack3(const Circle& playerCollision)
{
    // 檢查招式3是否正在使用
    if (!g_LastAttack3Active) return false;
    
    // 以特效寬高中較小者/2 為半徑的近似圓形碰撞
    float radius = 0.5f * (g_LastAttack3Width < g_LastAttack3Height ? g_LastAttack3Width : g_LastAttack3Height);
    Circle attackCircle = { g_LastAttack3Center, radius };
    return Collision_IsOverlapCircle(attackCircle, playerCollision);
}

// 招式4傷害檢測：矩形區域碰撞
bool Effect_IsPlayerHitByBossAttack4(const Circle& playerCollision)
{
    // 檢查招式4是否正在使用
    if (!g_LastAttack4Active) return false;
    
    // 計算矩形區域的邊界
    float rectLeft = g_LastAttack4Center.x - g_LastAttack4Width * 0.5f;
    float rectRight = g_LastAttack4Center.x + g_LastAttack4Width * 0.5f;
    float rectTop = g_LastAttack4Center.y - g_LastAttack4Height * 0.5f;
    float rectBottom = g_LastAttack4Center.y + g_LastAttack4Height * 0.5f;
    
    // 圓形與矩形的碰撞檢測
    float closestX = std::max(rectLeft, std::min(playerCollision.center.x, rectRight));
    float closestY = std::max(rectTop, std::min(playerCollision.center.y, rectBottom));
    
    float distanceX = playerCollision.center.x - closestX;
    float distanceY = playerCollision.center.y - closestY;
    float distanceSquared = distanceX * distanceX + distanceY * distanceY;
    
    return distanceSquared <= playerCollision.radius * playerCollision.radius;
}
