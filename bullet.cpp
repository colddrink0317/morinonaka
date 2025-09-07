/*=======================================================================


      e[bullet.cpp]


                                                      Author : Marin
                                                      Date   : 2025/07/01
========================================================================*/
#include "bullet.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "direct3d.h"
#include "texture.h"
#include "sprite.h"
#include "collision.h"
#include "camera.h"

struct Bullet
{
    XMFLOAT2 position;
    XMFLOAT2 velocity;
    double lifeTime;
    bool isEnable;
    Circle collision;
    
    // 曲線軌跡相關
    XMFLOAT2 targetPosition;      // 目標位置（boss位置）
    float curveAmplitude;         // 曲線振幅
    float curveFrequency;         // 曲線頻率
    float curvePhase;             // 曲線相位
    bool isCurveUp;               // 曲線方向（向上或向下）
    
    // 追蹤相關
    float trackingTime;           // 追蹤時間
    float maxTrackingTime;        // 最大追蹤時間
    bool isTracking;              // 是否正在追蹤
};


static Bullet g_Bullets[BULLET_MAX]{};
static int g_BulletTexId = -1;

void Bullet_Initialize()
{
    for (Bullet& b : g_Bullets) {
        b.isEnable = false;
    }

    g_BulletTexId = Texture_Load(L"bullet.png");
}

void Bullet_Finalize()
{
}

void Bullet_Update(double elapsed_time)
{
    for (Bullet& b : g_Bullets) {
        if(!b.isEnable) continue;

        // 更新追蹤時間
        if (b.isTracking) {
            b.trackingTime += static_cast<float>(elapsed_time);
            if (b.trackingTime >= b.maxTrackingTime) {
                b.isTracking = false;
            }
        }

        // 追蹤階段：朝向boss移動
        if (b.isTracking) {
            float dx = b.targetPosition.x - b.position.x;
            float dy = b.targetPosition.y - b.position.y;
            float distance = sqrtf(dx * dx + dy * dy);
            
            if (distance > 0.0f) {
                b.velocity.x = dx / distance * 1200.0f;
                b.velocity.y = dy / distance * 1200.0f;
            }
        }

        // 應用曲線軌跡
        float curveOffset = 0.0f;
        if (b.curveAmplitude > 0.0f) {
            b.curvePhase += static_cast<float>(elapsed_time) * b.curveFrequency;
            curveOffset = sinf(b.curvePhase) * b.curveAmplitude;
            
            // 根據曲線方向調整
            if (!b.isCurveUp) {
                curveOffset = -curveOffset;
            }
        }

        // 更新位置
        XMVECTOR position = XMLoadFloat2(&b.position);
        XMVECTOR velocity = XMLoadFloat2(&b.velocity);

        position += velocity * static_cast<float>(elapsed_time);
        
        // 應用曲線偏移
        XMFLOAT2 pos;
        XMStoreFloat2(&pos, position);
        pos.y += curveOffset * static_cast<float>(elapsed_time);
        position = XMLoadFloat2(&pos);

        XMStoreFloat2(&b.position, position);

        b.lifeTime += elapsed_time;

        if (b.lifeTime >= 5.0f) {
            b.isEnable = false;
        }

        // 邊界檢查
        if (b.position.x < -100.0f || b.position.x > 2400.0f || 
            b.position.y < -100.0f || b.position.y > 1200.0f) {
            b.isEnable = false;
        }
    }
}

void Bullet_Draw()
{
    int i = 0;
    for (Bullet& b : g_Bullets) {

        i++;

        if (!b.isEnable) continue;

        // 
        XMFLOAT2 camera_offset = Camera_GetWorldOffset();
        float screen_x = b.position.x - camera_offset.x;
        float screen_y = b.position.y - camera_offset.y;

        // 依速度方向旋轉子彈圖案
        float angle = atan2f(b.velocity.y, b.velocity.x);
        Sprite_Draw(g_BulletTexId, screen_x, screen_y,
            32.0f, 32.0f, 16*3, 16*5, 16, 16, angle);
#if defined(DEBUG) || defined(_DEBUG)
    Collision_DebugDraw(Bullet_GetCollision(i-1), camera_offset);
#endif
    }
}

void Bullet_Create(const DirectX::XMFLOAT2& position,
                   float direction_x, float direction_y,
                   int shot_count,
                   const DirectX::XMFLOAT2& inherit_velocity,
                   float inherit_lead_seconds)
{
    for (Bullet& b : g_Bullets) {

        if (b.isEnable) continue;

        b.isEnable = true;
        b.lifeTime = 0.0;
        
        // 
        float offset_x = 0.0f;
        float offset_y = 0.0f;
        
        if (shot_count % 2 == 0) {
            // 
            offset_x = -5.0f;
            offset_y = -3.0f;
        } else {
            // 
            offset_x = 5.0f;
            offset_y = 3.0f;
        }
        
        b.position = { position.x + offset_x, position.y + offset_y };
        // 固定子彈世界速度（不再疊加角色速度）
        b.velocity = { direction_x * 1600.0f,
                       direction_y * 1600.0f };
        // 生成時只沿著瞄準方向做預位移：位移量 = 玩家速度在瞄準方向上的投影 * 時間
        float inheritAlong = inherit_velocity.x * direction_x + inherit_velocity.y * direction_y; // dot
        b.position.x += direction_x * inheritAlong * inherit_lead_seconds;
        b.position.y += direction_y * inheritAlong * inherit_lead_seconds;
        // 將碰撞圓心改為精靈中心，避免與繪製基準不一致
        b.collision = { {0.0f, 0.0f}, 14.0f };
        break;
    }
}

void Bullet_CreateCurved(const DirectX::XMFLOAT2& position,
                        const DirectX::XMFLOAT2& target_position,
                        int shot_count)
{
    for (Bullet& b : g_Bullets) {
        if (b.isEnable) continue;

        b.isEnable = true;
        b.lifeTime = 0.0;
        
        // 根據曲線方向設置發射位置
        float offset_x = 0.0f;
        float offset_y = 0.0f;
        
        // 判斷曲線方向
        bool isCurveUp = (shot_count % 2 == 0);
        
        if (isCurveUp) {
            // 上曲線：從角色頭部發射
            offset_x = 0.0f;
            offset_y = -33.0f; // 角色高度的一半，向上偏移到頭部
        } else {
            // 下曲線：從角色腳部發射
            offset_x = 0.0f;
            offset_y = 33.0f; // 角色高度的一半，向下偏移到腳部
        }
        
        b.position = { position.x + offset_x, position.y + offset_y };
        b.targetPosition = target_position;
        
        // 計算初始方向（朝向boss）
        float dx = target_position.x - b.position.x;
        float dy = target_position.y - b.position.y;
        float distance = sqrtf(dx * dx + dy * dy);
        
        if (distance > 0.0f) {
            b.velocity = { dx / distance * 1200.0f, dy / distance * 1200.0f };
        } else {
            b.velocity = { 1200.0f, 0.0f };
        }
        
        // 設置曲線參數
        b.curveAmplitude = 60.0f;  // 曲線振幅（增加曲率）
        b.curveFrequency = 3.0f;   // 曲線頻率（增加頻率）
        b.curvePhase = 0.0f;
        b.isCurveUp = isCurveUp; // 與發射位置保持一致
        
        // 設置追蹤參數
        b.trackingTime = 0.0f;
        b.maxTrackingTime = 0.3f;  // 0.3秒追蹤時間
        b.isTracking = true;
        
        // 設置碰撞
        b.collision = { {0.0f, 0.0f}, 14.0f };
        break;
    }
}

bool Bullet_IsEnable(int index)
{
    return g_Bullets[index].isEnable;
}

Circle Bullet_GetCollision(int index)
{
    float cx = g_Bullets[index].collision.center.x + g_Bullets[index].position.x;
    float cy = g_Bullets[index].collision.center.y + g_Bullets[index].position.y;

    return { {cx,cy},g_Bullets[index].collision.radius };
}

void Bullet_Destroy(int index)
{
    g_Bullets[index].isEnable = false;
}
