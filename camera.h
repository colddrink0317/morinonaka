/*=======================================================================


      [camera.h]


                                                      Author : Marin
                                                      Date   : 2025/08/01
========================================================================*/
#ifndef CAMERA_H
#define CAMERA_H

#include <DirectXMath.h>
using namespace DirectX;

void Camera_Initialize();
void Camera_Finalize();
void Camera_Update(double elapsed_time);
void Camera_SetTarget(const XMFLOAT2& target_pos);
XMFLOAT2 Camera_GetWorldOffset();

#endif // !CAMERA_H
