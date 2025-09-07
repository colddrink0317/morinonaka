/*=======================================================================


      XvCgAj[V[sprite_anim.cpp]


                                                      Author : Marin
                                                      Date   : 2025/06/12
========================================================================*/
#include "sprite_anim.h"
#include "sprite.h"
#include "texture.h"
#include <DirectXMath.h>
#include <stdio.h>
using namespace DirectX;

struct AnimPatternData
{
    int m_TextureId = -1; //textureID
    int m_PatternMax = 0; //p^[
    int m_HPatternMax = 0; //p^
    XMUINT2 m_StartPosition = { 0, 0 }; //Aj[VX^[gW
    XMUINT2 m_PatternSize = { 0, 0 };
    double m_seconds_per_pattern = 0.1;
    bool m_IsLooped{ true }; //[v
};

struct AnimPlayData
{
    int m_PatternId = -1; //Aj[Vp^[
    int m_PatternNum = 0; //Ip^[
    double m_AccumulatedTime = 0.0; //@
    bool m_IsStopped = false;
};

static constexpr int ANIM_PATTERN_MAX = 128;
static AnimPatternData g_AnimPattern[ANIM_PATTERN_MAX];
static constexpr int ANIM_PLAY_MAX = 256;
static AnimPlayData g_AnimPlay[ANIM_PLAY_MAX];

void SpriteAnim_Initialize()
{
    //
    for (AnimPatternData& data : g_AnimPattern) {
        data.m_TextureId = -1;
    }

    for (AnimPlayData& data : g_AnimPlay) {
        data.m_PatternId = -1;
        data.m_IsStopped = false;
    }
}

void SpriteAnim_Finalize()
{
}

void SpriteAnim_Upate(double elapsed_time)
{
    for (int i = 0; i < ANIM_PLAY_MAX; i++) {

        if (g_AnimPlay[i].m_PatternId < 0)continue;

        AnimPatternData* pAnimPatternData = &g_AnimPattern[g_AnimPlay[i].m_PatternId];

        if (g_AnimPlay[i].m_AccumulatedTime >= pAnimPatternData->m_seconds_per_pattern) {
            g_AnimPlay[i].m_PatternNum++;

            if (g_AnimPlay[i].m_PatternNum >= pAnimPatternData->m_PatternMax) {
                if (pAnimPatternData->m_IsLooped) {
                    g_AnimPlay[i].m_PatternNum = 0;
                }
                else {
                    g_AnimPlay[i].m_PatternNum = pAnimPatternData->m_PatternMax - 1;
                    // 非循環動畫於最後一張停止
                    g_AnimPlay[i].m_IsStopped = true;
                }
            }
            g_AnimPlay[i].m_AccumulatedTime -= pAnimPatternData->m_seconds_per_pattern;
        }

        g_AnimPlay[i].m_AccumulatedTime += elapsed_time;
    }
}

void SpriteAnim_Draw(int playid, float dx, float dy, float dw, float dh, bool flipX)
{
    int anim_pattern_id = g_AnimPlay[playid].m_PatternId;
    AnimPatternData* pAnimPatternData = &g_AnimPattern[anim_pattern_id];

    // 計算UV座標
    int uv_x = pAnimPatternData->m_StartPosition.x
        + pAnimPatternData->m_PatternSize.x
        * (g_AnimPlay[playid].m_PatternNum % pAnimPatternData->m_HPatternMax);
    int uv_y = pAnimPatternData->m_StartPosition.y
        + pAnimPatternData->m_PatternSize.y
        * (g_AnimPlay[playid].m_PatternNum / pAnimPatternData->m_HPatternMax);

    // 調試信息 - 每5秒顯示一次UV座標
    static double debugTimer = 0.0;
    debugTimer += 0.016; // 假設60FPS
    if (debugTimer >= 5.0) {
        printf("SpriteAnim Debug - Pattern: %d, UV: (%d, %d)\n", 
               g_AnimPlay[playid].m_PatternNum, uv_x, uv_y);
        debugTimer = 0.0;
    }

    Sprite_Draw(pAnimPatternData->m_TextureId,
        dx, dy, dw, dh,
        uv_x, uv_y,
        pAnimPatternData->m_PatternSize.x,
        pAnimPatternData->m_PatternSize.y,
        flipX
    );
}

int SpriteAnim_RegisterPattern(int texid, int pattern_max, int h_pattern_max, double seconds_per_pattern, const DirectX::XMUINT2& pattern_size, const DirectX::XMUINT2& start_position, bool is_looped)
{
    for (int i = 0;i < ANIM_PATTERN_MAX;i++) {

        //
        if (g_AnimPattern[i].m_TextureId >= 0)continue;

        g_AnimPattern[i].m_TextureId = texid;
        g_AnimPattern[i].m_PatternMax = pattern_max;
        g_AnimPattern[i].m_HPatternMax = h_pattern_max;
        g_AnimPattern[i].m_seconds_per_pattern = seconds_per_pattern;
        g_AnimPattern[i].m_PatternSize = pattern_size;
        g_AnimPattern[i].m_StartPosition = start_position;
        g_AnimPattern[i].m_IsLooped = is_looped;

        return i;
    }
    return -1;
}

int SpriteAnim_CreatePlayer(int anim_pattern_id)
{
    for (int i = 0; i < ANIM_PLAY_MAX; i++) {
        if (g_AnimPlay[i].m_PatternId >= 0) continue;

        g_AnimPlay[i].m_PatternId = anim_pattern_id;
        g_AnimPlay[i].m_AccumulatedTime = 0.0;
        g_AnimPlay[i].m_PatternNum = 0;

        g_AnimPlay[i].m_IsStopped = false;
        return i;
    }

    return -1;
}

bool SpriteAnim_IsStopped(int index)
{
    return g_AnimPlay[index].m_IsStopped;
}

void SpriteAnim_DestroyPlayer(int index)
{
    g_AnimPlay[index].m_PatternId = -1;
}
