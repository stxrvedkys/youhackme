#include "hooks.h"

void InitImGui() {
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags = ImGuiConfigFlags_NoMouseCursorChange;
	ImGui_ImplWin32_Init(window);
	ImGui_ImplDX11_Init(pDevice, pContext);
}

LRESULT __stdcall WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);

	ImGuiIO& io = ImGui::GetIO();

	if ((io.WantCaptureMouse && (uMsg >= WM_MOUSEFIRST && uMsg <= WM_MOUSELAST)) || (io.WantCaptureKeyboard && (uMsg >= WM_KEYFIRST && uMsg <= WM_KEYLAST))) {
		return 0;
	}
	return CallWindowProc(oWndProc, hWnd, uMsg, wParam, lParam);
}

HRESULT __stdcall hkPresent(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags)
{
	if (!init)
	{
		if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), (void**)&pDevice)))
		{
			pDevice->GetImmediateContext(&pContext);
			DXGI_SWAP_CHAIN_DESC sd;
			pSwapChain->GetDesc(&sd);
			window = sd.OutputWindow;
			ID3D11Texture2D* pBackBuffer;
			pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&pBackBuffer);
			pDevice->CreateRenderTargetView(pBackBuffer, NULL, &mainRenderTargetView);
			pBackBuffer->Release();
			oWndProc = (WNDPROC)SetWindowLongPtr(window, GWLP_WNDPROC, (LONG_PTR)WndProc);
			InitImGui();
			init = true;
		}

		else
			return oPresent(pSwapChain, SyncInterval, Flags);
	}

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	drawGUI();

	ImGui::Render();

	pContext->OMSetRenderTargets(1, &mainRenderTargetView, NULL);
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	return oPresent(pSwapChain, SyncInterval, Flags);
}

/* small helper function to create and enable a hook, we just assume it works */
void createHook(void* target, void* detour, void** original) {
	if (MH_CreateHook(target, detour, original) != MH_OK) {
		return;
	}

	if (MH_EnableHook(target) != MH_OK) {
		return;
	}
}

/* maybe we should make this smaller */
DWORD WINAPI MainThread(LPVOID lpReserved) {
	console::init("youhackme | Please wait");

	MH_Initialize();

	/* unityresolve init */
	UnityResolve::Init(GetModuleHandle("GameAssembly.dll"), UnityResolve::Mode::Il2Cpp);
	UnityResolve::ThreadAttach();

	const auto assembly = UnityResolve::Get("Assembly-CSharp.dll");
	const auto assembly_fp = UnityResolve::Get("Assembly-CSharp-firstpass.dll");

	/* get DoString */
	auto scriptClass = assembly_fp->Get("Script", "MoonSharp.Interpreter");
	auto dostringMethod = scriptClass->Get<UnityResolve::Method>("DoString");
	auto dostringPtr = dostringMethod->function;

	/* get PlayerUpdate */
	auto playerClass = assembly->Get("Player");
	if (!playerClass) {
		console::log("player class not found");
	}

	auto playerUpdateMethod = playerClass->Get<UnityResolve::Method>("Update");
	if (!playerUpdateMethod) {
		console::log("player update method not found");
	}

	auto playerUpdatePtr = playerUpdateMethod->function;
	if (!playerUpdatePtr) {
		console::log("pointer to player update function not found");
	}

	/* create our hooks */
	createHook(dostringPtr, &detourDoString, reinterpret_cast<void**>(&moonsharp::DoString));
	createHook(playerUpdatePtr, &detourPlayerUpdate, reinterpret_cast<void**>(&polytoria::PlayerUpdate));

	/* gui */
	bool init_hook = false;
	do
	{
		if (kiero::init(kiero::RenderType::D3D11) == kiero::Status::Success)
		{
			kiero::bind(8, (void**)&oPresent, hkPresent);
			init_hook = true;
		}
	} while (!init_hook);
	return TRUE;
}