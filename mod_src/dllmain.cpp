#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <cstdint>
#include <cstdio>
#include "log.h"
#include "engine.h"
#include "overlay.h"

extern void InitWinmmProxy();
extern void FreeWinmmProxy();
extern "C" FARPROC g_fp_timeBeginPeriod;
extern "C" FARPROC g_fp_timeEndPeriod;

using FnDirect3DCreate9 = IDirect3D9*(WINAPI*)(UINT);
using FnCreateDevice    = HRESULT(STDMETHODCALLTYPE*)(IDirect3D9*, UINT, D3DDEVTYPE, HWND, DWORD, D3DPRESENT_PARAMETERS*, IDirect3DDevice9**);
using FnReset           = HRESULT(STDMETHODCALLTYPE*)(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*);
using FnPresent         = HRESULT(STDMETHODCALLTYPE*)(IDirect3DDevice9*, CONST RECT*, CONST RECT*, HWND, CONST RGNDATA*);
using FnEndScene        = HRESULT(STDMETHODCALLTYPE*)(IDirect3DDevice9*);

static FnDirect3DCreate9 g_origDirect3DCreate9 = nullptr;
static FnCreateDevice    g_origCreateDevice = nullptr;
static FnReset           g_origReset = nullptr;
static FnPresent         g_origPresent = nullptr;
static FnEndScene        g_origEndScene = nullptr;

static IDirect3DDevice9* g_device = nullptr;
static IDirect3DQuery9*  g_frameQueries[2] = { nullptr, nullptr };
static bool              g_frameQueryIssued[2] = { false, false };
static int               g_frameQueryIdx = 0;
static LARGE_INTEGER     g_lastPresentTick = {};
static bool              g_timerPeriodSet = false;
static HWND              g_gameHwnd = nullptr;
static WNDPROC           g_origWndProc = nullptr;
static bool              g_d3dHooked = false;
static bool              g_devHooked = false;
static bool              g_engineHooked = false;
static bool              g_overlayInit = false;
static LARGE_INTEGER     g_perfFreq = {};
static LARGE_INTEGER     g_lastTick = {};
static bool              g_prevKeys[256] = {};

static bool PatchVTable(void* obj, size_t index, void* hook, void** orig) {
    if (!obj) return false;
    void** vtbl = *(void***)obj;
    DWORD oldProt = 0;
    if (!VirtualProtect(&vtbl[index], sizeof(void*), PAGE_EXECUTE_READWRITE, &oldProt)) {
        return false;
    }
    if (orig && !*orig) {
        *orig = vtbl[index];
    }
    vtbl[index] = hook;
    VirtualProtect(&vtbl[index], sizeof(void*), oldProt, &oldProt);
    return true;
}

static bool IsKeyJustPressed(int vk) {
    bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
    bool pressed = down && !g_prevKeys[vk];
    g_prevKeys[vk] = down;
    return pressed;
}

static LRESULT CALLBACK Hook_WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (Overlay::HandleWndProc(hwnd, msg, wParam, lParam)) {
        return (msg == WM_SETCURSOR) ? TRUE : 0;
    }
    return CallWindowProcA(g_origWndProc, hwnd, msg, wParam, lParam);
}

static void EnsureWndProcHook(HWND hwnd) {
    if (!hwnd || g_origWndProc) return;
    g_gameHwnd = hwnd;
    g_origWndProc = (WNDPROC)SetWindowLongPtrA(hwnd, GWLP_WNDPROC, (LONG_PTR)Hook_WndProc);
    ModLog("Hooked WndProc on HWND %p", hwnd);
}

static void ReleaseFrameQueries() {
    for (int i = 0; i < 2; ++i) {
        if (g_frameQueries[i]) {
            g_frameQueries[i]->Release();
            g_frameQueries[i] = nullptr;
        }
        g_frameQueryIssued[i] = false;
    }
    g_frameQueryIdx = 0;
}

static void EnsureFrameQueries(IDirect3DDevice9* dev) {
    if (!dev) return;
    for (int i = 0; i < 2; ++i) {
        if (!g_frameQueries[i]) {
            dev->CreateQuery(D3DQUERYTYPE_EVENT, &g_frameQueries[i]);
            g_frameQueryIssued[i] = false;
        }
    }
}

static HRESULT STDMETHODCALLTYPE Hook_Reset(IDirect3DDevice9* dev, D3DPRESENT_PARAMETERS* pp) {
    ReleaseFrameQueries();
    if (g_overlayInit) {
        Overlay::OnLostDevice();
    }
    if (pp && Mod::g_Cfg.unlockFps) {
        pp->PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
    }
    HRESULT hr = g_origReset(dev, pp);
    if (SUCCEEDED(hr) && g_overlayInit) {
        Overlay::OnResetDevice(dev);
    }
    g_lastPresentTick.QuadPart = 0;
    return hr;
}

static HRESULT STDMETHODCALLTYPE Hook_Present(
    IDirect3DDevice9* dev,
    CONST RECT* srcRect,
    CONST RECT* dstRect,
    HWND dstWndOverride,
    CONST RGNDATA* dirtyRegion
) {
    HRESULT hr = g_origPresent(dev, srcRect, dstRect, dstWndOverride, dirtyRegion);

    if (SUCCEEDED(hr) && dev) {
        // 1. Cap GPU pre-rendered frame queue to 1 frame to eliminate mouse input delay
        EnsureFrameQueries(dev);
        int cur = g_frameQueryIdx;
        int prev = cur ^ 1;
        if (g_frameQueries[cur]) {
            if (SUCCEEDED(g_frameQueries[cur]->Issue(D3DISSUE_END))) {
                g_frameQueryIssued[cur] = true;
            }
        }
        if (g_frameQueries[prev] && g_frameQueryIssued[prev]) {
            LARGE_INTEGER waitStart = {};
            QueryPerformanceCounter(&waitStart);
            const LONGLONG maxWaitTicks = (g_perfFreq.QuadPart > 0) ? (g_perfFreq.QuadPart / 20) : 0; // 50ms safety cap
            while (g_frameQueries[prev]->GetData(nullptr, 0, D3DGETDATA_FLUSH) == S_FALSE) {
                Sleep(0);
                if (maxWaitTicks > 0) {
                    LARGE_INTEGER now = {};
                    QueryPerformanceCounter(&now);
                    if ((now.QuadPart - waitStart.QuadPart) >= maxWaitTicks) break;
                }
            }
            g_frameQueryIssued[prev] = false;
        }
        g_frameQueryIdx = prev;

        // 2. Smooth high-precision frame pacing when UnlockFps is enabled to prevent
        //    uncapped CPU/GPU saturation and Prototype 2 mouse/timer stutter
        if (Mod::g_Cfg.unlockFps && Mod::g_Cfg.fpsLimit > 0 && g_perfFreq.QuadPart > 0) {
            const double targetTicks = (double)g_perfFreq.QuadPart / (double)Mod::g_Cfg.fpsLimit;
            LARGE_INTEGER now = {};
            QueryPerformanceCounter(&now);
            if (g_lastPresentTick.QuadPart > 0) {
                const LONGLONG targetTime = g_lastPresentTick.QuadPart + (LONGLONG)targetTicks;
                if (now.QuadPart < targetTime) {
                    const double msPerTick = 1000.0 / (double)g_perfFreq.QuadPart;
                    while (true) {
                        QueryPerformanceCounter(&now);
                        LONGLONG rem = targetTime - now.QuadPart;
                        if (rem <= 0) break;
                        double remMs = (double)rem * msPerTick;
                        if (remMs > 2.0) {
                            Sleep(1);
                        } else {
                            SwitchToThread();
                        }
                    }
                }
            }
            QueryPerformanceCounter(&g_lastPresentTick);
        } else {
            g_lastPresentTick.QuadPart = 0;
        }
    }

    return hr;
}

static HRESULT STDMETHODCALLTYPE Hook_EndScene(IDirect3DDevice9* dev) {
    if (dev != g_device) {
        g_device = dev;
    }
    if (!g_overlayInit) {
        D3DDEVICE_CREATION_PARAMETERS cp = {};
        if (SUCCEEDED(dev->GetCreationParameters(&cp)) && cp.hFocusWindow) {
            EnsureWndProcHook(cp.hFocusWindow);
        }
        Overlay::Init(dev);
        g_overlayInit = true;
    }

    // Compute delta time
    LARGE_INTEGER now = {};
    QueryPerformanceCounter(&now);
    float dt = 0.016f;
    if (g_perfFreq.QuadPart > 0 && g_lastTick.QuadPart > 0) {
        dt = (float)(now.QuadPart - g_lastTick.QuadPart) / (float)g_perfFreq.QuadPart;
    }
    g_lastTick = now;

    HWND fg = GetForegroundWindow();
    bool focused = (fg != nullptr && (fg == g_gameHwnd || !g_gameHwnd));

    if (focused) {
        if (IsKeyJustPressed(VK_F5) || IsKeyJustPressed(VK_INSERT)) {
            Mod::g_Cfg.menuOpen = !Mod::g_Cfg.menuOpen;
            if (Mod::g_Cfg.menuOpen) {
                ShowCursor(TRUE);
            } else {
                ShowCursor(FALSE);
            }
        }
        if (IsKeyJustPressed(VK_F6)) {
            Mod::g_Cfg.godMode = !Mod::g_Cfg.godMode;
            Mod::NotifyStatus(Mod::g_Cfg.godMode ? "God Mode: ON" : "God Mode: OFF", 1.6f);
        }
        if (IsKeyJustPressed(VK_F7)) {
            Mod::ToggleVehicleControl();
        }
        if (IsKeyJustPressed(VK_F8)) {
            Mod::g_Cfg.noPolice = !Mod::g_Cfg.noPolice;
            Mod::NotifyStatus(Mod::g_Cfg.noPolice ? "No Police / Army: ON" : "No Police / Army: OFF", 1.8f);
        }
        if (IsKeyJustPressed(VK_F9)) {
            Mod::g_Cfg.noVehicles = !Mod::g_Cfg.noVehicles;
            Mod::NotifyStatus(Mod::g_Cfg.noVehicles ? "No Vehicles (Traffic): ON" : "No Vehicles (Traffic): OFF", 1.8f);
        }
        if (IsKeyJustPressed(VK_F11)) {
            Mod::SetPhotoMode(!Mod::g_Cfg.photoMode);
        }
        if (IsKeyJustPressed(VK_F12)) {
            Mod::RequestScreenshot();
        }
    }

    Mod::TickEngine(dt, focused);
    Overlay::Render(dev, g_gameHwnd);

    return g_origEndScene(dev);
}

static HRESULT STDMETHODCALLTYPE Hook_CreateDevice(
    IDirect3D9* d3d,
    UINT adapter,
    D3DDEVTYPE devType,
    HWND focusWnd,
    DWORD behaviorFlags,
    D3DPRESENT_PARAMETERS* pp,
    IDirect3DDevice9** outDev
) {
    if (pp && Mod::g_Cfg.unlockFps) {
        pp->PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
        ModLog("CreateDevice: forced D3DPRESENT_INTERVAL_IMMEDIATE (60fps unlock on startup)");
    }
    HRESULT hr = g_origCreateDevice(d3d, adapter, devType, focusWnd, behaviorFlags, pp, outDev);
    if (SUCCEEDED(hr) && outDev && *outDev) {
        g_device = *outDev;
        if (focusWnd) {
            EnsureWndProcHook(focusWnd);
        } else if (pp && pp->hDeviceWindow) {
            EnsureWndProcHook(pp->hDeviceWindow);
        }
        if (!g_devHooked) {
            PatchVTable(*outDev, 16, (void*)Hook_Reset, (void**)&g_origReset);
            PatchVTable(*outDev, 17, (void*)Hook_Present, (void**)&g_origPresent);
            PatchVTable(*outDev, 42, (void*)Hook_EndScene, (void**)&g_origEndScene);
            g_devHooked = true;
            ModLog("Hooked IDirect3DDevice9::Reset, Present & EndScene on %p", *outDev);
        }
    }
    return hr;
}

static IDirect3D9* WINAPI Hook_Direct3DCreate9(UINT sdkVersion) {
    ModLog("Hook_Direct3DCreate9 called (sdk=%u)", sdkVersion);
    IDirect3D9* d3d = g_origDirect3DCreate9(sdkVersion);
    if (d3d && !g_d3dHooked) {
        PatchVTable(d3d, 16, (void*)Hook_CreateDevice, (void**)&g_origCreateDevice);
        g_d3dHooked = true;
        ModLog("Hooked IDirect3D9::CreateDevice on %p", d3d);
    }
    return d3d;
}

static bool HookModuleIAT(HMODULE mod, const char* dllName, const char* funcName, void* hookFn, void** origFn) {
    if (!mod) return false;
    uint8_t* base = (uint8_t*)mod;
    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)base;
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;

    auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress || !dir.Size) return false;

    auto* imp = (IMAGE_IMPORT_DESCRIPTOR*)(base + dir.VirtualAddress);
    for (; imp->Name; ++imp) {
        const char* curDll = (const char*)(base + imp->Name);
        if (_stricmp(curDll, dllName) != 0) continue;

        auto* origThunk = (IMAGE_THUNK_DATA*)(base + imp->OriginalFirstThunk);
        auto* firstThunk = (IMAGE_THUNK_DATA*)(base + imp->FirstThunk);
        for (; origThunk->u1.AddressOfData; ++origThunk, ++firstThunk) {
            if (IMAGE_SNAP_BY_ORDINAL(origThunk->u1.Ordinal)) continue;
            auto* ibn = (IMAGE_IMPORT_BY_NAME*)(base + origThunk->u1.AddressOfData);
            if (strcmp((const char*)ibn->Name, funcName) == 0) {
                DWORD oldProt = 0;
                if (VirtualProtect(&firstThunk->u1.Function, sizeof(void*), PAGE_READWRITE, &oldProt)) {
                    if (origFn && !*origFn) {
                        *origFn = (void*)firstThunk->u1.Function;
                    }
                    firstThunk->u1.Function = (DWORD)hookFn;
                    VirtualProtect(&firstThunk->u1.Function, sizeof(void*), oldProt, &oldProt);
                    return true;
                }
            }
        }
    }
    return false;
}

static DWORD WINAPI InitThread(LPVOID) {
    ModLog("Waiting for prototype2engine.dll...");
    HMODULE engineMod = nullptr;
    for (int i = 0; i < 600; ++i) {
        engineMod = GetModuleHandleA("prototype2engine.dll");
        if (engineMod) break;
        Sleep(25);
    }
    if (!engineMod) {
        ModLog("ERROR: prototype2engine.dll not found within timeout.");
        return 0;
    }

    ModLog("Found prototype2engine.dll at %p", engineMod);

    if (HookModuleIAT(engineMod, "d3d9.dll", "Direct3DCreate9", (void*)Hook_Direct3DCreate9, (void**)&g_origDirect3DCreate9)) {
        ModLog("IAT hooked d3d9.dll!Direct3DCreate9 -> orig %p", g_origDirect3DCreate9);
    } else {
        ModLog("WARNING: Failed to IAT hook d3d9.dll!Direct3DCreate9");
    }

    g_engineHooked = Mod::InitEngineHooks(engineMod);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID /*reserved*/) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        InitWinmmProxy();
        if (g_fp_timeBeginPeriod) {
            using FnTimePeriod = UINT(WINAPI*)(UINT);
            ((FnTimePeriod)g_fp_timeBeginPeriod)(1);
            g_timerPeriodSet = true;
        }
        ModLogInit();
        Mod::LoadSettings();
        QueryPerformanceFrequency(&g_perfFreq);
        QueryPerformanceCounter(&g_lastTick);

        // If prototype2engine.dll is already mapped, patch IAT synchronously before it calls Direct3DCreate9
        if (HMODULE engineMod = GetModuleHandleA("prototype2engine.dll")) {
            HookModuleIAT(engineMod, "d3d9.dll", "Direct3DCreate9", (void*)Hook_Direct3DCreate9, (void**)&g_origDirect3DCreate9);
            g_engineHooked = Mod::InitEngineHooks(engineMod);
        } else {
            CreateThread(nullptr, 0, InitThread, nullptr, 0, nullptr);
        }
    } else if (reason == DLL_PROCESS_DETACH) {
        if (g_engineHooked) {
            Mod::ShutdownEngineHooks();
        }
        if (g_origWndProc && g_gameHwnd) {
            SetWindowLongPtrA(g_gameHwnd, GWLP_WNDPROC, (LONG_PTR)g_origWndProc);
            g_origWndProc = nullptr;
        }
        ReleaseFrameQueries();
        Overlay::Shutdown();
        ModLogClose();
        if (g_timerPeriodSet && g_fp_timeEndPeriod) {
            using FnTimePeriod = UINT(WINAPI*)(UINT);
            ((FnTimePeriod)g_fp_timeEndPeriod)(1);
            g_timerPeriodSet = false;
        }
        FreeWinmmProxy();
    }
    return TRUE;
}
