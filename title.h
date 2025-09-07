/*=======================================================================


      [title.h]


                                                       Author : Marin
                                                       Date   : 2025/07/11
========================================================================*/
#ifndef TITLE_H
#define TITLE_H

// 
enum MenuOption
{
    MENU_GAME_START = 0,
    MENU_QUIT_GAME,
    MENU_MAX
};

// 
void Title_Initialize();

// 
void Title_Finalize();

// 
void Title_Update(double elapsed_time);

// 
void Title_Draw();

// 
bool Title_IsGameExitRequested();

#endif // !TITLE_H

