/*=======================================================================


      G[enemy.cpp]


                                                      Author : Marin
                                                      Date   : 2025/07/02
========================================================================*/
#include "enemy.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "direct3d.h"
#include "texture.h"
#include "sprite.h"
#include "collision.h"
#include "effect.h"
#include "score.h"

struct EnemyType
{
    int texId;
    int tx, ty, tw, th;

    XMFLOAT2 velocity;
    Circle collision;
    int hp;
    unsigned int score;
};

struct Enemy
{
    int typeId;
    XMFLOAT2 position;
    XMFLOAT2 velocity;
    float offsetY;
    double lifeTime;
    int hp;
    bool isEnable;
    bool isDamage;
};


static Enemy g_Enemys[ENEMY_MAX]{};
static int g_EnemyTexId = -1;
static constexpr float ENEMY_WIDTH = 80.0f;
static constexpr float ENEMY_HIGHT = 80.0f;

static EnemyType g_EnemyTypes[]{
    {-1, 64 * 0, 64 * 0, 64, 63, {-200.0f, 0.0f},{{64.0f,64.0f},64.0f},4},
    {-1, 64 * 0, 64 * 3, 64, 63, {-400.0f, 0.0f},{{64.0f,64.0f},64.0f},2}
};

void Enemy_Initialize()
{
    for (Enemy& b : g_Enemys) {
        b.isEnable = false;
    }

    g_EnemyTypes[0].texId = Texture_Load(L"chest.png");
    g_EnemyTypes[1].texId = Texture_Load(L"chest.png");
}

void Enemy_Finalize()
{
}

void Enemy_Update(double elapsed_time)
{
    for (Enemy& e : g_Enemys) {

        if (!e.isEnable) continue;

        

        switch (e.typeId)
        {
        case ENEMY_TYPE_CHEST01:
            XMVECTOR position = XMLoadFloat2(&e.position);
            XMVECTOR velocity = XMLoadFloat2(&e.velocity);

            position += velocity * static_cast<float>(elapsed_time) * 0.8f;

            XMStoreFloat2(&e.position, position);
            XMStoreFloat2(&e.velocity, velocity);
            break;
        case ENEMY_TYPE_CHEST02:
            e.position.x += e.velocity.x * static_cast<float>(elapsed_time) * 0.8f;
            e.position.y = e.offsetY + static_cast<float>(sin(e.position.x * 0.03)) * 100.0f;
            break;
        }

        e.lifeTime += elapsed_time;

        if (e.position.x + ENEMY_WIDTH < 0.0f) {
            e.isEnable = false;
        }
    }
}

void Enemy_Draw()
{
    int i = 0;
    for (Enemy& e : g_Enemys) {

        i++;

        if (!e.isEnable) continue;

        Sprite_Draw(g_EnemyTypes[e.typeId].texId,
            e.position.x, e.position.y,
            ENEMY_WIDTH, ENEMY_HIGHT,
            g_EnemyTypes[e.typeId].tx,
            g_EnemyTypes[e.typeId].ty,
            g_EnemyTypes[e.typeId].tw,
            g_EnemyTypes[e.typeId].th,
            e.isDamage ? XMFLOAT4{1.0f, 1.0f, 0.0f, 0.0f}: XMFLOAT4{1.0f, 1.0f, 1.0f, 1.0f}
            );

        e.isDamage = false;
#if defined(DEBUG) || defined(_DEBUG)
    Collision_DebugDraw(Enemy_GetCollision(i-1));
#endif
    }
}

void Enemy_Create(EnemyTypeID id, const DirectX::XMFLOAT2& position)
{
    for (Enemy& e : g_Enemys) {

        if (e.isEnable) continue;

        e.isEnable = true;
        e.typeId = id;
        e.offsetY = position.y;
        e.position = position;
        e.velocity = { -160.0f,0.0f };
        e.lifeTime = 0.0;
        e.hp = g_EnemyTypes[e.typeId].hp;
        break;
    }
}

bool Enemy_IsEnable(int index)
{
    return g_Enemys[index].isEnable;
}

Circle Enemy_GetCollision(int index)
{
    int id = g_Enemys[index].typeId;

    float cx = g_Enemys[index].position.x + g_EnemyTypes[id].collision.center.x;
    float cy = g_Enemys[index].position.y + g_EnemyTypes[id].collision.center.y;

    return { {cx,cy},g_EnemyTypes[id].collision.radius };
}

void Enemy_Destory(int index)
{
    g_Enemys[index].isEnable = false;
}

void Enemy_Damege(int index)
{
    g_Enemys[index].hp--;
    g_Enemys[index].isDamage = true;

    if (g_Enemys[index].hp <= 0) {
        Effect_Create( g_Enemys[index].position );
        g_Enemys[index].isEnable = false;
        Score_AddScore(100);
    }
}
