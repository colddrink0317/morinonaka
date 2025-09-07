/*=======================================================================


      [pause.h]


                                                       Author : Marin
                                                       Date   : 2025/01/20
========================================================================*/
#ifndef PAUSE_H
#define PAUSE_H

// 
enum PauseMenuOption
{
    PAUSE_MENU_RESUME = 0,
    PAUSE_MENU_BACK_TO_TITLE,
    PAUSE_MENU_QUIT_GAME,
    PAUSE_MENU_MAX
};

// 
void Pause_Initialize();

// 
void Pause_Finalize();

// 
void Pause_Update(double elapsed_time);

// 
void Pause_Draw();

// 
bool Pause_IsResumeRequested();

// 
bool Pause_IsBackToTitleRequested();

// 
bool Pause_IsQuitGameRequested();

// 
void Pause_Reset();

#endif // !PAUSE_H