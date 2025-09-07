/*=======================================================================


      }bv\[map.h]


                                                      Author : Marin
                                                      Date   : 2025/07/16
========================================================================*/
#ifndef MAP_H
#define MAP_H
#include <DirectXMath.h>
#include "collision.h"
void Map_Initialize();
void Map_Finalize();
void Map_Update(double elapsed_time);
void Map_Draw();

void Map_SetWorldOffset(const DirectX::XMFLOAT2& world_offset);

bool Map_HitJudgementBoxVSMap(const Box& collision, float* out_floor_top_y = nullptr, float* out_wall_side_x = nullptr, bool* out_is_wall_left = nullptr);

int Map_GetWorldToMapX(float x);
int Map_GetWorldToMapY(float y);

int Map_GetMapChip(int mx, int my);
#endif // !MAP_H
