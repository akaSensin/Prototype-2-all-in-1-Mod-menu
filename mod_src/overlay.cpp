#include "overlay.h"
#include "engine.h"
#include "i18n.h"
#include "log.h"
#include <shellapi.h>
#include <wincodec.h>
#include <objbase.h>
#include <d3dcompiler.h>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace Overlay {

struct Vertex2D {
    float x, y, z, rhw;
    DWORD color;
};

struct TexVertex2D {
    float x, y, z, rhw;
    DWORD color;
    float u, v;
};

static constexpr DWORD kFVF2D    = D3DFVF_XYZRHW | D3DFVF_DIFFUSE;
static constexpr DWORD kFVFTex2D = D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1;

// Anti-slop dark neutral palette (no purple/violet)
static constexpr DWORD colBgPanel      = D3DCOLOR_ARGB(244, 11, 12, 14);
static constexpr DWORD colBgHeader     = D3DCOLOR_ARGB(252, 17, 18, 20);
static constexpr DWORD colBgCard       = D3DCOLOR_ARGB(245, 22, 23, 27);
static constexpr DWORD colBgCardHover  = D3DCOLOR_ARGB(250, 32, 34, 40);
static constexpr DWORD colBgTabActive  = D3DCOLOR_ARGB(255, 28, 30, 36);
static constexpr DWORD colBgTrack      = D3DCOLOR_ARGB(255, 39, 41, 48);
static constexpr DWORD colBorder       = D3DCOLOR_ARGB(255, 45, 47, 56);
static constexpr DWORD colBorderStrong = D3DCOLOR_ARGB(255, 72, 76, 90);
static constexpr DWORD colAccent       = D3DCOLOR_ARGB(255, 56, 189, 248);
static constexpr DWORD colAccentDim    = D3DCOLOR_ARGB(70, 56, 189, 248);
static constexpr DWORD colOn           = D3DCOLOR_ARGB(255, 34, 197, 94);
static constexpr DWORD colOnBg         = D3DCOLOR_ARGB(55, 34, 197, 94);
static constexpr DWORD colOff          = D3DCOLOR_ARGB(255, 161, 161, 170);
static constexpr DWORD colOffBg        = D3DCOLOR_ARGB(45, 161, 161, 170);
static constexpr DWORD colText         = D3DCOLOR_ARGB(255, 244, 244, 245);
static constexpr DWORD colTextMuted    = D3DCOLOR_ARGB(255, 161, 161, 170);
static constexpr DWORD colLink         = D3DCOLOR_ARGB(255, 125, 211, 252);
static constexpr DWORD colToastBg      = D3DCOLOR_ARGB(236, 14, 15, 18);

enum FontStyle : int {
    FONT_SMALL = 0,
    FONT_BODY  = 1,
    FONT_TITLE = 2
};

struct CachedText {
    int style = FONT_BODY;
    bool rtl = false;
    std::wstring text;
    IDirect3DTexture9* tex = nullptr;
    int w = 0;
    int h = 0;
    uint64_t lastUsed = 0;
};

struct UnicodeTextCache {
    static constexpr int kMaxW = 1024;
    static constexpr int kMaxH = 64;
    static constexpr size_t kMaxEntries = 220;

    HDC hdc = nullptr;
    HBITMAP dib = nullptr;
    HGDIOBJ oldBmp = nullptr;
    void* bits = nullptr;
    HFONT fonts[3] = {};
    float lineHeights[3] = { 14.0f, 16.0f, 20.0f };
    std::vector<CachedText> entries;
    uint64_t tick = 0;

    bool InitGDI() {
        if (hdc) return true;
        hdc = CreateCompatibleDC(nullptr);
        if (!hdc) return false;

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = kMaxW;
        bmi.bmiHeader.biHeight = -kMaxH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        dib = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!dib || !bits) {
            DeleteDC(hdc);
            hdc = nullptr;
            return false;
        }
        oldBmp = SelectObject(hdc, dib);

        const int sizes[3] = { 13, 15, 18 };
        const int weights[3] = { FW_NORMAL, FW_NORMAL, FW_SEMIBOLD };
        for (int i = 0; i < 3; ++i) {
            fonts[i] = CreateFontW(
                -sizes[i], 0, 0, 0, weights[i],
                FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS,
                L"Segoe UI"
            );
            HGDIOBJ prev = SelectObject(hdc, fonts[i]);
            TEXTMETRICW tm = {};
            if (GetTextMetricsW(hdc, &tm)) lineHeights[i] = (float)tm.tmHeight;
            SelectObject(hdc, prev);
        }

        SetTextColor(hdc, RGB(255, 255, 255));
        SetBkColor(hdc, RGB(0, 0, 0));
        SetBkMode(hdc, TRANSPARENT);
        return true;
    }

    void ReleaseTextures() {
        for (auto& e : entries) {
            if (e.tex) { e.tex->Release(); e.tex = nullptr; }
        }
        entries.clear();
    }

    void ReleaseAll() {
        ReleaseTextures();
        for (int i = 0; i < 3; ++i) {
            if (fonts[i]) { DeleteObject(fonts[i]); fonts[i] = nullptr; }
        }
        if (hdc) {
            if (oldBmp) { SelectObject(hdc, oldBmp); oldBmp = nullptr; }
            if (dib) { DeleteObject(dib); dib = nullptr; }
            DeleteDC(hdc);
            hdc = nullptr;
        }
        bits = nullptr;
    }

    const CachedText* GetOrCreate(IDirect3DDevice9* dev, int style, bool rtl, const wchar_t* text) {
        if (!dev || !text || !text[0]) return nullptr;
        if (!hdc && !InitGDI()) return nullptr;
        if (style < 0 || style > 2) style = FONT_BODY;

        ++tick;
        for (auto& e : entries) {
            if (e.style == style && e.rtl == rtl && e.text == text) {
                e.lastUsed = tick;
                return &e;
            }
        }

        HGDIOBJ oldFont = SelectObject(hdc, fonts[style]);
        UINT flags = DT_SINGLELINE | DT_NOPREFIX | (rtl ? DT_RTLREADING : 0);
        RECT rc = { 0, 0, 0, 0 };
        DrawTextW(hdc, text, -1, &rc, flags | DT_CALCRECT);

        int w = rc.right + 4;
        int h = rc.bottom + 2;
        if (w < 2) w = 2;
        if (w > kMaxW) w = kMaxW;
        if (h < 2) h = 2;
        if (h > kMaxH) h = kMaxH;

        uint32_t* pxBuf = (uint32_t*)bits;
        for (int row = 0; row < h; ++row) {
            memset(pxBuf + row * kMaxW, 0, (size_t)w * 4u);
        }

        RECT drawRc = { 1, 0, w, h };
        DrawTextW(hdc, text, -1, &drawRc, flags);
        SelectObject(hdc, oldFont);

        IDirect3DTexture9* tex = nullptr;
        if (FAILED(dev->CreateTexture((UINT)w, (UINT)h, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &tex, nullptr)) || !tex) {
            return nullptr;
        }
        D3DLOCKED_RECT lr = {};
        if (SUCCEEDED(tex->LockRect(0, &lr, nullptr, 0))) {
            uint8_t* dst = (uint8_t*)lr.pBits;
            for (int y = 0; y < h; ++y) {
                uint32_t* dstRow = (uint32_t*)(dst + y * lr.Pitch);
                const uint32_t* srcRow = pxBuf + y * kMaxW;
                for (int x = 0; x < w; ++x) {
                    uint32_t px = srcRow[x];
                    uint8_t r = (px >> 16) & 0xFF;
                    uint8_t g = (px >> 8) & 0xFF;
                    uint8_t b = px & 0xFF;
                    uint8_t lum = (uint8_t)((r * 77 + g * 150 + b * 29) >> 8);
                    dstRow[x] = ((uint32_t)lum << 24) | 0x00FFFFFFu;
                }
            }
            tex->UnlockRect(0);
        }

        if (entries.size() >= kMaxEntries) {
            size_t oldestIdx = 0;
            uint64_t oldestTick = entries[0].lastUsed;
            for (size_t i = 1; i < entries.size(); ++i) {
                if (entries[i].lastUsed < oldestTick) {
                    oldestTick = entries[i].lastUsed;
                    oldestIdx = i;
                }
            }
            if (entries[oldestIdx].tex) entries[oldestIdx].tex->Release();
            entries[oldestIdx] = { style, rtl, std::wstring(text), tex, w, h, tick };
            return &entries[oldestIdx];
        }

        entries.push_back({ style, rtl, std::wstring(text), tex, w, h, tick });
        return &entries.back();
    }
};

static UnicodeTextCache g_textCache;
static IDirect3DStateBlock9* g_stateBlock = nullptr;

// Postcycle D3D9 Pixel Shader resources
static IDirect3DPixelShader9* g_postPS = nullptr;
static IDirect3DTexture9*     g_postCopyTex = nullptr;
static UINT                   g_postTexW = 0;
static UINT                   g_postTexH = 0;
static D3DFORMAT              g_postTexFmt = D3DFMT_UNKNOWN;
static bool                   g_postShaderTried = false;

static const char* kPostcycleHLSL =
    "sampler2D s0 : register(s0);\n"
    "float4 cTint : register(c0);   // r, g, b, brightness\n"
    "float4 cGrade : register(c1);  // contrast, saturation, vignette, 0\n"
    "float4 main(float2 uv : TEXCOORD0) : COLOR0 {\n"
    "    float4 col = tex2D(s0, uv);\n"
    "    float3 c = col.rgb * cTint.rgb + cTint.a;\n"
    "    c = (c - 0.5) * cGrade.x + 0.5;\n"
    "    float luma = dot(c, float3(0.299, 0.587, 0.114));\n"
    "    c = lerp(float3(luma, luma, luma), c, cGrade.y);\n"
    "    float2 d = uv - 0.5;\n"
    "    float v = saturate(1.0 - dot(d, d) * 2.4 * cGrade.z);\n"
    "    c *= v;\n"
    "    return float4(saturate(c), 1.0);\n"
    "}\n";

// Mouse state
static float g_mouseX = -1.0f;
static float g_mouseY = -1.0f;
static bool  g_mouseDown = false;
static bool  g_prevAsyncLButton = false;
static bool  g_mouseClicked = false;
static int   g_draggingSliderId = -1;

// Panel geometry
static float g_winX = 44.0f;
static float g_winY = 36.0f;
static constexpr float g_winW = 560.0f;
static constexpr float g_winH = 590.0f;
static bool  g_draggingWin = false;
static float g_dragOffX = 0.0f;
static float g_dragOffY = 0.0f;

static void ReleasePostcycleResources() {
    if (g_postCopyTex) { g_postCopyTex->Release(); g_postCopyTex = nullptr; }
    if (g_postPS) { g_postPS->Release(); g_postPS = nullptr; }
    g_postTexW = 0;
    g_postTexH = 0;
    g_postTexFmt = D3DFMT_UNKNOWN;
    g_postShaderTried = false;
}

static bool EnsurePostcycleShader(IDirect3DDevice9* dev) {
    if (g_postPS) return true;
    if (g_postShaderTried) return false;
    g_postShaderTried = true;

    HMODULE comp = LoadLibraryA("d3dcompiler_47.dll");
    if (!comp) comp = LoadLibraryA("d3dcompiler_43.dll");
    if (!comp) {
        ModLog("Postcycle shader: d3dcompiler not found");
        return false;
    }
    using FnD3DCompile = HRESULT(WINAPI*)(LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO*, ID3DInclude*,
                                          LPCSTR, LPCSTR, UINT, UINT, ID3DBlob**, ID3DBlob**);
    auto fnCompile = (FnD3DCompile)GetProcAddress(comp, "D3DCompile");
    if (!fnCompile) return false;

    ID3DBlob* code = nullptr;
    ID3DBlob* err = nullptr;
    HRESULT hr = fnCompile(kPostcycleHLSL, strlen(kPostcycleHLSL), "postcycle", nullptr, nullptr,
                           "main", "ps_2_0", 0, 0, &code, &err);
    if (err) err->Release();
    if (FAILED(hr) || !code) {
        ModLog("Postcycle shader compile failed hr=0x%08X", hr);
        return false;
    }
    hr = dev->CreatePixelShader((const DWORD*)code->GetBufferPointer(), &g_postPS);
    code->Release();
    if (SUCCEEDED(hr) && g_postPS) {
        ModLog("Postcycle pixel shader compiled cleanly");
        return true;
    }
    return false;
}

static void ApplyPostcyclePass(IDirect3DDevice9* dev) {
    if (!Mod::g_Cfg.post.enabled) return;
    if (!EnsurePostcycleShader(dev)) return;

    IDirect3DSurface9* backBuf = nullptr;
    if (FAILED(dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuf)) || !backBuf) return;

    D3DSURFACE_DESC desc = {};
    if (FAILED(backBuf->GetDesc(&desc))) {
        backBuf->Release();
        return;
    }

    if (!g_postCopyTex || g_postTexW != desc.Width || g_postTexH != desc.Height || g_postTexFmt != desc.Format) {
        if (g_postCopyTex) { g_postCopyTex->Release(); g_postCopyTex = nullptr; }
        HRESULT hr = dev->CreateTexture(desc.Width, desc.Height, 1, D3DUSAGE_RENDERTARGET, desc.Format, D3DPOOL_DEFAULT, &g_postCopyTex, nullptr);
        if (FAILED(hr) || !g_postCopyTex) {
            backBuf->Release();
            return;
        }
        g_postTexW = desc.Width;
        g_postTexH = desc.Height;
        g_postTexFmt = desc.Format;
    }

    IDirect3DSurface9* texSurf = nullptr;
    if (SUCCEEDED(g_postCopyTex->GetSurfaceLevel(0, &texSurf)) && texSurf) {
        if (SUCCEEDED(dev->StretchRect(backBuf, nullptr, texSurf, nullptr, D3DTEXF_NONE))) {
            const auto& p = Mod::g_Cfg.post;
            float c0[4] = { p.red, p.green, p.blue, p.brightness };
            float c1[4] = { p.contrast, p.saturation, p.vignette, 0.0f };

            dev->SetRenderState(D3DRS_ZENABLE, FALSE);
            dev->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
            dev->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
            dev->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
            dev->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
            dev->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);

            dev->SetVertexShader(nullptr);
            dev->SetPixelShader(g_postPS);
            dev->SetPixelShaderConstantF(0, c0, 1);
            dev->SetPixelShaderConstantF(1, c1, 1);
            dev->SetTexture(0, g_postCopyTex);
            dev->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
            dev->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            dev->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
            dev->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

            float w = (float)desc.Width;
            float h = (float)desc.Height;
            TexVertex2D quad[4] = {
                { -0.5f,     -0.5f,     0.0f, 1.0f, 0xFFFFFFFF, 0.0f, 0.0f },
                { w - 0.5f,  -0.5f,     0.0f, 1.0f, 0xFFFFFFFF, 1.0f, 0.0f },
                { -0.5f,     h - 0.5f,  0.0f, 1.0f, 0xFFFFFFFF, 0.0f, 1.0f },
                { w - 0.5f,  h - 0.5f,  0.0f, 1.0f, 0xFFFFFFFF, 1.0f, 1.0f },
            };
            dev->SetFVF(kFVFTex2D);
            dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(TexVertex2D));
            dev->SetPixelShader(nullptr);
            dev->SetTexture(0, nullptr);
        }
        texSurf->Release();
    }
    backBuf->Release();
}

static void DrawRect(IDirect3DDevice9* dev, float x, float y, float w, float h, DWORD color) {
    Vertex2D v[4] = {
        { x,     y,     0.0f, 1.0f, color },
        { x + w, y,     0.0f, 1.0f, color },
        { x,     y + h, 0.0f, 1.0f, color },
        { x + w, y + h, 0.0f, 1.0f, color },
    };
    dev->SetTexture(0, nullptr);
    dev->SetFVF(kFVF2D);
    dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, v, sizeof(Vertex2D));
}

static void DrawBorder(IDirect3DDevice9* dev, float x, float y, float w, float h, DWORD color) {
    DrawRect(dev, x, y, w, 1.0f, color);
    DrawRect(dev, x, y + h - 1.0f, w, 1.0f, color);
    DrawRect(dev, x, y, 1.0f, h, color);
    DrawRect(dev, x + w - 1.0f, y, 1.0f, h, color);
}

static std::wstring Utf8ToWide(const char* s) {
    if (!s || !s[0]) return L"";
    int n = MultiByteToWideChar(CP_UTF8, 0, s, -1, nullptr, 0);
    if (n <= 1) return L"";
    std::wstring w(n - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s, -1, &w[0], n);
    return w;
}

static float MeasureTextW(IDirect3DDevice9* dev, int style, const wchar_t* text, bool rtl = false) {
    const CachedText* ct = g_textCache.GetOrCreate(dev, style, rtl, text);
    return ct ? (float)ct->w : 0.0f;
}

static void DrawTextWStr(IDirect3DDevice9* dev, int style, float x, float y, DWORD color, const wchar_t* text, bool rtl = false) {
    const CachedText* ct = g_textCache.GetOrCreate(dev, style, rtl, text);
    if (!ct || !ct->tex) return;
    float x0 = floorf(x) - 0.5f;
    float y0 = floorf(y) - 0.5f;
    float x1 = x0 + (float)ct->w;
    float y1 = y0 + (float)ct->h;
    TexVertex2D quad[4] = {
        { x0, y0, 0.0f, 1.0f, color, 0.0f, 0.0f },
        { x1, y0, 0.0f, 1.0f, color, 1.0f, 0.0f },
        { x0, y1, 0.0f, 1.0f, color, 0.0f, 1.0f },
        { x1, y1, 0.0f, 1.0f, color, 1.0f, 1.0f },
    };
    dev->SetTexture(0, ct->tex);
    dev->SetFVF(kFVFTex2D);
    dev->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(TexVertex2D));
}

static void DrawTextWRight(IDirect3DDevice9* dev, int style, float rightX, float y, DWORD color, const wchar_t* text, bool rtl = false) {
    float w = MeasureTextW(dev, style, text, rtl);
    DrawTextWStr(dev, style, rightX - w, y, color, text, rtl);
}

static void DrawTextStr(IDirect3DDevice9* dev, int style, float x, float y, DWORD color, const char* text) {
    std::wstring w = Utf8ToWide(text);
    DrawTextWStr(dev, style, x, y, color, w.c_str(), false);
}

static void DrawTextRight(IDirect3DDevice9* dev, int style, float rightX, float y, DWORD color, const char* text) {
    std::wstring w = Utf8ToWide(text);
    DrawTextWRight(dev, style, rightX, y, color, w.c_str(), false);
}

static float MeasureTextA(IDirect3DDevice9* dev, int style, const char* text) {
    std::wstring w = Utf8ToWide(text);
    return MeasureTextW(dev, style, w.c_str(), false);
}

static bool InRect(float mx, float my, float x, float y, float w, float h) {
    return mx >= x && mx <= x + w && my >= y && my <= y + h;
}

static void OpenUrl(const char* url) {
    ShellExecuteA(nullptr, "open", url, nullptr, nullptr, SW_SHOWNORMAL);
    ModLog("Opened URL: %s", url);
}

static bool CaptureBackBufferPNG(IDirect3DDevice9* dev) {
    IDirect3DSurface9* backBuf = nullptr;
    if (FAILED(dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuf)) || !backBuf) return false;

    D3DSURFACE_DESC desc = {};
    if (FAILED(backBuf->GetDesc(&desc))) { backBuf->Release(); return false; }

    IDirect3DSurface9* sysSurf = nullptr;
    HRESULT hr = dev->CreateOffscreenPlainSurface(desc.Width, desc.Height, desc.Format, D3DPOOL_SYSTEMMEM, &sysSurf, nullptr);
    if (FAILED(hr) || !sysSurf) { backBuf->Release(); return false; }

    hr = dev->GetRenderTargetData(backBuf, sysSurf);
    backBuf->Release();
    if (FAILED(hr)) { sysSurf->Release(); return false; }

    D3DLOCKED_RECT lr = {};
    if (FAILED(sysSurf->LockRect(&lr, nullptr, D3DLOCK_READONLY))) { sysSurf->Release(); return false; }

    wchar_t dir[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, dir, MAX_PATH);
    wchar_t* slash = wcsrchr(dir, L'\\');
    if (slash) *(slash + 1) = L'\0';
    wcscat_s(dir, L"Screenshots");
    CreateDirectoryW(dir, nullptr);

    SYSTEMTIME st = {};
    GetLocalTime(&st);
    wchar_t filePath[MAX_PATH] = {};
    swprintf_s(filePath, L"%s\\Prototype2_%04d%02d%02d_%02d%02d%02d_%03d.png",
        dir, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);

    const UINT w = desc.Width;
    const UINT h = desc.Height;
    std::vector<uint8_t> bgra((size_t)w * (size_t)h * 4u);

    for (UINT y = 0; y < h; ++y) {
        const uint8_t* srcRow = (const uint8_t*)lr.pBits + (size_t)y * (size_t)lr.Pitch;
        uint8_t* dstRow = bgra.data() + (size_t)y * (size_t)w * 4u;
        if (desc.Format == D3DFMT_A8R8G8B8 || desc.Format == D3DFMT_X8R8G8B8) {
            for (UINT x = 0; x < w; ++x) {
                dstRow[x * 4 + 0] = srcRow[x * 4 + 0];
                dstRow[x * 4 + 1] = srcRow[x * 4 + 1];
                dstRow[x * 4 + 2] = srcRow[x * 4 + 2];
                dstRow[x * 4 + 3] = 255;
            }
        } else {
            memcpy(dstRow, srcRow, (size_t)w * 4u);
        }
    }
    sysSurf->UnlockRect();
    sysSurf->Release();

    bool saved = false;
    HRESULT coHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    IWICImagingFactory* factory = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) && factory) {
        IWICStream* stream = nullptr;
        if (SUCCEEDED(factory->CreateStream(&stream)) && stream) {
            if (SUCCEEDED(stream->InitializeFromFilename(filePath, GENERIC_WRITE))) {
                IWICBitmapEncoder* encoder = nullptr;
                if (SUCCEEDED(factory->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder)) && encoder) {
                    if (SUCCEEDED(encoder->Initialize(stream, WICBitmapEncoderNoCache))) {
                        IWICBitmapFrameEncode* frame = nullptr;
                        if (SUCCEEDED(encoder->CreateNewFrame(&frame, nullptr)) && frame) {
                            if (SUCCEEDED(frame->Initialize(nullptr))) {
                                frame->SetSize(w, h);
                                WICPixelFormatGUID fmt = GUID_WICPixelFormat32bppBGRA;
                                frame->SetPixelFormat(&fmt);
                                UINT stride = w * 4u;
                                if (SUCCEEDED(frame->WritePixels(h, stride, stride * h, bgra.data()))) {
                                    if (SUCCEEDED(frame->Commit()) && SUCCEEDED(encoder->Commit())) saved = true;
                                }
                            }
                            frame->Release();
                        }
                    }
                    encoder->Release();
                }
            }
            stream->Release();
        }
        factory->Release();
    }
    if (coHr == S_OK || coHr == S_FALSE) CoUninitialize();

    if (saved) {
        ++Mod::g_Status.screenshotsSaved;
        char utf8Path[MAX_PATH] = {};
        WideCharToMultiByte(CP_UTF8, 0, filePath, -1, utf8Path, MAX_PATH, nullptr, nullptr);
        ModLog("Saved PNG screenshot: %s", utf8Path);
        Mod::NotifyStatus("Saved PNG to Screenshots folder", 2.2f);
    } else {
        ModLog("Screenshot failed: WIC PNG encode error");
        Mod::NotifyStatus("PNG capture failed (check log)", 2.2f);
    }
    return saved;
}

static bool CreateDeviceResources(IDirect3DDevice9* dev) {
    if (!dev) return false;
    bool ok = g_textCache.InitGDI();
    if (!g_stateBlock) dev->CreateStateBlock(D3DSBT_ALL, &g_stateBlock);
    return ok;
}

bool Init(IDirect3DDevice9* device) {
    bool ok = CreateDeviceResources(device);
    ModLog("Overlay initialized (unicode_gdi=%d)", ok ? 1 : 0);
    return ok;
}

void OnLostDevice() {
    ReleasePostcycleResources();
    if (g_stateBlock) { g_stateBlock->Release(); g_stateBlock = nullptr; }
    g_textCache.ReleaseTextures();
}

void OnResetDevice(IDirect3DDevice9* device) {
    CreateDeviceResources(device);
}

void Shutdown() {
    OnLostDevice();
    g_textCache.ReleaseAll();
}

static void DrawToggleRowW(IDirect3DDevice9* dev, int idx, float x, float y, float w, const wchar_t* label, const char* keyTag, bool* val, void(*onChange)(bool) = nullptr) {
    const float h = 34.0f;
    bool rtl = I18n::IsRTL(Mod::g_Cfg.language);
    bool hover = InRect(g_mouseX, g_mouseY, x, y, w, h);
    bool selected = (Mod::g_Cfg.selectedIndex == idx);
    if (hover && g_mouseClicked) {
        Mod::g_Cfg.selectedIndex = idx;
        bool next = !(*val);
        if (onChange) onChange(next);
        else *val = next;
    }

    DrawRect(dev, x, y, w, h, (hover || selected) ? colBgCardHover : colBgCard);
    DrawBorder(dev, x, y, w, h, selected ? colAccent : colBorder);
    DrawTextWStr(dev, FONT_BODY, x + 12.0f, y + 9.0f, colText, label, rtl);
    if (keyTag && keyTag[0]) {
        float lw = MeasureTextW(dev, FONT_BODY, label, rtl);
        DrawTextStr(dev, FONT_SMALL, x + 12.0f + lw + 8.0f, y + 10.0f, colTextMuted, keyTag);
    }

    const float pillW = 52.0f;
    const float pillH = 20.0f;
    float px = x + w - pillW - 10.0f;
    float py = y + (h - pillH) * 0.5f;
    DrawRect(dev, px, py, pillW, pillH, *val ? colOnBg : colOffBg);
    DrawBorder(dev, px, py, pillW, pillH, *val ? colOn : colBorderStrong);
    const char* txt = *val ? "ON" : "OFF";
    float tw = MeasureTextA(dev, FONT_SMALL, txt);
    DrawTextStr(dev, FONT_SMALL, px + (pillW - tw) * 0.5f, py + 3.0f, *val ? colOn : colOff, txt);
}

static bool DrawSliderRowW(IDirect3DDevice9* dev, int idx, int sliderId, float x, float y, float w, const wchar_t* label, float* val, float minV, float maxV, const char* fmt, float h = 44.0f) {
    bool rtl = I18n::IsRTL(Mod::g_Cfg.language);
    bool hover = InRect(g_mouseX, g_mouseY, x, y, w, h);
    bool selected = (Mod::g_Cfg.selectedIndex == idx);
    bool changed = false;

    float barX = x + 12.0f;
    float barW = w - 24.0f;
    float barY = y + h - 14.0f;
    float barH = 7.0f;

    if (hover && g_mouseClicked) {
        Mod::g_Cfg.selectedIndex = idx;
        if (InRect(g_mouseX, g_mouseY, barX - 4.0f, barY - 8.0f, barW + 8.0f, barH + 16.0f)) {
            g_draggingSliderId = sliderId;
        }
    }
    if (g_draggingSliderId == sliderId) {
        if (g_mouseDown) {
            float t = (g_mouseX - barX) / barW;
            if (t < 0.0f) t = 0.0f;
            if (t > 1.0f) t = 1.0f;
            float newVal = minV + t * (maxV - minV);
            if (fabsf(newVal - *val) > 0.0005f) {
                *val = newVal;
                changed = true;
            }
        } else {
            g_draggingSliderId = -1;
        }
    }

    DrawRect(dev, x, y, w, h, (hover || selected) ? colBgCardHover : colBgCard);
    DrawBorder(dev, x, y, w, h, selected ? colAccent : colBorder);

    DrawTextWStr(dev, FONT_SMALL, x + 12.0f, y + 6.0f, colText, label, rtl);
    char valBuf[32];
    sprintf_s(valBuf, fmt, *val);
    DrawTextRight(dev, FONT_SMALL, x + w - 12.0f, y + 6.0f, colAccent, valBuf);

    float t = (*val - minV) / (maxV - minV);
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;

    DrawRect(dev, barX, barY, barW, barH, colBgTrack);
    DrawRect(dev, barX, barY, barW * t, barH, colAccent);
    DrawBorder(dev, barX, barY, barW, barH, colBorder);

    float knobX = barX + barW * t - 3.0f;
    DrawRect(dev, knobX, barY - 2.0f, 6.0f, barH + 4.0f, colText);
    return changed;
}

static bool DrawButtonRowW(IDirect3DDevice9* dev, int idx, float x, float y, float w, float h, const wchar_t* label, bool accent = false) {
    bool rtl = I18n::IsRTL(Mod::g_Cfg.language);
    bool hover = InRect(g_mouseX, g_mouseY, x, y, w, h);
    bool selected = (idx >= 0 && Mod::g_Cfg.selectedIndex == idx);
    bool pressed = hover && g_mouseClicked;
    if (pressed && idx >= 0) Mod::g_Cfg.selectedIndex = idx;

    DWORD bg = accent
        ? (hover ? D3DCOLOR_ARGB(120, 56, 189, 248) : colAccentDim)
        : ((hover || selected) ? colBgCardHover : colBgCard);
    DWORD bd = (accent || selected || hover) ? colAccent : colBorder;

    DrawRect(dev, x, y, w, h, bg);
    DrawBorder(dev, x, y, w, h, bd);
    float tw = MeasureTextW(dev, FONT_SMALL, label, rtl);
    DrawTextWStr(dev, FONT_SMALL, x + (w - tw) * 0.5f, y + (h - g_textCache.lineHeights[FONT_SMALL]) * 0.5f, colText, label, rtl);
    return pressed;
}

static void SetupRenderState(IDirect3DDevice9* dev) {
    dev->SetRenderState(D3DRS_ZENABLE, FALSE);
    dev->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    dev->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    dev->SetRenderState(D3DRS_LIGHTING, FALSE);
    dev->SetRenderState(D3DRS_FOGENABLE, FALSE);
    dev->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    dev->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    dev->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    dev->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    dev->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, FALSE);
    dev->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
    dev->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE);
    dev->SetRenderState(D3DRS_COLORWRITEENABLE, 0x0F);

    dev->SetPixelShader(nullptr);
    dev->SetVertexShader(nullptr);

    dev->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    dev->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    dev->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    dev->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    dev->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    dev->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    dev->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    dev->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

    dev->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    dev->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    dev->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    dev->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
}

static void RenderMenu(IDirect3DDevice9* dev) {
    const int lang = Mod::g_Cfg.language;
    const bool rtl = I18n::IsRTL(lang);
    const float x = g_winX;
    const float y = g_winY;
    const float w = g_winW;
    const float h = g_winH;
    const float headerH = 64.0f;

    // Header language cycle button rect
    const float langBtnW = 42.0f;
    const float langBtnH = 22.0f;
    const float langBtnX = x + w - 188.0f;
    const float langBtnY = y + 10.0f;
    bool hoverLang = InRect(g_mouseX, g_mouseY, langBtnX, langBtnY, langBtnW, langBtnH);

    bool inHeader = InRect(g_mouseX, g_mouseY, x, y, w, headerH);
    if (inHeader && !hoverLang && g_mouseClicked) {
        g_draggingWin = true;
        g_dragOffX = g_mouseX - g_winX;
        g_dragOffY = g_mouseY - g_winY;
    }
    if (g_draggingWin) {
        if (g_mouseDown) {
            g_winX = g_mouseX - g_dragOffX;
            g_winY = g_mouseY - g_dragOffY;
            if (g_winX < 8.0f) g_winX = 8.0f;
            if (g_winY < 8.0f) g_winY = 8.0f;
        } else {
            g_draggingWin = false;
        }
    }

    DrawRect(dev, x, y, w, h, colBgPanel);
    DrawBorder(dev, x, y, w, h, colBorder);

    // Header / title bar
    DrawRect(dev, x + 1.0f, y + 1.0f, w - 2.0f, headerH, colBgHeader);
    DrawRect(dev, x + 1.0f, y + headerH, w - 2.0f, 1.0f, colBorder);
    DrawRect(dev, x + 1.0f, y + 1.0f, 3.0f, headerH - 1.0f, colAccent);

    DrawTextWStr(dev, FONT_TITLE, x + 16.0f, y + 10.0f, colText, I18n::Tr(lang, I18n::S_TITLE), rtl);
    DrawTextStr(dev, FONT_SMALL, x + 16.0f, y + 38.0f, colTextMuted, "[F5/Ins] Menu  [F7] Car/Tank  [F11] Photo  [F12] PNG");

    // Compact Language Switcher in header
    if (hoverLang && g_mouseClicked) {
        Mod::g_Cfg.language = (Mod::g_Cfg.language + 1) % I18n::LANG_COUNT;
    }
    DrawRect(dev, langBtnX, langBtnY, langBtnW, langBtnH, hoverLang ? colBgCardHover : colBgCard);
    DrawBorder(dev, langBtnX, langBtnY, langBtnW, langBtnH, hoverLang ? colAccent : colBorderStrong);
    const wchar_t* lCode = I18n::GetLangCode(Mod::g_Cfg.language);
    float lcw = MeasureTextW(dev, FONT_SMALL, lCode, false);
    DrawTextWStr(dev, FONT_SMALL, langBtnX + (langBtnW - lcw) * 0.5f, langBtnY + 4.0f, colAccent, lCode, false);

    // Stacked credit in title bar/header
    DrawTextRight(dev, FONT_SMALL, x + w - 14.0f, y + 8.0f,  colText,      "Made by sensin");
    DrawTextRight(dev, FONT_SMALL, x + w - 14.0f, y + 24.0f, colTextMuted, "Akasensin on github");
    DrawTextRight(dev, FONT_SMALL, x + w - 14.0f, y + 40.0f, colTextMuted, "itssensin on nexus mods");

    // Tabs (6 tabs)
    const I18n::StrId tabIds[6] = {
        I18n::S_TAB_PLAYER, I18n::S_TAB_WORLD, I18n::S_TAB_VEHICLE,
        I18n::S_TAB_CAMERA, I18n::S_TAB_POSTCYCLE, I18n::S_TAB_UPDATE
    };
    float tabY = y + headerH + 10.0f;
    float tabH = 28.0f;
    float pad = 14.0f;
    float gap = 5.0f;
    float tabW = (w - pad * 2.0f - gap * 5.0f) / 6.0f;

    for (int i = 0; i < 6; ++i) {
        float tx = x + pad + i * (tabW + gap);
        bool active = (Mod::g_Cfg.activeTab == i);
        bool hover = InRect(g_mouseX, g_mouseY, tx, tabY, tabW, tabH);
        if (hover && g_mouseClicked) {
            Mod::g_Cfg.activeTab = i;
            Mod::g_Cfg.selectedIndex = 0;
        }
        DrawRect(dev, tx, tabY, tabW, tabH, active ? colBgTabActive : (hover ? colBgCardHover : colBgCard));
        DrawBorder(dev, tx, tabY, tabW, tabH, active ? colAccent : colBorder);
        if (active) DrawRect(dev, tx + 1.0f, tabY + tabH - 2.0f, tabW - 2.0f, 2.0f, colAccent);
        const wchar_t* tLabel = I18n::Tr(lang, tabIds[i]);
        float tw = MeasureTextW(dev, FONT_SMALL, tLabel, rtl);
        DrawTextWStr(dev, FONT_SMALL, tx + (tabW - tw) * 0.5f, tabY + 7.0f, active ? colText : colTextMuted, tLabel, rtl);
    }

    float cx = x + pad;
    float cy = tabY + tabH + 12.0f;
    float cw = w - pad * 2.0f;

    if (Mod::g_Cfg.activeTab == 0) {
        DrawToggleRowW(dev, 0, cx, cy, cw, I18n::Tr(lang, I18n::S_GOD_MODE), "[F6]", &Mod::g_Cfg.godMode);
        cy += 42.0f;
        DrawSliderRowW(dev, 1, 1, cx, cy, cw, I18n::Tr(lang, I18n::S_JUMP_MULT), &Mod::g_Cfg.jumpMultiplier, 1.0f, 10.0f, "%.1fx");
        cy += 52.0f;
        DrawSliderRowW(dev, 2, 2, cx, cy, cw, I18n::Tr(lang, I18n::S_PUNCH_MULT), &Mod::g_Cfg.punchMultiplier, 1.0f, 25.0f, "%.1fx");
        cy += 56.0f;
        char statBuf[160];
        if (Mod::g_Status.playerValid) {
            sprintf_s(statBuf, "HP: %.0f/%.0f   Dmg: %s   Jump: %s   FOV: %s   TOD: %s",
                Mod::g_Status.playerHp, Mod::g_Status.playerMaxHp,
                Mod::g_Status.sendMsgHooked ? "OK" : "NO",
                Mod::g_Status.jumpHooked ? "OK" : "NO",
                Mod::g_Status.fovHooked ? "OK" : "NO",
                Mod::g_Status.todReady ? "OK" : "WAIT");
        } else {
            sprintf_s(statBuf, "Waiting for active gameplay session...");
        }
        DrawTextStr(dev, FONT_SMALL, cx + 2.0f, cy + 6.0f, colTextMuted, statBuf);
    } else if (Mod::g_Cfg.activeTab == 1) {
        DrawToggleRowW(dev, 0, cx, cy, cw, I18n::Tr(lang, I18n::S_NO_POLICE), "[F8]", &Mod::g_Cfg.noPolice);
        cy += 42.0f;
        DrawToggleRowW(dev, 1, cx, cy, cw, I18n::Tr(lang, I18n::S_NO_VEHICLES), "[F9]", &Mod::g_Cfg.noVehicles);
        cy += 48.0f;
        if (DrawSliderRowW(dev, 2, 20, cx, cy, cw, I18n::Tr(lang, I18n::S_TIME_OF_DAY), &Mod::g_Cfg.timeOfDay, 0.0f, 24.0f, "%.2f h")) {
            Mod::ApplyTimeOfDay(Mod::g_Cfg.timeOfDay);
        }
        cy += 52.0f;
        DrawToggleRowW(dev, 3, cx, cy, cw, I18n::Tr(lang, I18n::S_LOCK_TIME), "", &Mod::g_Cfg.lockTime, Mod::ApplyLockTime);
        cy += 42.0f;
        DrawSliderRowW(dev, 4, 21, cx, cy, cw, I18n::Tr(lang, I18n::S_TIME_SPEED), &Mod::g_Cfg.timeSpeed, 1.0f, 60.0f, "%.1fx");
        cy += 54.0f;
        char wBuf[160];
        sprintf_s(wBuf, "Vehicles: %d   Military: %d   TOD: %s",
            Mod::g_Status.activeVehiclesCount, Mod::g_Status.activeMilitaryCount,
            Mod::g_Status.todReady ? "Active" : "Waiting for world");
        DrawTextStr(dev, FONT_SMALL, cx + 2.0f, cy + 4.0f, colTextMuted, wBuf);
    } else if (Mod::g_Cfg.activeTab == 2) {
        DrawRect(dev, cx, cy, cw, 40.0f, colBgCard);
        DrawBorder(dev, cx, cy, cw, 40.0f, Mod::g_Status.inVehicle ? colAccent : colBorder);
        char vStat[128];
        if (Mod::g_Status.inVehicle) {
            sprintf_s(vStat, "Driving: %s   Speed: %.0f km/h",
                Mod::g_Status.isTank ? "Tank" : "Car / Vehicle", Mod::g_Status.speed * 3.6f);
        } else if (Mod::g_Status.nearbyFound) {
            sprintf_s(vStat, "Nearby: %s (%.1fm) - Press [F7] to enter",
                Mod::g_Status.nearbyIsTank ? "Tank" : "Car / Vehicle", Mod::g_Status.nearbyDist);
        } else {
            sprintf_s(vStat, "Status: On foot (approach any car or tank)");
        }
        DrawTextStr(dev, FONT_BODY, cx + 12.0f, cy + 11.0f, Mod::g_Status.inVehicle ? colAccent : colText, vStat);
        cy += 48.0f;

        if (DrawButtonRowW(dev, 0, cx, cy, cw, 34.0f,
            I18n::Tr(lang, Mod::g_Status.inVehicle ? I18n::S_EXIT_VEH_BTN : I18n::S_ENTER_VEH_BTN), true)) {
            Mod::ToggleVehicleControl();
        }
        cy += 42.0f;
        DrawSliderRowW(dev, 1, 3, cx, cy, cw, I18n::Tr(lang, I18n::S_CAR_SPEED), &Mod::g_Cfg.carMaxSpeed, 15.0f, 75.0f, "%.0f m/s");
        cy += 52.0f;
        DrawSliderRowW(dev, 2, 4, cx, cy, cw, I18n::Tr(lang, I18n::S_TANK_SPEED), &Mod::g_Cfg.tankMaxSpeed, 10.0f, 45.0f, "%.0f m/s");
        cy += 52.0f;
        DrawSliderRowW(dev, 3, 5, cx, cy, cw, I18n::Tr(lang, I18n::S_ENTER_RADIUS), &Mod::g_Cfg.enterVehicleRadius, 8.0f, 30.0f, "%.0f m");
        cy += 52.0f;
        DrawTextStr(dev, FONT_SMALL, cx + 2.0f, cy, colTextMuted, "W/S throttle, A/D steer, Space brake, Shift boost, F7 enter/exit");
    } else if (Mod::g_Cfg.activeTab == 3) {
        DrawToggleRowW(dev, 0, cx, cy, cw, I18n::Tr(lang, I18n::S_PHOTO_MODE), "[F11]", &Mod::g_Cfg.photoMode, Mod::SetPhotoMode);
        cy += 38.0f;
        DrawToggleRowW(dev, 1, cx, cy, cw, I18n::Tr(lang, I18n::S_WORLD_PAUSE), "", &Mod::g_Cfg.pauseWorld, Mod::SetPauseWorld);
        cy += 38.0f;
        DrawToggleRowW(dev, 2, cx, cy, cw, I18n::Tr(lang, I18n::S_DISABLE_HUD), "", &Mod::g_Cfg.hideHud, Mod::SetHideHud);
        cy += 38.0f;
        DrawToggleRowW(dev, 3, cx, cy, cw, I18n::Tr(lang, I18n::S_UNLOCK_FPS), "", &Mod::g_Cfg.unlockFps, Mod::SetUnlockFps);
        cy += 38.0f;
        DrawToggleRowW(dev, 4, cx, cy, cw, I18n::Tr(lang, I18n::S_FPS_CAMERA), "", &Mod::g_Cfg.fpsCamera, Mod::SetFpsCamera);
        cy += 38.0f;
        DrawToggleRowW(dev, 5, cx, cy, cw, I18n::Tr(lang, I18n::S_CUSTOM_FOV), "", &Mod::g_Cfg.customFov, [](bool en) {
            Mod::g_Cfg.customFov = en;
            Mod::ApplyLiveFOV();
        });
        cy += 38.0f;

        float halfW = (cw - 8.0f) * 0.5f;
        float rx = cx + halfW + 8.0f;

        if (DrawSliderRowW(dev, 6, 6, cx, cy, halfW, I18n::Tr(lang, I18n::S_FOV_DEG), &Mod::g_Cfg.fovDegrees, 45.0f, 120.0f, "%.0f deg", 42.0f)) {
            if (Mod::g_Cfg.customFov) Mod::ApplyLiveFOV();
        }
        DrawSliderRowW(dev, 7, 22, rx, cy, halfW, I18n::Tr(lang, I18n::S_CAM_LEFT_RIGHT), &Mod::g_Cfg.camOffsetX, -3.0f, 3.0f, "%+.2f m", 42.0f);
        cy += 47.0f;

        DrawSliderRowW(dev, 8, 23, cx, cy, halfW, I18n::Tr(lang, I18n::S_FPS_HEIGHT), &Mod::g_Cfg.fpsHeightOffset, 0.8f, 2.5f, "%.2f m", 42.0f);
        DrawSliderRowW(dev, 9, 24, rx, cy, halfW, I18n::Tr(lang, I18n::S_FPS_FORWARD), &Mod::g_Cfg.fpsForwardOffset, -0.5f, 1.0f, "%+.2f m", 42.0f);
        cy += 47.0f;

        DrawSliderRowW(dev, 10, 7, cx, cy, cw, I18n::Tr(lang, I18n::S_PHOTO_SPEED), &Mod::g_Cfg.photoCamSpeed, 4.0f, 60.0f, "%.0f m/s", 42.0f);
        cy += 47.0f;

        if (DrawButtonRowW(dev, 11, cx, cy, halfW, 30.0f, I18n::Tr(lang, I18n::S_CAPTURE_PNG), true)) {
            Mod::RequestScreenshot();
        }
        if (DrawButtonRowW(dev, 12, rx, cy, halfW, 30.0f, I18n::Tr(lang, I18n::S_RESET_CAMERA), false)) {
            Mod::ResetCameraSettings();
        }
        cy += 34.0f;
        DrawTextStr(dev, FONT_SMALL, cx + 2.0f, cy, colTextMuted, "Photo Cam: WASD move, Space/Ctrl up/down, RMB drag or Arrows look, Shift fast");
    } else if (Mod::g_Cfg.activeTab == 4) {
        // Postcycle / Color Editor tab
        auto& p = Mod::g_Cfg.post;
        DrawToggleRowW(dev, 0, cx, cy, cw, I18n::Tr(lang, I18n::S_POST_ENABLE), "", &p.enabled, [](bool en) {
            Mod::g_Cfg.post.enabled = en;
            Mod::ApplyEngineExposure();
        });
        cy += 40.0f;

        // Preset buttons row
        const I18n::StrId presetIds[6] = {
            I18n::S_PRESET_DEFAULT, I18n::S_PRESET_WARM, I18n::S_PRESET_NOIR,
            I18n::S_PRESET_COLD, I18n::S_PRESET_INFECTED, I18n::S_PRESET_VIVID
        };
        float pGap = 5.0f;
        float pW = (cw - pGap * 5.0f) / 6.0f;
        for (int i = 0; i < 6; ++i) {
            if (DrawButtonRowW(dev, -1, cx + i * (pW + pGap), cy, pW, 26.0f, I18n::Tr(lang, presetIds[i]), false)) {
                Mod::ApplyPostcyclePreset(i);
            }
        }
        cy += 32.0f;

        // Share Code Copy / Paste buttons row
        float halfW = (cw - 8.0f) * 0.5f;
        float rx = cx + halfW + 8.0f;
        if (DrawButtonRowW(dev, -1, cx, cy, halfW, 28.0f, I18n::Tr(lang, I18n::S_COPY_CODE), true)) {
            Mod::CopyPostcycleShareCode();
        }
        if (DrawButtonRowW(dev, -1, rx, cy, halfW, 28.0f, I18n::Tr(lang, I18n::S_PASTE_CODE), false)) {
            Mod::PastePostcycleShareCode();
        }
        cy += 36.0f;

        // 2-column compact sliders
        DrawSliderRowW(dev, 1, 10, cx, cy, halfW, I18n::Tr(lang, I18n::S_RED),        &p.red,        0.0f, 2.0f, "%.2f", 42.0f);
        DrawSliderRowW(dev, 2, 11, rx, cy, halfW, I18n::Tr(lang, I18n::S_BRIGHTNESS), &p.brightness, -0.5f, 0.5f, "%+.2f", 42.0f);
        cy += 48.0f;
        DrawSliderRowW(dev, 3, 12, cx, cy, halfW, I18n::Tr(lang, I18n::S_GREEN),      &p.green,      0.0f, 2.0f, "%.2f", 42.0f);
        DrawSliderRowW(dev, 4, 13, rx, cy, halfW, I18n::Tr(lang, I18n::S_CONTRAST),   &p.contrast,   0.5f, 2.0f, "%.2f", 42.0f);
        cy += 48.0f;
        DrawSliderRowW(dev, 5, 14, cx, cy, halfW, I18n::Tr(lang, I18n::S_BLUE),       &p.blue,       0.0f, 2.0f, "%.2f", 42.0f);
        DrawSliderRowW(dev, 6, 15, rx, cy, halfW, I18n::Tr(lang, I18n::S_SATURATION), &p.saturation, 0.0f, 2.0f, "%.2f", 42.0f);
        cy += 48.0f;
        DrawSliderRowW(dev, 7, 16, cx, cy, halfW, I18n::Tr(lang, I18n::S_VIGNETTE),   &p.vignette,   0.0f, 1.0f, "%.2f", 42.0f);
        if (DrawSliderRowW(dev, 8, 17, rx, cy, halfW, I18n::Tr(lang, I18n::S_EXPOSURE), &p.engineExposure, 0.2f, 3.0f, "%.2fx", 42.0f)) {
            Mod::ApplyEngineExposure();
        }
        cy += 50.0f;
        DrawTextStr(dev, FONT_SMALL, cx + 2.0f, cy, colTextMuted, "Share Code format: P2PC1:... (copied to / pasted from Windows clipboard)");
    } else if (Mod::g_Cfg.activeTab == 5) {
        // Mandatory Update tab
        DrawRect(dev, cx, cy, cw, 64.0f, colBgCard);
        DrawBorder(dev, cx, cy, cw, 64.0f, colBorder);
        DrawTextStr(dev, FONT_BODY, cx + 12.0f, cy + 12.0f, colText, "Sensin Prototype 2 Mod  v1.3.1");
        DrawTextStr(dev, FONT_SMALL, cx + 12.0f, cy + 36.0f, colTextMuted, "Native C++ proxy DLL (winmm.dll) - No Lua scripts required");
        cy += 76.0f;

        // Language selector row
        std::wstring langBtnTxt = std::wstring(I18n::Tr(lang, I18n::S_LANGUAGE)) + L": " + I18n::GetLangName(lang);
        if (DrawButtonRowW(dev, 0, cx, cy, cw, 34.0f, langBtnTxt.c_str(), false)) {
            Mod::g_Cfg.language = (Mod::g_Cfg.language + 1) % I18n::LANG_COUNT;
        }
        cy += 44.0f;

        const char* linkText = "Sensin links: https://bio.site/Sensin.mod";
        float lh = 34.0f;
        bool linkHover = InRect(g_mouseX, g_mouseY, cx, cy, cw, lh);
        if (linkHover && g_mouseClicked) OpenUrl("https://bio.site/Sensin.mod");
        DrawRect(dev, cx, cy, cw, lh, linkHover ? colBgCardHover : colBgCard);
        DrawBorder(dev, cx, cy, cw, lh, linkHover ? colAccent : colBorder);
        DrawTextStr(dev, FONT_BODY, cx + 12.0f, cy + 9.0f, colLink, linkText);
        cy += 44.0f;

        if (DrawButtonRowW(dev, 1, cx, cy, cw, 38.0f, I18n::Tr(lang, I18n::S_UPDATE_MOD), true)) {
            OpenUrl("https://www.nexusmods.com/profile/Itssensin/mods");
        }
        cy += 46.0f;

        if (DrawButtonRowW(dev, 2, cx, cy, cw, 38.0f, I18n::Tr(lang, I18n::S_GITHUB), false)) {
            OpenUrl("https://github.com/akaSensin");
        }
        cy += 50.0f;
        DrawTextStr(dev, FONT_SMALL, cx + 2.0f, cy, colTextMuted, "Report bugs on Nexus Mods with SensinPrototype2Mod.log attached.");
    }

    // Footer status line
    DrawRect(dev, x + 1.0f, y + h - 26.0f, w - 2.0f, 1.0f, colBorder);
    DrawRect(dev, x + 1.0f, y + h - 25.0f, w - 2.0f, 24.0f, colBgHeader);
    DrawTextStr(dev, FONT_SMALL, x + 12.0f, y + h - 20.0f, colTextMuted, "Mouse or Arrows/Enter  |  1-6 / Q/E Switch Tab  |  Esc Close");
}

static void RenderPrompts(IDirect3DDevice9* dev, float screenW, float screenH) {
    if (Mod::g_Cfg.hideHud && !Mod::g_Cfg.menuOpen) {
        // Keep screenshots and Hide HUD clean
    } else if (Mod::g_Status.inVehicle || Mod::g_Status.nearbyFound) {
        char buf[128];
        if (Mod::g_Status.inVehicle) {
            sprintf_s(buf, "%s  |  %.0f km/h  |  [W/A/S/D] Drive  [Space] Brake  [Shift] Boost  [F7] Exit",
                Mod::g_Status.isTank ? "Tank" : "Car", Mod::g_Status.speed * 3.6f);
        } else {
            sprintf_s(buf, "[F7] Enter %s  (%.1fm)",
                Mod::g_Status.nearbyIsTank ? "Tank" : "Car", Mod::g_Status.nearbyDist);
        }
        float tw = MeasureTextA(dev, FONT_BODY, buf);
        float pw = tw + 28.0f;
        float ph = 30.0f;
        float px = (screenW - pw) * 0.5f;
        float py = screenH - 72.0f;
        DrawRect(dev, px, py, pw, ph, colToastBg);
        DrawBorder(dev, px, py, pw, ph, Mod::g_Status.inVehicle ? colAccent : colBorderStrong);
        DrawTextStr(dev, FONT_BODY, px + 14.0f, py + 7.0f, colText, buf);
    }

    float alpha = 0.0f;
    const char* notif = Mod::GetNotification(&alpha);
    if (notif && alpha > 0.02f) {
        DWORD aBg = (DWORD)(alpha * 232.0f) << 24;
        DWORD aTx = (DWORD)(alpha * 255.0f) << 24;
        float tw = MeasureTextA(dev, FONT_BODY, notif);
        float pw = tw + 26.0f;
        float ph = 28.0f;
        float px = (screenW - pw) * 0.5f;
        float py = 26.0f;
        DrawRect(dev, px, py, pw, ph, aBg | 0x0E0F12);
        DrawBorder(dev, px, py, pw, ph, aTx | 0x38BDF8);
        DrawTextStr(dev, FONT_BODY, px + 13.0f, py + 6.0f, aTx | 0xF4F4F5, notif);
    }
}

void Render(IDirect3DDevice9* device, HWND gameHwnd) {
    if (!device) return;

    float notifAlpha = 0.0f;
    const char* notif = Mod::GetNotification(&notifAlpha);
    const bool hasPrompt = (!Mod::g_Cfg.hideHud || Mod::g_Cfg.menuOpen) && (Mod::g_Status.inVehicle || Mod::g_Status.nearbyFound);
    const bool hasNotif = (notif && notifAlpha > 0.02f);
    if (!Mod::g_Cfg.post.enabled && !Mod::g_Status.screenshotPending && !Mod::g_Cfg.menuOpen && !hasPrompt && !hasNotif) {
        g_prevAsyncLButton = false;
        g_mouseDown = false;
        g_draggingWin = false;
        g_draggingSliderId = -1;
        g_mouseClicked = false;
        return;
    }

    if (!g_textCache.hdc) CreateDeviceResources(device);

    D3DVIEWPORT9 vp = {};
    if (FAILED(device->GetViewport(&vp))) return;

    if (g_stateBlock) g_stateBlock->Capture();

    // 1. Apply Postcycle Color Grading BEFORE PNG capture and BEFORE mod UI
    ApplyPostcyclePass(device);

    // 2. Capture clean PNG screenshot (includes Postcycle, excludes mod UI/cursor)
    if (Mod::g_Status.screenshotPending) {
        Mod::g_Status.screenshotPending = false;
        CaptureBackBufferPNG(device);
        if (g_stateBlock) g_stateBlock->Apply();
        return;
    }

    if (Mod::g_Cfg.menuOpen) {
        ClipCursor(nullptr);
        if (gameHwnd && IsWindow(gameHwnd)) {
            POINT pt = {};
            if (GetCursorPos(&pt) && ScreenToClient(gameHwnd, &pt)) {
                RECT rc = {};
                if (GetClientRect(gameHwnd, &rc) && rc.right > 0 && rc.bottom > 0) {
                    g_mouseX = (float)pt.x * ((float)vp.Width / (float)rc.right);
                    g_mouseY = (float)pt.y * ((float)vp.Height / (float)rc.bottom);
                } else {
                    g_mouseX = (float)pt.x;
                    g_mouseY = (float)pt.y;
                }
            }
            if (GetForegroundWindow() == gameHwnd) {
                bool lbtn = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
                if (lbtn && !g_prevAsyncLButton) g_mouseClicked = true;
                g_mouseDown = lbtn;
                if (!lbtn) {
                    g_draggingWin = false;
                    g_draggingSliderId = -1;
                }
                g_prevAsyncLButton = lbtn;
            }
        }
    } else {
        g_prevAsyncLButton = false;
        g_mouseDown = false;
        g_draggingWin = false;
        g_draggingSliderId = -1;
    }

    SetupRenderState(device);

    RenderPrompts(device, (float)vp.Width, (float)vp.Height);
    if (Mod::g_Cfg.menuOpen) {
        RenderMenu(device);
        if (g_mouseX >= 0.0f && g_mouseY >= 0.0f) {
            Vertex2D cur[3] = {
                { g_mouseX,         g_mouseY,         0.0f, 1.0f, colText },
                { g_mouseX + 12.0f, g_mouseY + 8.0f,  0.0f, 1.0f, colAccent },
                { g_mouseX + 3.0f,  g_mouseY + 14.0f, 0.0f, 1.0f, colText },
            };
            device->SetTexture(0, nullptr);
            device->SetFVF(kFVF2D);
            device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1, cur, sizeof(Vertex2D));
        }
    }

    g_mouseClicked = false;

    if (g_stateBlock) g_stateBlock->Apply();
}

static void HandleMenuKey(WPARAM vk) {
    auto& cfg = Mod::g_Cfg;
    if (vk == VK_ESCAPE) { cfg.menuOpen = false; return; }
    if (vk == 'Q') { cfg.activeTab = (cfg.activeTab + 5) % 6; cfg.selectedIndex = 0; return; }
    if (vk == 'E' || vk == VK_TAB) { cfg.activeTab = (cfg.activeTab + 1) % 6; cfg.selectedIndex = 0; return; }
    if (vk >= '1' && vk <= '6') { cfg.activeTab = (int)(vk - '1'); cfg.selectedIndex = 0; return; }

    int maxIdx = 2;
    if (cfg.activeTab == 1) maxIdx = 4;
    else if (cfg.activeTab == 2) maxIdx = 3;
    else if (cfg.activeTab == 3) maxIdx = 12;
    else if (cfg.activeTab == 4) maxIdx = 8;
    else if (cfg.activeTab == 5) maxIdx = 2;

    if (vk == VK_DOWN) { cfg.selectedIndex = (cfg.selectedIndex + 1) % (maxIdx + 1); return; }
    if (vk == VK_UP) { cfg.selectedIndex = (cfg.selectedIndex + maxIdx) % (maxIdx + 1); return; }

    float dir = (vk == VK_RIGHT) ? 1.0f : (vk == VK_LEFT ? -1.0f : 0.0f);
    if (dir != 0.0f) {
        if (cfg.activeTab == 0) {
            if (cfg.selectedIndex == 1) cfg.jumpMultiplier = fmaxf(1.0f, fminf(10.0f, cfg.jumpMultiplier + dir * 0.5f));
            else if (cfg.selectedIndex == 2) cfg.punchMultiplier = fmaxf(1.0f, fminf(25.0f, cfg.punchMultiplier + dir * 1.0f));
        } else if (cfg.activeTab == 1) {
            if (cfg.selectedIndex == 2) {
                cfg.timeOfDay = fmodf(cfg.timeOfDay + dir * 0.5f + 24.0f, 24.0f);
                Mod::ApplyTimeOfDay(cfg.timeOfDay);
            } else if (cfg.selectedIndex == 4) {
                cfg.timeSpeed = fmaxf(1.0f, fminf(60.0f, cfg.timeSpeed + dir * 2.0f));
            }
        } else if (cfg.activeTab == 2) {
            if (cfg.selectedIndex == 1) cfg.carMaxSpeed = fmaxf(15.0f, fminf(75.0f, cfg.carMaxSpeed + dir * 2.0f));
            else if (cfg.selectedIndex == 2) cfg.tankMaxSpeed = fmaxf(10.0f, fminf(45.0f, cfg.tankMaxSpeed + dir * 2.0f));
            else if (cfg.selectedIndex == 3) cfg.enterVehicleRadius = fmaxf(8.0f, fminf(30.0f, cfg.enterVehicleRadius + dir * 1.0f));
        } else if (cfg.activeTab == 3) {
            if (cfg.selectedIndex == 6) {
                cfg.fovDegrees = fmaxf(45.0f, fminf(120.0f, cfg.fovDegrees + dir * 2.0f));
                if (cfg.customFov) Mod::ApplyLiveFOV();
            } else if (cfg.selectedIndex == 7) {
                cfg.camOffsetX = fmaxf(-3.0f, fminf(3.0f, cfg.camOffsetX + dir * 0.15f));
            } else if (cfg.selectedIndex == 8) {
                cfg.fpsHeightOffset = fmaxf(0.8f, fminf(2.5f, cfg.fpsHeightOffset + dir * 0.05f));
            } else if (cfg.selectedIndex == 9) {
                cfg.fpsForwardOffset = fmaxf(-0.5f, fminf(1.0f, cfg.fpsForwardOffset + dir * 0.05f));
            } else if (cfg.selectedIndex == 10) {
                cfg.photoCamSpeed = fmaxf(4.0f, fminf(60.0f, cfg.photoCamSpeed + dir * 2.0f));
            }
        } else if (cfg.activeTab == 4) {
            auto& p = cfg.post;
            if (cfg.selectedIndex == 1) p.red = fmaxf(0.0f, fminf(2.0f, p.red + dir * 0.05f));
            else if (cfg.selectedIndex == 2) p.brightness = fmaxf(-0.5f, fminf(0.5f, p.brightness + dir * 0.03f));
            else if (cfg.selectedIndex == 3) p.green = fmaxf(0.0f, fminf(2.0f, p.green + dir * 0.05f));
            else if (cfg.selectedIndex == 4) p.contrast = fmaxf(0.5f, fminf(2.0f, p.contrast + dir * 0.05f));
            else if (cfg.selectedIndex == 5) p.blue = fmaxf(0.0f, fminf(2.0f, p.blue + dir * 0.05f));
            else if (cfg.selectedIndex == 6) p.saturation = fmaxf(0.0f, fminf(2.0f, p.saturation + dir * 0.05f));
            else if (cfg.selectedIndex == 7) p.vignette = fmaxf(0.0f, fminf(1.0f, p.vignette + dir * 0.05f));
            else if (cfg.selectedIndex == 8) { p.engineExposure = fmaxf(0.2f, fminf(3.0f, p.engineExposure + dir * 0.1f)); Mod::ApplyEngineExposure(); }
        } else if (cfg.activeTab == 5) {
            if (cfg.selectedIndex == 0) {
                cfg.language = (cfg.language + (dir > 0 ? 1 : I18n::LANG_COUNT - 1)) % I18n::LANG_COUNT;
            }
        }
        return;
    }
    if (vk == VK_RETURN) {
        if (cfg.activeTab == 0) {
            if (cfg.selectedIndex == 0) cfg.godMode = !cfg.godMode;
        } else if (cfg.activeTab == 1) {
            if (cfg.selectedIndex == 0) cfg.noPolice = !cfg.noPolice;
            else if (cfg.selectedIndex == 1) cfg.noVehicles = !cfg.noVehicles;
            else if (cfg.selectedIndex == 3) Mod::ApplyLockTime(!cfg.lockTime);
        } else if (cfg.activeTab == 2) {
            if (cfg.selectedIndex == 0) Mod::ToggleVehicleControl();
        } else if (cfg.activeTab == 3) {
            if (cfg.selectedIndex == 0) Mod::SetPhotoMode(!cfg.photoMode);
            else if (cfg.selectedIndex == 1) Mod::SetPauseWorld(!cfg.pauseWorld);
            else if (cfg.selectedIndex == 2) Mod::SetHideHud(!cfg.hideHud);
            else if (cfg.selectedIndex == 3) Mod::SetUnlockFps(!cfg.unlockFps);
            else if (cfg.selectedIndex == 4) Mod::SetFpsCamera(!cfg.fpsCamera);
            else if (cfg.selectedIndex == 5) { cfg.customFov = !cfg.customFov; Mod::ApplyLiveFOV(); }
            else if (cfg.selectedIndex == 11) Mod::RequestScreenshot();
            else if (cfg.selectedIndex == 12) Mod::ResetCameraSettings();
        } else if (cfg.activeTab == 4) {
            if (cfg.selectedIndex == 0) { cfg.post.enabled = !cfg.post.enabled; Mod::ApplyEngineExposure(); }
        } else if (cfg.activeTab == 5) {
            if (cfg.selectedIndex == 0) cfg.language = (cfg.language + 1) % I18n::LANG_COUNT;
            else if (cfg.selectedIndex == 1) OpenUrl("https://www.nexusmods.com/profile/Itssensin/mods");
            else if (cfg.selectedIndex == 2) OpenUrl("https://github.com/akaSensin");
        }
    }
}

bool HandleWndProc(HWND /*hwnd*/, UINT msg, WPARAM wParam, LPARAM /*lParam*/) {
    if (!Mod::g_Cfg.menuOpen) return false;

    switch (msg) {
    case WM_SETCURSOR:
        SetCursor(LoadCursorA(nullptr, IDC_ARROW));
        return true;
    case WM_INPUT:
    case WM_MOUSEMOVE:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
    case WM_CHAR:
    case WM_KEYUP:
    case WM_MOUSEWHEEL:
        return true;
    case WM_KEYDOWN:
        if (wParam == VK_F5 || wParam == VK_INSERT || wParam == VK_F6 || wParam == VK_F7 ||
            wParam == VK_F8 || wParam == VK_F9 || wParam == VK_F11 || wParam == VK_F12) {
            return false;
        }
        HandleMenuKey(wParam);
        return true;
    default:
        break;
    }
    return false;
}

} // namespace Overlay
