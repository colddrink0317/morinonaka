/*=======================================================================


      [sprite_anim.h]


                                                      Author : Marin
                                                      Date   : 2025/06/12
========================================================================*/
#ifndef SPRITE_ANIM_H
#define SPRITE_ANIM_H

#include <DirectXMath.h>


void SpriteAnim_Initialize();
void SpriteAnim_Finalize();

void SpriteAnim_Upate(double elapsed_time);
void SpriteAnim_Draw(int playid, float dx, float dy, float dw, float dh, bool flipX = false);

int SpriteAnim_RegisterPattern(
    int texId, int pattern_max, int h_pattern_max,
    double seconds_per_pattern,
    const DirectX::XMUINT2& pattern_size,
    const DirectX::XMUINT2& start_position, bool is_looped = true);

int SpriteAnim_CreatePlayer(int anim_pattern_id);
bool SpriteAnim_IsStopped(int index);
void SpriteAnim_DestroyPlayer(int index);

#endif // SPRITE_ANIM_H


