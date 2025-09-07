/*=======================================================================


	  }bvLN^[[runner.cpp]


													  Author : Marin
													  Date   : 2025/07/17
========================================================================*/
#include "runner.h"
#include <DirectXMath.h>
using namespace DirectX;
#include "sprite.h"
#include "sprite_anim.h"
#include "texture.h"
#include "key_logger.h"
#include "bullet.h"
#include "collision.h"
#include "direct3d.h"
#include "map.h"

static constexpr float RUNNER_WIDTH = 64.0f;
static constexpr float RUNNER_HEIGHT = 64.0f;

static XMFLOAT2 g_RunnerPosition{}; //world
static XMFLOAT2 g_RunnerVelocity{};
static int g_RunnerTexId = -1;
static Circle g_RunnerCollision{ {32.0f,32.0f},32.0f };
static bool g_RunnerEnable = true;
static bool g_RunnerOnGround = false; // 
static constexpr float JUMP_SPEED = -1200.0f; // 

void Runner_Initialize(const DirectX::XMFLOAT2& position)
{
	g_RunnerTexId = Texture_Load(L"kokosozai.png");
	g_RunnerPosition = position;
	g_RunnerVelocity = { 0.0f,0.0f };
	g_RunnerEnable = true;
}

void Runner_Finalize()
{
}

void Runner_Update(double elapsed_time)
{
    if (!g_RunnerEnable) return;

    XMVECTOR position = XMLoadFloat2(&g_RunnerPosition);
    XMVECTOR velocity = XMLoadFloat2(&g_RunnerVelocity);

    XMVECTOR direction{};

    // {I W/SC@vCSi@ W  vy -= jump_speed if on groundj
    /*
    if (KeyLogger_IsPressed(KK_W)) {
        direction += {0.0f, -1.0f};
    }
    if (KeyLogger_IsPressed(KK_S)) {
        direction += {0.0f, 1.0f};
    }
    */

    if (KeyLogger_IsPressed(KK_A)) {
        OutputDebugStringA("A pressed\n");
        direction += {-1.0f, 0.0f};
    }
    if (KeyLogger_IsPressed(KK_D)) {
        OutputDebugStringA("D pressed\n");
        direction += {1.0f, 0.0f};
    }

    direction = XMVector2Normalize(direction);

    // 
    if (g_RunnerOnGround && KeyLogger_IsTrigger(KK_SPACE)) { //  SPACE
        XMFLOAT2 vel;
        XMStoreFloat2(&vel, velocity);
        vel.y = JUMP_SPEED;
        velocity = XMLoadFloat2(&vel);
        g_RunnerOnGround = false;
    }

    velocity += direction * (float)(3000000.0 / 2500.0 * elapsed_time);  // Cc@ 300.0f h
    XMFLOAT2 right_dir{ 1.0f,0.0f };
    velocity += XMLoadFloat2(&right_dir) * -XMVectorGetX(velocity) * (float)(4.0 * elapsed_time);  // x C
    XMFLOAT2 gdir{ 0.0f, 1.0f };
    velocity += XMLoadFloat2(&gdir) * 9.8f * 100.0f * static_cast<float>(elapsed_time);  // d

    position += velocity * (float)elapsed_time;

    XMStoreFloat2(&g_RunnerPosition, position);  // XVu

    // ??
    float floor_top_y;
    float wall_side_x;
    bool is_wall_left;
    if (Map_HitJudgementBoxVSMap(Runner_GetBoxCollision(), &floor_top_y, &wall_side_x, &is_wall_left)) {
        XMFLOAT2 vel;
        XMStoreFloat2(&vel, velocity);

        // n?F yC vy=0
        if (floor_top_y != FLT_MAX) {  // Ln hit
            g_RunnerPosition.y = floor_top_y - RUNNER_HEIGHT;
            vel.y = 0.0f;
            g_RunnerOnGround = true; // 
        } else {
            g_RunnerOnGround = false; // 
        }

        //?F xC vx=0
        if (wall_side_x != 0.0f) {  //L hit
            if (is_wall_left) {
                g_RunnerPosition.x = wall_side_x;  // E
            }
            else {
                g_RunnerPosition.x = wall_side_x - RUNNER_WIDTH;  // 
            }
            vel.x = 0.0f;
        }

        velocity = XMLoadFloat2(&vel);
    }

    XMStoreFloat2(&g_RunnerVelocity, velocity);

    // offset vZi?ICN runner C y h?j
    XMFLOAT2 offset;
    offset.x = g_RunnerPosition.x - (Direct3D_GetBackBufferWidth() - RUNNER_WIDTH) * 0.5f;
    offset.y = g_RunnerPosition.y - (Direct3D_GetBackBufferHeight() - RUNNER_HEIGHT * 2.0f);  // C - (height - height*2) Cz Draw

    Map_SetWorldOffset(offset);

    if (KeyLogger_IsTrigger(KK_SPACE)) {
        //Bullet_Create({ g_RunnerPosition.x + 30.0f, g_RunnerPosition.y + 25.0f });
    }
}

void Runner_Draw()
{
	float x = (Direct3D_GetBackBufferWidth() - RUNNER_WIDTH) * 0.5f;
	float y = Direct3D_GetBackBufferHeight() - RUNNER_HEIGHT * 2.0f;

	Sprite_Draw(g_RunnerTexId, x, y, RUNNER_WIDTH, RUNNER_HEIGHT, 0, 0, 32, 32);
}

bool Runner_IsEnable()
{
	return g_RunnerEnable;
}

Circle Runner_GetCircleCollision()
{
	return Circle();
}

Box Runner_GetBoxCollision()
{
    float hw = RUNNER_WIDTH * 0.5f;
    float hh = RUNNER_HEIGHT * 0.5f;

    return { { g_RunnerPosition.x + hw, g_RunnerPosition.y + hh }, hw, hh };
}

void Runner_Destroy()
{
	g_RunnerEnable = false;
}
