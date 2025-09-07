/*=======================================================================


      [scene.h]


                                                      Author : Marin
                                                      Date   : 2025/07/10
========================================================================*/
#ifndef SCENE_H
#define SCENE_H

void Scene_Initialize();
void Scene_Finalize();
void Scene_Update(double elapsed_time);
void Scene_Draw();
void Scene_Refresh();

enum Scene
{
    SCENE_TITLE,
    SCENE_GAME,
    SCENE_PAUSE,
    SCENE_RESULT,
    SCENE_DEATH,
    SCENE_MAX,
};
void Scene_Change(Scene scene);

// 
bool Scene_IsGameExitRequested();

#endif // !SCENE_H

