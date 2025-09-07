#define _CRT_SECURE_NO_WARNINGS
/*=======================================================================


      [map.cpp]


                                                      Author : Marin
                                                      Date   : 2025/07/16
========================================================================*/
#include "map.h"
#include "texture.h"
#include "sprite.h"
#include "camera.h"
#include <DirectXMath.h>
using namespace DirectX;
#include <stdio.h>
#include <algorithm>

static const constexpr unsigned int MAPCHIP_WIDTH = 64;
static const constexpr unsigned int MAPCHIP_HEIGHT = 64;
static constexpr unsigned int MAP_H_COUNT = 35;  // 35
static constexpr unsigned int MAP_V_COUNT = 17;  // 增加一行地板，墊高100像素
static constexpr unsigned int MAP_SCREEN_H_COUNT = 35;
static constexpr unsigned int MAP_SCREEN_V_COUNT = 16;
static int g_Map[] = {
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
};

//static int g_ScreenMap[] = {};

static int g_MapChipTexId = -1;
static int g_FloorTexId = -1;  // 新的地板紋理ID

static XMFLOAT2 g_WorldOffset{ 0.0f,0.0f };

static void mapChipDraw(int mapChipId, float screen_x, float screen_y, const XMFLOAT2& local_offset);

void Map_Initialize()
{
    g_MapChipTexId = Texture_Load(L"kokosozai.png");
    g_FloorTexId = Texture_Load(L"MudTileset.png");  // 載入新的地板紋理
}

void Map_Finalize()
{
}

void Map_Update(double elapsed_time)
{
    (void)elapsed_time; // Suppress unused parameter warning
}

void Map_Draw()
{
    XMFLOAT2 camera_offset = Camera_GetWorldOffset();
    
    // 
    for (int y = 0; y < MAP_V_COUNT; y++) {
        for (int x = 0; x < MAP_H_COUNT; x++) {
            const int index = y * MAP_H_COUNT + x;
            
            if (g_Map[index] == 0) continue;
            
            // 
            float world_x = (float)(x * (int)MAPCHIP_WIDTH);
            float world_y = (float)(y * (int)MAPCHIP_HEIGHT);
            
            // 
            float screen_x = world_x - camera_offset.x;
            float screen_y = world_y - camera_offset.y;
            
            // 
            if (screen_x >= -(float)MAPCHIP_WIDTH && screen_x <= 1600.0f + (float)MAPCHIP_WIDTH &&
                screen_y >= -(float)MAPCHIP_HEIGHT && screen_y <= 960.0f + (float)MAPCHIP_HEIGHT) {
                
                mapChipDraw(g_Map[index], screen_x, screen_y, { 0.0f, 0.0f });
            }
        }
    }
}

void Map_SetWorldOffset(const XMFLOAT2& world_offset)
{
    g_WorldOffset = world_offset;
}

bool Map_HitJudgementBoxVSMap(const Box& collision, float* out_floor_top_y, float* out_wall_side_x, bool* out_is_wall_left)
{
    // 
    bool is_hit_ground = false;
    bool is_hit_wall = false;
    float floor_top_y = FLT_MAX;
    float wall_side_x = 0.0f;
    bool is_wall_left = false;

    // 
    float player_left = collision.center.x - collision.half_width;
    float player_right = collision.center.x + collision.half_width;
    float player_top = collision.center.y - collision.half_height;
    float player_bottom = collision.center.y + collision.half_height;

    // 
    int left_tile_x = Map_GetWorldToMapX(player_left);
    int right_tile_x = Map_GetWorldToMapX(player_right);
    int top_tile_y = Map_GetWorldToMapY(player_top);
    int bottom_tile_y = Map_GetWorldToMapY(player_bottom);

    // 
    left_tile_x = std::max(0, std::min(left_tile_x, (int)MAP_H_COUNT - 1));
    right_tile_x = std::max(0, std::min(right_tile_x, (int)MAP_H_COUNT - 1));
    top_tile_y = std::max(0, std::min(top_tile_y, (int)MAP_V_COUNT - 1));
    bottom_tile_y = std::max(0, std::min(bottom_tile_y, (int)MAP_V_COUNT - 1));



    // 1. 
    // 
    for (int x = left_tile_x; x <= right_tile_x; x++) {
        // 
        for (int y = bottom_tile_y; y <= bottom_tile_y + 1; y++) {
            // 
            if (y >= MAP_V_COUNT) continue;
            
            if (Map_GetMapChip(x, y) == 1) {  // 
                float tile_top_y = (float)(y * MAPCHIP_HEIGHT);
                
                // 
                if (player_bottom > tile_top_y) {
                    is_hit_ground = true;
                    // 
                    if (floor_top_y > tile_top_y) {
                        floor_top_y = tile_top_y;
                    }
                }
            }
        }
    }

    // 2. 
    // 
    if (left_tile_x == right_tile_x && (Map_GetMapChip(left_tile_x, top_tile_y) == 2 || Map_GetMapChip(left_tile_x, top_tile_y) == 4)) {
        // 
        if (left_tile_x == 0) {
            // 
            is_hit_wall = true;
            wall_side_x = (float)((left_tile_x + 1) * MAPCHIP_WIDTH); // 64.0
            is_wall_left = true; // 
        } else if (left_tile_x == MAP_H_COUNT - 1) {
            // 
            is_hit_wall = true;
            wall_side_x = (float)(left_tile_x * MAPCHIP_WIDTH); // 2176.0
            is_wall_left = false; // 
        } else {
            // 
            float tile_center_x = (float)(left_tile_x * MAPCHIP_WIDTH) + (float)MAPCHIP_WIDTH * 0.5f;
            if (collision.center.x < tile_center_x) {
                // 
                is_hit_wall = true;
                wall_side_x = (float)((left_tile_x + 1) * MAPCHIP_WIDTH);
                is_wall_left = true;
            } else {
                // 
                is_hit_wall = true;
                wall_side_x = (float)(left_tile_x * MAPCHIP_WIDTH);
                is_wall_left = false;
            }
        }
    }
    // 
    else if (left_tile_x != right_tile_x && 
             (Map_GetMapChip(left_tile_x, top_tile_y) == 2 || Map_GetMapChip(left_tile_x, top_tile_y) == 4) && 
             (Map_GetMapChip(right_tile_x, top_tile_y) == 2 || Map_GetMapChip(right_tile_x, top_tile_y) == 4)) {
        
        // 
        float left_tile_center = (float)(left_tile_x * MAPCHIP_WIDTH) + (float)MAPCHIP_WIDTH * 0.5f;
        float right_tile_center = (float)(right_tile_x * MAPCHIP_WIDTH) + (float)MAPCHIP_WIDTH * 0.5f;
        float mid_point = (left_tile_center + right_tile_center) * 0.5f;
        
        if (collision.center.x < mid_point) {
            // 
            is_hit_wall = true;
            wall_side_x = (float)((left_tile_x + 1) * MAPCHIP_WIDTH);
            is_wall_left = true;
        } else {
            // 
            is_hit_wall = true;
            wall_side_x = (float)(right_tile_x * MAPCHIP_WIDTH);
            is_wall_left = false;
        }
    }
    // 
    else {
        // 
        for (int y = top_tile_y; y <= bottom_tile_y; y++) {
            int tile_value = Map_GetMapChip(left_tile_x, y);
            if (tile_value == 2 || tile_value == 4) {  // 
                is_hit_wall = true;
                // 
                wall_side_x = (float)((left_tile_x + 1) * MAPCHIP_WIDTH);
                is_wall_left = true;
                break;
            }
        }

        // 
        if (!is_hit_wall) {
            for (int y = top_tile_y; y <= bottom_tile_y; y++) {
                int tile_value = Map_GetMapChip(right_tile_x, y);
                if (tile_value == 2 || tile_value == 4) {  // 
                                    is_hit_wall = true;
                // 
                wall_side_x = (float)(right_tile_x * MAPCHIP_WIDTH);
                is_wall_left = false;
                break;
                }
            }
        }
    }

    // 3. 
    // 
    // YX
    // 

    // 4. 
    if (out_floor_top_y) {
        if (is_hit_ground) {
            *out_floor_top_y = floor_top_y;
        } else {
            *out_floor_top_y = FLT_MAX;
        }
    }
    if (out_wall_side_x) {
        if (is_hit_wall) {
            *out_wall_side_x = wall_side_x;
        } else {
            *out_wall_side_x = 0.0f;
        }
    }
    if (out_is_wall_left) {
        if (is_hit_wall) {
            *out_is_wall_left = is_wall_left;
        } else {
            *out_is_wall_left = false;
        }
    }



    return is_hit_ground || is_hit_wall;
}


int Map_GetWorldToMapX(float x)
{ 
    // 
    if (x < -1000000.0f || x > 1000000.0f) {
        return 0; // 
    }
    
    int tile_x = (int)(x / (float)MAPCHIP_WIDTH);
    // 
    if (tile_x < 0) tile_x = 0;
    if (tile_x >= MAP_H_COUNT) tile_x = MAP_H_COUNT - 1;
    return tile_x;
}

int Map_GetWorldToMapY(float y)
{
    // 
    if (y < -1000000.0f || y > 1000000.0f) {
        return 0; // 
    }
    
    int tile_y = (int)(y / (float)MAPCHIP_HEIGHT);
    // 
    if (tile_y < 0) tile_y = 0;
    if (tile_y >= MAP_V_COUNT) tile_y = MAP_V_COUNT - 1;
    return tile_y;
}

int Map_GetMapChip(int mx, int my)
{
    // 0
    if (mx < 0 || mx >= MAP_H_COUNT || my < 0 || my >= MAP_V_COUNT) {
        return 0;
    }

    return g_Map[my * MAP_H_COUNT + mx];
}

void mapChipDraw(int mapChipId, float screen_x, float screen_y, const XMFLOAT2& local_offset)
{
    (void)local_offset; // Suppress unused parameter warning
    if (mapChipId == 0) return;
    
    // 
    float px = screen_x;
    float py = screen_y;

    if (mapChipId == 1) {
        // 地板使用新的紋理，第一排左邊數來第2塊（索引為1）
        int tx = 32 * 1;  // 第一排左邊數來第2塊
        int ty = 32 * 0;  // 第一排
        
        // 使用新的地板紋理繪製
        Sprite_Draw(g_FloorTexId, px, py, MAPCHIP_WIDTH, MAPCHIP_HEIGHT, tx, ty, 32, 32);
    } else if (mapChipId == 2) {
        // 編號2：第二排左邊數來第三塊（索引為2）
        int tx = 32 * 2;  // 第二排左邊數來第三塊
        int ty = 32 * 1;  // 第二排
        
        // 使用新的地板紋理繪製
        Sprite_Draw(g_FloorTexId, px, py, MAPCHIP_WIDTH, MAPCHIP_HEIGHT, tx, ty, 32, 32);
    } else if (mapChipId == 3) {
        // 編號3：第二排左邊數來第二塊（索引為1）
        int tx = 32 * 1;  // 第二排左邊數來第二塊
        int ty = 32 * 1;  // 第二排
        
        // 使用新的地板紋理繪製
        Sprite_Draw(g_FloorTexId, px, py, MAPCHIP_WIDTH, MAPCHIP_HEIGHT, tx, ty, 32, 32);
    } else if (mapChipId == 4) {
        // 編號4：第二排左邊數來第一塊（索引為0）
        int tx = 32 * 0;  // 第二排左邊數來第一塊
        int ty = 32 * 1;  // 第二排
        
        // 使用新的地板紋理繪製
        Sprite_Draw(g_FloorTexId, px, py, MAPCHIP_WIDTH, MAPCHIP_HEIGHT, tx, ty, 32, 32);
    } else {
        // 其他圖塊使用原來的紋理
        //  5  (ty=160)
        //  2  32 * 2
        int ty = 32 * 5;
        int tx = 32 * (mapChipId - 1);  // id=2 -> tx=32, 

        // 32x3264x64
        Sprite_Draw(g_MapChipTexId, px, py, MAPCHIP_WIDTH, MAPCHIP_HEIGHT, tx, ty, 32, 32);
    }
}
