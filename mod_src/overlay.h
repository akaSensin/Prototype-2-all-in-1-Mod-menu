#pragma once
#include <d3d9.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace Overlay {

bool Init(IDirect3DDevice9* device);
void OnLostDevice();
void OnResetDevice(IDirect3DDevice9* device);
void Shutdown();
void Render(IDirect3DDevice9* device, HWND gameHwnd);

// Returns true if the overlay consumed the message
bool HandleWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

} // namespace Overlay
