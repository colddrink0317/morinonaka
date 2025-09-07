#define _CRT_SECURE_NO_WARNINGS
/*=======================================================================


      [boss_bullet.cpp]


                                                      Author : Marin
                                                      Date   : 2025/07/27
========================================================================*/
#include "boss_bullet.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "direct3d.h"
#include "texture.h"
#include "sprite.h"
#include "collision.h"
#include "camera.h"

struct BossBullet
{
    XMFLOAT2 position;
    XMFLOAT2 velocity;
    double lifeTime;
    bool isEnable;
    Circle collision;
};

static BossBullet g_BossBullets[BOSS_BULLET_MAX]{};
static int g_BossBulletTexId = -1;

void BossBullet_Initialize()
{
    for (BossBullet& b : g_BossBullets) {
        b.isEnable = false;
    }

    g_BossBulletTexId = Texture_Load(L"bullet.png");
}

void BossBullet_Finalize()
{
}

void BossBullet_Update(double elapsed_time)
{
    for (BossBullet& b : g_BossBullets) {
        if (!b.isEnable) continue;

        XMVECTOR position = XMLoadFloat2(&b.position);
        XMVECTOR velocity = XMLoadFloat2(&b.velocity);

        position += velocity * static_cast<float>(elapsed_time);

        XMStoreFloat2(&b.position, position);
        XMStoreFloat2(&b.velocity, velocity);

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

void BossBullet_Draw()
{
    int i = 0;
    for (BossBullet& b : g_BossBullets) {
        i++;

        if (!b.isEnable) continue;

        // 計算屏幕坐標
        XMFLOAT2 camera_offset = Camera_GetWorldOffset();
        float screen_x = b.position.x - camera_offset.x;
        float screen_y = b.position.y - camera_offset.y;

        // 縮小BOSS子彈尺寸，並依速度方向旋轉
        // 素材原生朝向「右上」(45°)，需補償 +45° 才能與射擊方向對齊
        float angle = atan2f(b.velocity.y, b.velocity.x) + XM_PIDIV4;
        // 使用 Boss 原本的切割區塊（0,0,16,16）
        Sprite_Draw(g_BossBulletTexId, screen_x, screen_y,
            20.0f, 20.0f, 0, 0, 16, 16, angle);

#if defined(DEBUG) || defined(_DEBUG)
        Collision_DebugDraw(BossBullet_GetCollision(i-1), camera_offset);
#endif
    }
}

void BossBullet_Create(const DirectX::XMFLOAT2& position, float direction_x, float direction_y)
{
    for (BossBullet& b : g_BossBullets) {
        if (b.isEnable) continue;

        b.isEnable = true;
        b.lifeTime = 0.0;
        b.position = position;
        b.velocity = { direction_x * 800.0f, direction_y * 800.0f };
        // 調整碰撞半徑配合縮小後的視覺尺寸
        // 碰撞圓心以精靈中心為基準，避免與繪製中心不一致造成偏移
        b.collision = { {0.0f, 0.0f}, 10.0f };
        break;
    }
}

bool BossBullet_IsEnable(int index)
{
    if (index < 0 || index >= BOSS_BULLET_MAX) return false;
    return g_BossBullets[index].isEnable;
}

Circle BossBullet_GetCollision(int index)
{
    if (index < 0 || index >= BOSS_BULLET_MAX) return { {0.0f, 0.0f}, 0.0f };
    
    float cx = g_BossBullets[index].collision.center.x + g_BossBullets[index].position.x;
    float cy = g_BossBullets[index].collision.center.y + g_BossBullets[index].position.y;

    return { {cx, cy}, g_BossBullets[index].collision.radius };
}

void BossBullet_Destroy(int index)
{
    if (index < 0 || index >= BOSS_BULLET_MAX) return;
    g_BossBullets[index].isEnable = false;
}
