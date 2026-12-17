#include <Windows.h>
#include <d3d11.h>
#include "imgui.h"
#include "menu/fonts.h"
#include "menu/menu.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
	if (ImGui_ImplWin32_WndProcHandler(h, msg, wp, lp)) return true;
	if (msg == WM_CLOSE) { DestroyWindow(h); return 0; }
	if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
	return DefWindowProcW(h, msg, wp, lp);
}

int WINAPI wWinMain(
	_In_ HINSTANCE hInst,
	_In_opt_ HINSTANCE,
	_In_ PWSTR,
	_In_ int nCmdShow
) {
	WNDCLASSEXW wc{ sizeof(wc), CS_CLASSDC, WndProc, 0, 0, hInst, 0, 0, 0, 0, L"MinImGui", 0 };
	RegisterClassExW(&wc);
	HWND hwnd = CreateWindowW(
		wc.lpszClassName,
		L"Minimo ImGui",
		WS_POPUP,
		100, 100, 800, 600,
		nullptr, nullptr, hInst, nullptr
	);

	DXGI_SWAP_CHAIN_DESC sd{};
	sd.BufferCount = 2;
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.OutputWindow = hwnd;
	sd.SampleDesc.Count = 1;
	sd.Windowed = TRUE;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	ID3D11Device* dev = nullptr;
	ID3D11DeviceContext* ctx = nullptr;
	IDXGISwapChain* swap = nullptr;
	D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &sd, &swap, &dev, nullptr, &ctx);

	ID3D11Texture2D* back = nullptr;
	ID3D11RenderTargetView* rtv = nullptr;
	if (swap && dev && SUCCEEDED(swap->GetBuffer(0, IID_PPV_ARGS(&back))) && back) {
		dev->CreateRenderTargetView(back, nullptr, &rtv);
		back->Release();
	}

	ShowWindow(hwnd, nCmdShow);

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	Fonts::Load();
	ImGui_ImplWin32_Init(hwnd);
	ImGui_ImplDX11_Init(dev, ctx);

	bool menuOpen = true;

	MSG msg{};
	while (msg.message != WM_QUIT) {
		while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}
		if (msg.message == WM_QUIT) break;

		if (GetAsyncKeyState(VK_END) & 1) {
			break;
		}

		if (GetAsyncKeyState(VK_INSERT) & 1) {
			menuOpen = !menuOpen;
		}

		if (IsIconic(hwnd)) {
			Sleep(10);
			continue;
		}

		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		if (menuOpen) {
			Menu::RenderMenu(hwnd);
		}

		ImGui::Render();
		if (ctx && rtv) {
			const float clear[4] = { 0.05f, 0.06f, 0.09f, 1.00f };
			ctx->OMSetRenderTargets(1, &rtv, nullptr);
			ctx->ClearRenderTargetView(rtv, clear);
			ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
		}
		if (swap) {
			swap->Present(1, 0);
		}
	}

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
	if (rtv) rtv->Release();
	if (swap) swap->Release();
	if (ctx) ctx->Release();
	if (dev) dev->Release();
	DestroyWindow(hwnd);
	UnregisterClassW(wc.lpszClassName, hInst);
	return 0;
}