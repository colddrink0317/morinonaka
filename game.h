/*=======================================================================


      Q[{[game.h]


                                                      Author : Marin
                                                      Date   : 2025/06/27
========================================================================*/
#ifndef GAME_H
#define GAME_H

void Game_Initialize();

void Game_Finalize();

void Game_Update(double elapse_time);
void Game_Draw();

// 勝利選單相關函數
bool Game_IsVictory();
void Game_SetVictory(bool victory);
void Game_HandleVictoryInput();
void Game_DrawVictoryMenu();

// 死亡選單相關函數
bool Game_IsDeath();
void Game_SetDeath(bool death);
void Game_HandleDeathInput();
void Game_DrawDeathMenu();

#endif // !GAME_H

