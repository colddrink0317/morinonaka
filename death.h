/*=======================================================================


      [death.h]


                                                       Author : Marin
                                                       Date   : 2025/01/27
========================================================================*/
#ifndef DEATH_H
#define DEATH_H

// 死亡選單選項
enum DeathMenuOption
{
    DEATH_MENU_RETRY = 0,
    DEATH_MENU_BACK_TO_TITLE,
    DEATH_MENU_MAX
};

// 初始化死亡場景
void Death_Initialize();

// 清理死亡場景
void Death_Finalize();

// 更新死亡場景
void Death_Update(double elapsed_time);

// 繪製死亡場景
void Death_Draw();

// 檢查是否請求重新開始遊戲
bool Death_IsRetryRequested();

// 檢查是否請求返回標題
bool Death_IsBackToTitleRequested();

// 重置請求狀態
void Death_Reset();

#endif // !DEATH_H

