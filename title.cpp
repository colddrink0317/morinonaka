/*=======================================================================


      [title.cpp]


                                                       Author : Marin
                                                       Date   : 2025/07/11
========================================================================*/
#include "title.h"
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

// 
static int g_FontTexId = -1;
static MenuOption g_CurrentMenuOption = MENU_GAME_START;
static bool g_GameExitRequested = false;

// 
static const char* g_MenuTexts[MENU_MAX] = {
    "GAME START",
    "QUIT GAME"
};

// 
static const float MENU_SPACING = 80.0f;
static const float FONT_WIDTH = 32.0f;
static const float FONT_HEIGHT = 32.0f;

// 
float GetTextWidth(const char* text)
{
    if (!text) return 0.0f;
    
    int length = 0;
    while (text[length]) length++;
    
    return length * FONT_WIDTH * 0.75f;
}

// 
void DrawText(const char* text, float x, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text || g_FontTexId == -1) return;

    // 
    DirectX::XMFLOAT4 color = { r, g, b, 1.0f };

    float currentX = x;
    while (*text) {
        char c = *text;
        if (c >= ' ' && c <= '~') {
            int index = c - ' ';
            int tex_x = (index % 16) * 32;
            int tex_y = (index / 16) * 32;
            
            // 
            Sprite_Draw(g_FontTexId, currentX, y, FONT_WIDTH, FONT_HEIGHT, 
                       tex_x, tex_y, 32, 32, color);
        }
        currentX += FONT_WIDTH * 0.75f; // 
        text++;
    }
}

// 
void DrawTextCentered(const char* text, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text) return;
    
    float textWidth = GetTextWidth(text);
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float x = (screenWidth - textWidth) * 0.5f;
    
    DrawText(text, x, y, r, g, b);
}

void Title_Initialize()
{
    g_FontTexId = Texture_Load(L"consolab_ascii_512.png");
    g_CurrentMenuOption = MENU_GAME_START;
    g_GameExitRequested = false;
    // 重置淡入淡出狀態，確保標題場景正確顯示
    Fade_Start(1.0, false);
}

void Title_Finalize()
{
    // 
}

void Title_Update(double elapsed_time)
{
    (void)elapsed_time; // Suppress unused parameter warning
    // 鍵盤選單操作
    if (KeyLogger_IsTrigger(KK_UP) || KeyLogger_IsTrigger(KK_W)) {
        g_CurrentMenuOption = (MenuOption)((g_CurrentMenuOption - 1 + MENU_MAX) % MENU_MAX);
    }
    
    if (KeyLogger_IsTrigger(KK_DOWN) || KeyLogger_IsTrigger(KK_S)) {
        g_CurrentMenuOption = (MenuOption)((g_CurrentMenuOption + 1) % MENU_MAX);
    }
    
    // 鍵盤確定
    if (KeyLogger_IsTrigger(KK_ENTER) || KeyLogger_IsTrigger(KK_SPACE)) {
        switch (g_CurrentMenuOption) {
        case MENU_GAME_START:
            Fade_Start(1.0, true);
            break;
        case MENU_QUIT_GAME:
            g_GameExitRequested = true;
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

        float totalMenuHeight = (MENU_MAX - 1) * MENU_SPACING + FONT_HEIGHT;
        float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;

        for (int i = 0; i < MENU_MAX; ++i) {
            float y = menuStartY + i * MENU_SPACING;
            float textWidth = GetTextWidth(g_MenuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float x0 = textX - 10.0f;
            float y0 = y;
            float x1 = textX + textWidth + 10.0f;
            float y1 = y + FONT_HEIGHT;

            if (ms.x >= x0 && ms.x <= x1 && ms.y >= y0 && ms.y <= y1) {
                g_CurrentMenuOption = (MenuOption)i; // 滑鼠懸停即高亮
                bool leftTrigger = ms.leftButton && !prevLeft;
                if (leftTrigger) {
                    switch (g_CurrentMenuOption) {
                    case MENU_GAME_START:
                        Fade_Start(1.0, true);
                        break;
                    case MENU_QUIT_GAME:
                        g_GameExitRequested = true;
                        break;
                    }
                }
            }
        }

        prevLeft = ms.leftButton;
    }
    
    // 
    if (Fade_GetState() == FADE_STATE_FINISHED_OUT && g_CurrentMenuOption == MENU_GAME_START) {
        Scene_Change(SCENE_GAME);
    }
}

void Title_Draw()
{
    // 
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float screenHeight = (float)Direct3D_GetBackBufferHeight();
    
    // 
    float titleY = (screenHeight * 0.25f); // 
    DrawTextCentered("Mori no naka", titleY, 0.0f, 0.0f, 0.8f); // 
    
    // 
    float totalMenuHeight = (MENU_MAX - 1) * MENU_SPACING + FONT_HEIGHT;
    float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;
    
    // 
    for (int i = 0; i < MENU_MAX; i++) {
        float y = menuStartY + i * MENU_SPACING;
        
        // 
        if (i == g_CurrentMenuOption) {
            // 
            float textWidth = GetTextWidth(g_MenuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float arrowSpacing = 50.0f;
            
            // 
            DrawText(">", textX - arrowSpacing, y, 0.8f, 0.0f, 0.0f); // 
            // 
            DrawTextCentered(g_MenuTexts[i], y, 0.8f, 0.0f, 0.0f); // 
            // 
            DrawText("<", textX + textWidth + arrowSpacing - GetTextWidth("<"), y, 0.8f, 0.0f, 0.0f); // 
        } else {
            // 
            DrawTextCentered(g_MenuTexts[i], y, 0.2f, 0.2f, 0.2f); // 
        }
    }
    
    // 
    DrawTextCentered("Use UP/DOWN or W/S to select", screenHeight - 100.0f, 0.4f, 0.4f, 0.4f);
    DrawTextCentered("Press ENTER or SPACE to confirm", screenHeight - 70.0f, 0.4f, 0.4f, 0.4f);
}

bool Title_IsGameExitRequested()
{
    return g_GameExitRequested;
}