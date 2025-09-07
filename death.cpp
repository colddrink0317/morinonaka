#define _CRT_SECURE_NO_WARNINGS
/*=======================================================================


      [death.cpp]


                                                       Author : Marin
                                                       Date   : 2025/01/27
========================================================================*/
#include "death.h"
#include "texture.h"
#include "sprite.h"
#include "key_logger.h"
#include "fade.h"
#include "scene.h"
#include "direct3d.h"
#include "mouse.h"
#include <DirectXMath.h>
#include <stdio.h>

using namespace DirectX;

// 字體紋理ID
static int g_FontTexId = -1;
// 當前選中的選單選項
static DeathMenuOption g_CurrentMenuOption = DEATH_MENU_RETRY;
// 請求狀態
static bool g_RetryRequested = false;
static bool g_BackToTitleRequested = false;

// 選單文字
static const char* g_MenuTexts[DEATH_MENU_MAX] = {
    "RETRY",
    "BACK TO TITLE"
};

// 選單間距和字體大小
static const float MENU_SPACING = 80.0f;
static const float FONT_WIDTH = 32.0f;
static const float FONT_HEIGHT = 32.0f;

// 計算文字寬度
float Death_GetTextWidth(const char* text)
{
    if (!text) return 0.0f;
    
    int length = 0;
    while (text[length]) length++;
    
    return length * FONT_WIDTH * 0.75f;
}

// 繪製文字
void Death_DrawText(const char* text, float x, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text || g_FontTexId == -1) return;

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
            Sprite_Draw(g_FontTexId, currentX, y, FONT_WIDTH, FONT_HEIGHT, 
                       tex_x, tex_y, 32, 32, color);
        }
        currentX += FONT_WIDTH * 0.75f; // 字符間距
        text++;
    }
}

// 繪製置中文字
void Death_DrawTextCentered(const char* text, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text) return;
    
    float textWidth = Death_GetTextWidth(text);
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float x = (screenWidth - textWidth) * 0.5f;
    
    Death_DrawText(text, x, y, r, g, b);
}

void Death_Initialize()
{
    g_FontTexId = Texture_Load(L"consolab_ascii_512.png");
    g_CurrentMenuOption = DEATH_MENU_RETRY;
    g_RetryRequested = false;
    g_BackToTitleRequested = false;
}

void Death_Finalize()
{
    // 清理資源
}

void Death_Update(double elapsed_time)
{
    (void)elapsed_time; // 抑制未使用參數警告
    
    // 鍵盤選單操作
    if (KeyLogger_IsTrigger(KK_UP) || KeyLogger_IsTrigger(KK_W)) {
        g_CurrentMenuOption = (DeathMenuOption)((g_CurrentMenuOption - 1 + DEATH_MENU_MAX) % DEATH_MENU_MAX);
    }
    
    if (KeyLogger_IsTrigger(KK_DOWN) || KeyLogger_IsTrigger(KK_S)) {
        g_CurrentMenuOption = (DeathMenuOption)((g_CurrentMenuOption + 1) % DEATH_MENU_MAX);
    }
    
    // 鍵盤確定
    if (KeyLogger_IsTrigger(KK_ENTER) || KeyLogger_IsTrigger(KK_SPACE)) {
        switch (g_CurrentMenuOption) {
        case DEATH_MENU_RETRY:
            g_RetryRequested = true;
            Fade_Start(1.0, true);
            break;
        case DEATH_MENU_BACK_TO_TITLE:
            g_BackToTitleRequested = true;
            Fade_Start(1.0, true);
            break;
        }
    }

    // 滑鼠移動/點擊選單
    {
        static bool prevLeft = false;
        Mouse_State ms{};
        Mouse_GetState(&ms);

        float screenWidth = (float)Direct3D_GetBackBufferWidth();
        float screenHeight = (float)Direct3D_GetBackBufferHeight();

        float totalMenuHeight = (DEATH_MENU_MAX - 1) * MENU_SPACING + FONT_HEIGHT;
        float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;

        for (int i = 0; i < DEATH_MENU_MAX; ++i) {
            float y = menuStartY + i * MENU_SPACING;
            float textWidth = Death_GetTextWidth(g_MenuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float x0 = textX - 10.0f;
            float y0 = y;
            float x1 = textX + textWidth + 10.0f;
            float y1 = y + FONT_HEIGHT;

            if (ms.x >= x0 && ms.x <= x1 && ms.y >= y0 && ms.y <= y1) {
                g_CurrentMenuOption = (DeathMenuOption)i; // 滑鼠懸停即高亮
                bool leftTrigger = ms.leftButton && !prevLeft;
                if (leftTrigger) {
                    switch (g_CurrentMenuOption) {
                    case DEATH_MENU_RETRY:
                        g_RetryRequested = true;
                        Fade_Start(1.0, true);
                        break;
                    case DEATH_MENU_BACK_TO_TITLE:
                        g_BackToTitleRequested = true;
                        Fade_Start(1.0, true);
                        break;
                    }
                }
            }
        }

        prevLeft = ms.leftButton;
    }
    
    // 淡出完成後切換場景
    if (Fade_GetState() == FADE_STATE_FINISHED_OUT) {
        if (g_RetryRequested) {
            // 重置死亡場景狀態
            Death_Reset();
            Scene_Change(SCENE_GAME);
            // 重置淡入淡出狀態，確保遊戲場景能正確初始化
            Fade_Start(1.0, false);
        } else if (g_BackToTitleRequested) {
            // 重置死亡場景狀態
            Death_Reset();
            Scene_Change(SCENE_TITLE);
            // 重置淡入淡出狀態，確保標題場景能正確初始化
            Fade_Start(1.0, false);
        }
    }
}

void Death_Draw()
{
    // 獲取螢幕尺寸
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float screenHeight = (float)Direct3D_GetBackBufferHeight();
    
    // 繪製死亡標題
    float titleY = (screenHeight * 0.25f); // 標題位置
    Death_DrawTextCentered("YOU DIE", titleY, 1.0f, 0.0f, 0.0f); // 紅色死亡文字
    
    // 計算選單位置
    float totalMenuHeight = (DEATH_MENU_MAX - 1) * MENU_SPACING + FONT_HEIGHT;
    float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;
    
    // 繪製選單選項
    for (int i = 0; i < DEATH_MENU_MAX; i++) {
        float y = menuStartY + i * MENU_SPACING;
        
        // 檢查是否為當前選中選項
        if (i == g_CurrentMenuOption) {
            // 繪製選中指示器
            float textWidth = Death_GetTextWidth(g_MenuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float arrowSpacing = 50.0f;
            
            // 左箭頭
            Death_DrawText(">", textX - arrowSpacing, y, 0.8f, 0.0f, 0.0f); // 紅色
            // 選單文字
            Death_DrawTextCentered(g_MenuTexts[i], y, 0.8f, 0.0f, 0.0f); // 紅色
            // 右箭頭
            Death_DrawText("<", textX + textWidth + arrowSpacing - Death_GetTextWidth("<"), y, 0.8f, 0.0f, 0.0f); // 紅色
        } else {
            // 未選中選項
            Death_DrawTextCentered(g_MenuTexts[i], y, 0.2f, 0.2f, 0.2f); // 灰色
        }
    }
    
    // 繪製操作提示
    Death_DrawTextCentered("Use UP/DOWN or W/S to select", screenHeight - 100.0f, 0.4f, 0.4f, 0.4f);
    Death_DrawTextCentered("Press ENTER or SPACE to confirm", screenHeight - 70.0f, 0.4f, 0.4f, 0.4f);
}

bool Death_IsRetryRequested()
{
    return g_RetryRequested;
}

bool Death_IsBackToTitleRequested()
{
    return g_BackToTitleRequested;
}

void Death_Reset()
{
    g_RetryRequested = false;
    g_BackToTitleRequested = false;
}
