#define _CRT_SECURE_NO_WARNINGS
/*=======================================================================


      [camera.cpp]


                                                      Author : Marin
                                                      Date   : 2025/08/01
========================================================================*/

#include "camera.h"
#include <DirectXMath.h>
using namespace DirectX;
#include <stdio.h>
#include <windows.h>

// 
static XMFLOAT2 g_CameraPosition{ 0.0f, 0.0f };
static XMFLOAT2 g_TargetPosition{ 0.0f, 0.0f };
static constexpr float CAMERA_SMOOTH_SPEED = 5.0f; // 

// 
static constexpr float SCREEN_WIDTH = 1600.0f;  // 25 * 64
static constexpr float SCREEN_HEIGHT = 960.0f;  // 15 * 64
static constexpr float MAP_WIDTH = 2240.0f;     // 35 * 64 ()
static constexpr float MAP_HEIGHT = 1088.0f;    // 17 * 64 (17) - 增加一行地板後的高度

// 
static constexpr float TARGET_SCREEN_X = SCREEN_WIDTH * 0.5f;   // 
static constexpr float TARGET_SCREEN_Y = SCREEN_HEIGHT * 0.7f;  // 70%

void Camera_Initialize()
{
    // 
    //  Camera_SetTarget() 
    g_TargetPosition = { 0.0f, 0.0f };
    g_CameraPosition = { 0.0f, 0.0f };
}

void Camera_Finalize()
{
}

void Camera_Update(double elapsed_time)
{
    // 只跟隨水平移動，垂直位置保持固定
    XMFLOAT2 target_camera_pos;
    target_camera_pos.x = g_TargetPosition.x - SCREEN_WIDTH * 0.5f;  // 跟隨玩家水平位置
    
    target_camera_pos.y = g_CameraPosition.y; // 保持當前垂直位置，不跟隨玩家跳躍
    
    // 水平邊界限制
    if (target_camera_pos.x < 0.0f) target_camera_pos.x = 0.0f;
    if (target_camera_pos.x > MAP_WIDTH - SCREEN_WIDTH) target_camera_pos.x = MAP_WIDTH - SCREEN_WIDTH;
    
    // 垂直邊界限制（只在初始化時應用）
    if (target_camera_pos.y < 0.0f) target_camera_pos.y = 0.0f;
    if (target_camera_pos.y > MAP_HEIGHT - SCREEN_HEIGHT) target_camera_pos.y = MAP_HEIGHT - SCREEN_HEIGHT;
    
    // 只對水平位置進行平滑移動
    XMFLOAT2 current_pos = g_CameraPosition;
    XMFLOAT2 new_pos;
    new_pos.x = current_pos.x + (target_camera_pos.x - current_pos.x) * CAMERA_SMOOTH_SPEED * (float)elapsed_time;
    new_pos.y = target_camera_pos.y; // 垂直位置直接使用目標位置（不變）
    
    g_CameraPosition = new_pos;
    
    // 調試信息 - 每2秒顯示一次攝影機位置
    static double debugTimer = 0.0;
    debugTimer += elapsed_time;
    if (debugTimer >= 2.0) {
        char debugMsg[256];
        sprintf(debugMsg, "Camera Debug - Target: (%.1f, %.1f), Camera: (%.1f, %.1f)\n", 
               g_TargetPosition.x, g_TargetPosition.y, g_CameraPosition.x, g_CameraPosition.y);
        OutputDebugStringA(debugMsg);
        debugTimer = 0.0;
    }
}

void Camera_SetTarget(const XMFLOAT2& target_pos)
{
    g_TargetPosition = target_pos;
    
    // 首次設定攝影機位置
    if (g_CameraPosition.x == 0.0f && g_CameraPosition.y == 0.0f) {
        // 水平位置跟隨玩家
        g_CameraPosition.x = g_TargetPosition.x - SCREEN_WIDTH * 0.5f;  // 玩家在螢幕中央
        // 垂直位置設為固定值，讓玩家在螢幕下方2/3處
        g_CameraPosition.y = g_TargetPosition.y - SCREEN_HEIGHT * 0.67f; // 玩家在螢幕67%高度處
        
        // 邊界限制
        if (g_CameraPosition.x < 0.0f) g_CameraPosition.x = 0.0f;
        if (g_CameraPosition.y < 0.0f) g_CameraPosition.y = 0.0f;
        if (g_CameraPosition.x > MAP_WIDTH - SCREEN_WIDTH) g_CameraPosition.x = MAP_WIDTH - SCREEN_WIDTH;
        if (g_CameraPosition.y > MAP_HEIGHT - SCREEN_HEIGHT) g_CameraPosition.y = MAP_HEIGHT - SCREEN_HEIGHT;
        
        // 調試輸出：初始設定完成
        char debugMsg[256];
        sprintf(debugMsg, "Camera_SetTarget: Initial setup - Camera Y: %.1f, Target Y: %.1f\n", g_CameraPosition.y, g_TargetPosition.y);
        OutputDebugStringA(debugMsg);
    }
}

XMFLOAT2 Camera_GetWorldOffset()
{
    return g_CameraPosition;
}