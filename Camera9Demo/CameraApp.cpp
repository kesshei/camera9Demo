/**************************************************************************************
  Demonstrates using the Camera class.
 **************************************************************************************/

#include "d3dUtility.h"
#include "camera.h"

#pragma warning(disable : 4100)

const int WIDTH = 640;
const int HEIGHT = 480;

IDirect3DDevice9* g_device;
cCamera		      g_camera(LAND_OBJECT);

////////////////////////////////////////////////////////////////////////////////////////////////////

bool setup()
{
	// setup a basic scnen, the scene will be created the first time this function is called.
	draw_basic_scene(g_device, 0.0f);

	// set the projection matrix
	D3DXMATRIX proj;
	D3DXMatrixPerspectiveFovLH(&proj, D3DX_PI / 4.0f, (float)WIDTH / HEIGHT, 1.0f, 1000.0f);
	g_device->SetTransform(D3DTS_PROJECTION, &proj);

	return true;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

void cleanup()
{
	// pass NULL for the first parameter to instruct cleanup
	draw_basic_scene(NULL, 0.0f);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

bool display(float time_delta)
{
	// update the camera

	float change_value = 4.0f * time_delta;

	if (GetAsyncKeyState('W') & 0x80000f)
		g_camera.walk(change_value);

	if (GetAsyncKeyState('S') & 0x8000f)
		g_camera.walk(-change_value);

	if (GetAsyncKeyState('A') & 0x8000f)
		g_camera.strafe(-change_value);

	if (GetAsyncKeyState('D') & 0x8000f)
		g_camera.strafe(change_value);

	if (GetAsyncKeyState('R') & 0x8000f)
		g_camera.fly(change_value);

	if (GetAsyncKeyState('F') & 0x8000f)
		g_camera.fly(-change_value);

	change_value = time_delta;

	if (GetAsyncKeyState(VK_UP) & 0x8000f)
		g_camera.pitch(change_value);

	if (GetAsyncKeyState(VK_DOWN) & 0x8000f)
		g_camera.pitch(-change_value);

	if (GetAsyncKeyState(VK_LEFT) & 0x8000f)
		g_camera.yaw(-change_value);

	if (GetAsyncKeyState(VK_RIGHT) & 0x8000f)
		g_camera.yaw(change_value);

	if (GetAsyncKeyState('N') & 0x8000f)
		g_camera.roll(change_value);

	if (GetAsyncKeyState('M') & 0x8000f)
		g_camera.roll(-change_value);

	// update the view matrix representing the camera's new position/orientation
	D3DXMATRIX view_matrix;
	g_camera.get_view_matrix(&view_matrix);
	g_device->SetTransform(D3DTS_VIEW, &view_matrix);

	// render now

	g_device->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0x00000000, 1.0f, 0);

	g_device->BeginScene();
	draw_basic_scene(g_device, 1.0f);
	g_device->EndScene();

	g_device->Present(NULL, NULL, NULL, NULL);

	return true;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

LRESULT CALLBACK wnd_proc(HWND hwnd, UINT msg, WPARAM word_param, LPARAM long_param)
{
	switch (msg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		break;

	case WM_KEYDOWN:
		if (word_param == VK_ESCAPE)
			DestroyWindow(hwnd);
		break;
	}

	return DefWindowProc(hwnd, msg, word_param, long_param);
}

///////////////////////////////////////////////////////////////////////////////////////////////////////

int WINAPI WinMain(HINSTANCE inst, HINSTANCE, PSTR cmd_line, int cmd_show)
{
	if (!init_d3d(inst, WIDTH, HEIGHT, true, D3DDEVTYPE_HAL, &g_device))
	{
		MessageBox(NULL,L"init_d3d() - failed.", 0, MB_OK);
		return 0;
	}

	if (!setup())
	{
		MessageBox(NULL, L"Steup() - failed.", 0, MB_OK);
		return 0;
	}

	enter_msg_loop(display);

	cleanup();
	g_device->Release();

	return 0;
}

