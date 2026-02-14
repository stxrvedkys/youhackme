#pragma once
#include <includes.h>
#include "./gui.h"
#include <console.h>
#include <kiero/minhook/include/Minhook.h>
#include "../cheat/dostring.h"
#include "../cheat/playerupdate.h"

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

inline bool init = false;

inline Present oPresent;
inline HWND window = NULL;
inline WNDPROC oWndProc;
inline ID3D11Device* pDevice = nullptr;
inline ID3D11DeviceContext* pContext = nullptr;
inline ID3D11RenderTargetView* mainRenderTargetView = nullptr;

void InitImGui();
LRESULT __stdcall WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);
DWORD WINAPI MainThread(LPVOID lpReserved);