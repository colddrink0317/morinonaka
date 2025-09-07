/*=======================================================================


      wi\[bg.cpp]


                                                      Author : Marin
                                                      Date   : 2025/07/16
========================================================================*/
#include "bg.h"
#include "texture.h"
#include "sprite.h"
#include "map.h"
#include "camera.h"
#include <DirectXMath.h>
using namespace DirectX;

// 背景層紋理ID陣列
static int g_BgTexIds[BG_LAYER_COUNT] = { -1, -1, -1, -1, -1, -1, -1 };

// 地圖尺寸常數（從map.cpp獲取）
static constexpr unsigned int MAPCHIP_WIDTH = 64;
static constexpr unsigned int MAPCHIP_HEIGHT = 64;
static constexpr unsigned int MAP_H_COUNT = 35;  // 35格
static constexpr unsigned int MAP_V_COUNT = 17;  // 17格

// 計算地圖總尺寸
static constexpr float MAP_WIDTH = (float)(MAP_H_COUNT * MAPCHIP_WIDTH);   // 2240像素
static constexpr float MAP_HEIGHT = (float)(MAP_V_COUNT * MAPCHIP_HEIGHT); // 1088像素

// 螢幕尺寸
static constexpr float SCREEN_WIDTH = 1600.0f;
static constexpr float SCREEN_HEIGHT = 900.0f;

void Bg_Initialize()
{
    // 載入7層背景圖片
    g_BgTexIds[0] = Texture_Load(L"background0.png");  // 最遠景
    g_BgTexIds[1] = Texture_Load(L"background1.png");
    g_BgTexIds[2] = Texture_Load(L"background2.png");
    g_BgTexIds[3] = Texture_Load(L"background3.png");
    g_BgTexIds[4] = Texture_Load(L"background4.png");
    g_BgTexIds[5] = Texture_Load(L"background5.png");
    g_BgTexIds[6] = Texture_Load(L"background6.png");  // 最近景
}

void Bg_Finalize()
{
    // 清理紋理資源（由Texture系統統一管理）
    for (int i = 0; i < BG_LAYER_COUNT; i++) {
        g_BgTexIds[i] = -1;
    }
}

void Bg_Update(double elapsed_time)
{
    // 背景不需要更新，因為它們是靜態的
    (void)elapsed_time; // 抑制未使用參數警告
}

void Bg_Draw()
{
    // 獲取攝影機偏移量
    XMFLOAT2 camera_offset = Camera_GetWorldOffset();
    
    // 從最遠景到最近景依序繪製
    for (int layer = 0; layer < BG_LAYER_COUNT; layer++) {
        if (g_BgTexIds[layer] == -1) continue; // 跳過未載入的紋理
        
        // 計算背景的縮放比例，使其覆蓋整個地圖
        float bg_width = (float)Texture_Width(g_BgTexIds[layer]);
        float bg_height = (float)Texture_Height(g_BgTexIds[layer]);
        
        // 計算縮放比例，確保背景覆蓋整個地圖區域
        float scale_x = MAP_WIDTH / bg_width;
        float scale_y = MAP_HEIGHT / bg_height;
        
        // 使用較大的縮放比例以確保完全覆蓋
        float scale = (scale_x > scale_y) ? scale_x : scale_y;
        
        // 計算縮放後的尺寸
        float scaled_width = bg_width * scale;
        float scaled_height = bg_height * scale;
        
        // 計算背景的世界位置（地圖中心）
        float world_bg_x = MAP_WIDTH * 0.5f - scaled_width * 0.5f;
        float world_bg_y = MAP_HEIGHT * 0.5f - scaled_height * 0.5f;
        
        // 轉換為螢幕座標（跟隨攝影機移動）
        float screen_bg_x = world_bg_x - camera_offset.x;
        float screen_bg_y = world_bg_y - camera_offset.y;
        
        // 只繪製在螢幕可見區域內的背景
        if (screen_bg_x + scaled_width >= 0 && screen_bg_x <= SCREEN_WIDTH &&
            screen_bg_y + scaled_height >= 0 && screen_bg_y <= SCREEN_HEIGHT) {
            
            // 繪製背景（跟隨攝影機移動，但作為背景層）
            // 背景完全不透明，但只繪製在地圖空白區域
            Sprite_Draw(g_BgTexIds[layer], screen_bg_x, screen_bg_y, scaled_width, scaled_height);
        }
    }
}
