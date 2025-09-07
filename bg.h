/*=======================================================================


      wi\[bg.h]


                                                      Author : Marin
                                                      Date   : 2025/07/16
========================================================================*/
#ifndef BG_H
#define BG_H

// 背景層數定義
#define BG_LAYER_COUNT 7  // 0-6層，0為最遠景，6為最近景

void Bg_Initialize();
void Bg_Finalize();
void Bg_Update(double elapsed_time);
void Bg_Draw();

#endif // !BG_H

