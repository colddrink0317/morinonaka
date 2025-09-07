/*=======================================================================


      [scene.cpp]


                                                      Author : Marin
                                                      Date   : 2025/07/11
========================================================================*/
#include "scene.h"
#include "game.h"
#include "title.h"
#include "pause.h"
// #include "death.h" // 死亡場景現在內嵌在遊戲場景中

static Scene g_Scene = SCENE_TITLE;
static Scene g_SceneNext = g_Scene;
static Scene g_PreviousScene = SCENE_TITLE; // 
static bool g_GameExitRequested = false; // 

void Scene_Initialize()
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        Title_Initialize();
        break;
    case SCENE_GAME:
        Game_Initialize();
        break;
    case SCENE_PAUSE:
        Pause_Initialize();
        break;
    case SCENE_RESULT:
        break;
    case SCENE_DEATH:
        // Death_Initialize(); // 死亡場景現在內嵌在遊戲場景中
        break;

    }
}

void Scene_Finalize()
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        Title_Finalize();
        break;
    case SCENE_GAME:
        Game_Finalize();
        break;
    case SCENE_PAUSE:
        Pause_Finalize();
        break;
    case SCENE_RESULT:
        break;
    case SCENE_DEATH:
        // Death_Finalize(); // 死亡場景現在內嵌在遊戲場景中
        break;

    }
}

void Scene_Update(double elapsed_time)
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        Title_Update(elapsed_time);
        break;
    case SCENE_GAME:
        Game_Update(elapsed_time);
        break;
    case SCENE_PAUSE:
        Pause_Update(elapsed_time);
        
        // 
        if (Pause_IsResumeRequested()) {
            Pause_Reset();
            g_SceneNext = g_PreviousScene; // 
        }
        else if (Pause_IsBackToTitleRequested()) {
            Pause_Reset();
            g_SceneNext = SCENE_TITLE; // 
        }
        else if (Pause_IsQuitGameRequested()) {
            Pause_Reset();
            g_GameExitRequested = true; // 
        }
        break;
    case SCENE_RESULT:
        break;
    case SCENE_DEATH:
        // Death_Update(elapsed_time); // 死亡場景現在內嵌在遊戲場景中
        break;

    }
}

void Scene_Draw()
{
    switch (g_Scene)
    {
    case SCENE_TITLE:
        Title_Draw();
        break;
    case SCENE_GAME:
        Game_Draw();
        break;
    case SCENE_PAUSE:
        // 
        Game_Draw();
        // 
        Pause_Draw();
        break;
    case SCENE_RESULT:
        break;
    case SCENE_DEATH:
        // Death_Draw(); // 死亡場景現在內嵌在遊戲場景中
        break;

    }
}

void Scene_Refresh()
{
    if (g_Scene != g_SceneNext) {
        // 
        bool isPauseTransition = (g_Scene == SCENE_PAUSE || g_SceneNext == SCENE_PAUSE);
        
        if (!isPauseTransition) {
            // 
            Scene_Finalize();
        } else {
            // 
            if (g_Scene == SCENE_PAUSE) {
                Pause_Finalize();
            }
        }

        g_Scene = g_SceneNext;
        
        if (!isPauseTransition) {
            // 
            Scene_Initialize();
        } else {
            // 
            if (g_Scene == SCENE_PAUSE) {
                Pause_Initialize();
            }
        }
    }
}

void Scene_Change(Scene scene)
{
    // 
    if (scene == SCENE_PAUSE) {
        g_PreviousScene = g_Scene;
    }
    g_SceneNext = scene;
}

bool Scene_IsGameExitRequested()
{
    return g_GameExitRequested;
}
