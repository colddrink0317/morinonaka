#include <SDKDDKVer.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "game_window.h"
#include "direct3d.h"
#include "shader.h"
#include "sprite.h"
#include "texture.h"
#include "sprite_anim.h"
#include "fade.h"
#include "debug_text.h"
#include <sstream>
#include "system_timer.h"
#include <math.h>
#include <DirectXMath.h>
using namespace DirectX;
#include "key_logger.h"
#include "mouse.h"
#include <Xinput.h>
#pragma comment(lib, "xinput.lib")

#include "scene.h"
#include "bullet.h"
#include "Audio.h"
#include "title.h"  //  title.h 


/*

*/
int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int nCmdshow)
{
	(void)CoInitializeEx(nullptr, COINITBASE_MULTITHREADED);

	HWND hWnd = GameWindow_Create(hInstance);

	SystemTimer_Initialize();
	KeyLogger_Initialize();
	Mouse_Initialize(hWnd);

	Direct3D_Initialize(hWnd);
	Shader_Initialize(Direct3D_GetDevice(), Direct3D_GetContext());
	Texture_Initialize(Direct3D_GetDevice(), Direct3D_GetContext());
	Sprite_Initialize(Direct3D_GetDevice(), Direct3D_GetContext());
	SpriteAnim_Initialize();
	Fade_Initialize();
#if defined(DEBUG) || defined(_DEBUG)
	hal::DebugText dt(Direct3D_GetDevice(), Direct3D_GetContext(),
		L"consolab_ascii_512.png",
		Direct3D_GetBackBufferWidth(), Direct3D_GetBackBufferHeight(),
		1600.0f - 200.0f, 0.0f, // 移到右上角
		0, 0,
		0.0f, 16.0f);

	Collision_DebugInitialize(Direct3D_GetDevice(), Direct3D_GetContext());
#endif
	Mouse_SetVisible(true);
	//Mouse_SetMode(MOUSE_POSITION_MODE_RELATIVE);

	InitAudio();
	Scene_Initialize();

	// 自訂滑鼠游標素材（UI_Icon.png 自底第二排、從右第二格，16x16）
	int cursorIconTexId = Texture_Load(L"UI_Icon.png");
	unsigned int cursorTexW = Texture_Width(cursorIconTexId);
	unsigned int cursorTexH = Texture_Height(cursorIconTexId);
	int cursorPx = (int)cursorTexW - 2 * 16;
	int cursorPy = (int)cursorTexH - 2 * 16;
	int cursorFallbackTexId = Texture_Load(L"white.png");

	ShowWindow(hWnd, nCmdshow);
	UpdateWindow(hWnd);

	// 
	double exec_last_time = SystemTimer_GetTime();
	double fps_last_time = exec_last_time;
	double current_time = 0.0;
	ULONG frame_count = 0;
	double fps = 0.0;

	// 
	MSG msg;

	do {
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) { // 
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else { // 

			//fps
			current_time = SystemTimer_GetTime(); //
			double elapsed_time = current_time - fps_last_time;

			if (elapsed_time >= 1.0)
			{
				fps = frame_count / elapsed_time;
				fps_last_time = current_time;
				frame_count = 0;
			}
			//
			elapsed_time = current_time - exec_last_time;
			//if (elapsed_time >= (1.0 / 60.0)){
			if (true) {
				exec_last_time = current_time;

				//Q[XV
				KeyLogger_Update();
				Scene_Update(elapsed_time);
				SpriteAnim_Upate(elapsed_time);
				Fade_Update(elapsed_time);

				// 
				if (Title_IsGameExitRequested() || Scene_IsGameExitRequested()) {
					PostMessage(hWnd, WM_CLOSE, 0, 0);
					break;
				}

				//
				Direct3D_Clear();
				Sprite_Begin();
				Scene_Draw();
				Fade_Draw();

				// 自訂滑鼠游標繪製（以螢幕座標直接繪製）
				{
					Mouse_State ms{};
					Mouse_GetState(&ms);
					int cursorTex = (cursorIconTexId >= 0) ? cursorIconTexId : cursorFallbackTexId;
					if (cursorTex >= 0) {
						if (cursorTex == cursorIconTexId) {
							Sprite_Draw(cursorTex, (float)ms.x, (float)ms.y, 24.0f, 24.0f,
								cursorPx, cursorPy, 16, 16, {1.0f, 1.0f, 1.0f, 1.0f});
						} else {
							Sprite_Draw(cursorTex, (float)ms.x, (float)ms.y, 8.0f, 8.0f, {1.0f, 1.0f, 1.0f, 1.0f});
						}
					}
				}

#if defined(DEBUG) || defined(_DEBUG)
				std::stringstream ss;
				ss << "fps:" << fps << std::endl;
				dt.SetText(ss.str().c_str());
				dt.Draw();
				dt.Clear();
#endif
				Direct3D_Present();

				Scene_Refresh();

				frame_count++;
			}
		}

	} while (msg.message != WM_QUIT);
#if defined(DEBUG) || defined(_DEBUG)
	Collision_DebugFinalize();
#endif
	Scene_Finalize();

	SpriteAnim_Finalize();
	Sprite_Finalize();
	Texture_Finalize();
	Shader_Finalize();
	Fade_Finalize();
	Direct3D_Finalize();
	UninitAudio();
	Mouse_Finalize();


	return(int)msg.wParam;
}

