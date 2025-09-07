/*=======================================================================


      [pause.cpp]


                                                       Author : Marin
                                                       Date   : 2025/01/20
========================================================================*/
#include "pause.h"
#include "texture.h"
#include "sprite.h"
#include "key_logger.h"
#include "scene.h"
#include "direct3d.h"
#include "mouse.h"
#include <DirectXMath.h>
#include <stdio.h>

using namespace DirectX;

// 
static int g_FontTexId = -1;
static PauseMenuOption g_CurrentMenuOption = PAUSE_MENU_RESUME;
static bool g_ResumeRequested = false;
static bool g_BackToTitleRequested = false;
static bool g_QuitGameRequested = false;

// 
static const char* g_PauseMenuTexts[PAUSE_MENU_MAX] = {
    "RESUME",
    "BACK TO TITLE",
    "QUIT GAME"
};

// 
static const float MENU_SPACING = 80.0f;
static const float FONT_WIDTH = 32.0f;
static const float FONT_HEIGHT = 32.0f;

// 
float GetPauseTextWidth(const char* text)
{
    if (!text) return 0.0f;
    
    int length = 0;
    while (text[length]) length++;
    
    return length * FONT_WIDTH * 0.75f;
}

// 
void DrawPauseText(const char* text, float x, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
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
void DrawPauseTextCentered(const char* text, float y, float r = 1.0f, float g = 1.0f, float b = 1.0f)
{
    if (!text) return;
    
    float textWidth = GetPauseTextWidth(text);
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float x = (screenWidth - textWidth) * 0.5f;
    
    DrawPauseText(text, x, y, r, g, b);
}

void Pause_Initialize()
{
    g_FontTexId = Texture_Load(L"consolab_ascii_512.png");
    g_CurrentMenuOption = PAUSE_MENU_RESUME;
    g_ResumeRequested = false;
    g_BackToTitleRequested = false;
    g_QuitGameRequested = false;
}

void Pause_Finalize()
{
    // 
}

void Pause_Update(double elapsed_time)
{
    (void)elapsed_time; // Suppress unused parameter warning
    // 鍵盤選單操作
    if (KeyLogger_IsTrigger(KK_UP) || KeyLogger_IsTrigger(KK_W)) {
        g_CurrentMenuOption = (PauseMenuOption)((g_CurrentMenuOption - 1 + PAUSE_MENU_MAX) % PAUSE_MENU_MAX);
    }
    
    if (KeyLogger_IsTrigger(KK_DOWN) || KeyLogger_IsTrigger(KK_S)) {
        g_CurrentMenuOption = (PauseMenuOption)((g_CurrentMenuOption + 1) % PAUSE_MENU_MAX);
    }
    
    // 鍵盤確定
    if (KeyLogger_IsTrigger(KK_ENTER) || KeyLogger_IsTrigger(KK_SPACE)) {
        switch (g_CurrentMenuOption) {
        case PAUSE_MENU_RESUME:
            g_ResumeRequested = true;
            break;
        case PAUSE_MENU_BACK_TO_TITLE:
            g_BackToTitleRequested = true;
            break;
        case PAUSE_MENU_QUIT_GAME:
            g_QuitGameRequested = true;
            break;
        }
    }
    
    // ESC
    if (KeyLogger_IsTrigger(KK_ESCAPE)) {
        g_ResumeRequested = true;
    }

    // 滑鼠移動/點擊選單
    {
        static bool prevLeft = false;
        Mouse_State ms{};
        Mouse_GetState(&ms);

        float screenWidth = (float)Direct3D_GetBackBufferWidth();
        float screenHeight = (float)Direct3D_GetBackBufferHeight();

        float totalMenuHeight = (PAUSE_MENU_MAX - 1) * MENU_SPACING + FONT_HEIGHT;
        float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;

        for (int i = 0; i < PAUSE_MENU_MAX; ++i) {
            float y = menuStartY + i * MENU_SPACING;
            float textWidth = GetPauseTextWidth(g_PauseMenuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float x0 = textX - 10.0f;
            float y0 = y;
            float x1 = textX + textWidth + 10.0f;
            float y1 = y + FONT_HEIGHT;

            if (ms.x >= x0 && ms.x <= x1 && ms.y >= y0 && ms.y <= y1) {
                g_CurrentMenuOption = (PauseMenuOption)i; // 滑鼠懸停即高亮
                bool leftTrigger = ms.leftButton && !prevLeft;
                if (leftTrigger) {
                    switch (g_CurrentMenuOption) {
                    case PAUSE_MENU_RESUME:
                        g_ResumeRequested = true;
                        break;
                    case PAUSE_MENU_BACK_TO_TITLE:
                        g_BackToTitleRequested = true;
                        break;
                    case PAUSE_MENU_QUIT_GAME:
                        g_QuitGameRequested = true;
                        break;
                    }
                }
            }
        }

        prevLeft = ms.leftButton;
    }
}

void Pause_Draw()
{
    // 
    float screenWidth = (float)Direct3D_GetBackBufferWidth();
    float screenHeight = (float)Direct3D_GetBackBufferHeight();
    
    // 
    DirectX::XMFLOAT4 overlayColor = { 0.0f, 0.0f, 0.0f, 0.6f };
    // 
    int whiteTexId = Texture_Load(L"white.png");
    if (whiteTexId != -1) {
        Sprite_Draw(whiteTexId, 0.0f, 0.0f, screenWidth, screenHeight, overlayColor);
    }
    
    // 
    float titleY = (screenHeight * 0.3f);
    DrawPauseTextCentered("PAUSED", titleY, 1.0f, 1.0f, 1.0f); // 
    
    // 
    float totalMenuHeight = (PAUSE_MENU_MAX - 1) * MENU_SPACING + FONT_HEIGHT;
    float menuStartY = (screenHeight - totalMenuHeight) * 0.5f;
    
    // 
    for (int i = 0; i < PAUSE_MENU_MAX; i++) {
        float y = menuStartY + i * MENU_SPACING;
        
        // 
        if (i == g_CurrentMenuOption) {
            // 
            float textWidth = GetPauseTextWidth(g_PauseMenuTexts[i]);
            float textX = (screenWidth - textWidth) * 0.5f;
            float arrowSpacing = 50.0f;
            
            // 
            DrawPauseText(">", textX - arrowSpacing, y, 1.0f, 1.0f, 0.0f); // 
            // 
            DrawPauseTextCentered(g_PauseMenuTexts[i], y, 1.0f, 1.0f, 0.0f); // 
            // 
            DrawPauseText("<", textX + textWidth + arrowSpacing - GetPauseTextWidth("<"), y, 1.0f, 1.0f, 0.0f); // 
        } else {
            // 
            DrawPauseTextCentered(g_PauseMenuTexts[i], y, 0.8f, 0.8f, 0.8f); // 
        }
    }
    
    // 
    DrawPauseTextCentered("Use UP/DOWN or W/S to select", screenHeight - 100.0f, 0.6f, 0.6f, 0.6f);
    DrawPauseTextCentered("Press ENTER/SPACE to confirm or ESC to resume", screenHeight - 70.0f, 0.6f, 0.6f, 0.6f);
}

bool Pause_IsResumeRequested()
{
    return g_ResumeRequested;
}

bool Pause_IsBackToTitleRequested()
{
    return g_BackToTitleRequested;
}

bool Pause_IsQuitGameRequested()
{
    return g_QuitGameRequested;
}

void Pause_Reset()
{
    g_CurrentMenuOption = PAUSE_MENU_RESUME;
    g_ResumeRequested = false;
    g_BackToTitleRequested = false;
    g_QuitGameRequested = false;
}