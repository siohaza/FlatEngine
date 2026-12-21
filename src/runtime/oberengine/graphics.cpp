#include "../../purbleplace/gamewindow.h"
#include "graphics.h"
#include "../../purbleplace/nodebase.h"
#include <d3d9.h>
#include <gdiplus.h>

namespace
{

bool FindAdapter(IDirect3D9& graphics, HWND window, D3DCAPS9& selected)
{
    const HMONITOR monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
    const UINT count = graphics.GetAdapterCount();
    const D3DDEVTYPE types[] = {D3DDEVTYPE_HAL, D3DDEVTYPE_SW};
    for (unsigned int type = 0; type < 2; ++type)
    {
        bool found = false;
        for (UINT adapter = 0; adapter < count; ++adapter)
        {
            if (graphics.GetAdapterMonitor(adapter) != monitor)
                continue;
            D3DCAPS9 caps;
            if (FAILED(graphics.GetDeviceCaps(adapter, types[type], &caps)))
                continue;
            if (caps.MaxTextureWidth < 1024 || caps.MaxTextureHeight < 1024)
                continue;
            if (!found || (!(selected.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) &&
                           (caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)))
                selected = caps;
            found = true;
        }
        if (found)
            return true;
    }
    return false;
}

bool CreateDevice(IDirect3D9& graphics, RenderManager& renderer)
{
    const DisplaySettings& display = *renderer.display;
    D3DCAPS9 caps;
    if (!FindAdapter(graphics, display.window, caps))
        return false;

    const UINT adapter = caps.AdapterOrdinal;
    D3DDISPLAYMODE mode;
    if (FAILED(graphics.GetAdapterDisplayMode(adapter, &mode)))
        return false;
    bool use16Bit =
        display.bitsPerPixel == 16 ||
        FAILED(graphics.CheckDeviceFormat(adapter, caps.DeviceType, mode.Format, 0, D3DRTYPE_TEXTURE, D3DFMT_A8R8G8B8));
    if (use16Bit &&
        FAILED(graphics.CheckDeviceFormat(adapter, caps.DeviceType, mode.Format, 0, D3DRTYPE_TEXTURE, D3DFMT_R5G6B5)))
        return false;

    D3DPRESENT_PARAMETERS params = {};
    params.hDeviceWindow = display.window;
    params.Windowed = !display.fullscreen;
    params.BackBufferWidth = display.width;
    params.BackBufferHeight = display.height;
    params.BackBufferCount = 1;
    params.BackBufferFormat = params.Windowed ? mode.Format : (use16Bit ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8);
    params.SwapEffect = D3DSWAPEFFECT_DISCARD;
    params.PresentationInterval = params.Windowed ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_DEFAULT;

    const bool hardware = caps.DeviceType == D3DDEVTYPE_HAL && (caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT);
    DWORD flags = hardware ? D3DCREATE_HARDWARE_VERTEXPROCESSING : D3DCREATE_SOFTWARE_VERTEXPROCESSING;

    const DWORD vista9L = 0x1000;
    OSVERSIONINFOW version = {};
    version.dwOSVersionInfoSize = sizeof(version);
    if (GetVersionExW(&version) && version.dwMajorVersion >= 6)
        flags |= vista9L;

    D3DPRESENT_PARAMETERS request = params;
    HRESULT result = graphics.CreateDevice(adapter, caps.DeviceType, display.window, flags, &request, &renderer.device);
    if (result == D3DERR_INVALIDCALL && (flags & vista9L))
    {
        request = params;
        result = graphics.CreateDevice(adapter, caps.DeviceType, display.window, flags & ~vista9L, &request,
                                       &renderer.device);
    }
    if (FAILED(result))
        return false;

    renderer.redraw = true;
    renderer.monitor = graphics.GetAdapterMonitor(adapter);
    renderer.backBufferFormat = params.BackBufferFormat;
    renderer.maxTextureWidth = caps.MaxTextureWidth;
    renderer.maxTextureHeight = caps.MaxTextureHeight;
    return true;
}

bool ResetSwapChain(RenderManager& renderer, UINT width, UINT height)
{
    if (!renderer.device || !renderer.display)
        return false;
    const DisplaySettings& display = *renderer.display;
    D3DPRESENT_PARAMETERS params = {};
    params.BackBufferWidth = width;
    params.BackBufferHeight = height;
    params.BackBufferCount = 1;
    params.BackBufferFormat = static_cast<D3DFORMAT>(renderer.backBufferFormat);
    params.hDeviceWindow = display.window;
    params.Windowed = !display.fullscreen;
    params.SwapEffect = D3DSWAPEFFECT_DISCARD;
    params.PresentationInterval = D3DPRESENT_INTERVAL_ONE;
    if (FAILED(renderer.device->Reset(&params)))
        return false;
    D3DVIEWPORT9 viewport = {0, 0, width, height, 0.0f, 1.0f};
    renderer.device->SetViewport(&viewport);
    renderer.redraw = true;
    return true;
}

}

namespace OberEngine
{

Graphics::Graphics() : renderer(), display(), rasterizer(0), imageToken(0)
{
    renderer.display = &display;
}

Graphics::~Graphics()
{
    if (renderer.device)
    {
        if (g_hRenderWindow == display.window)
            g_hRenderWindow = 0;
        renderer.device->Release();
        renderer.engineState = 0;
    }
    if (rasterizer)
        FreeLibrary(rasterizer);
    if (imageToken)
        Gdiplus::GdiplusShutdown(imageToken);
}

bool Graphics::Initialize(const DisplaySettings& settings)
{
    if (renderer.device || !IsWindow(settings.window))
        return false;
    if (!imageToken)
    {
        Gdiplus::GdiplusStartupInput startup;
        if (Gdiplus::GdiplusStartup(&imageToken, &startup, 0) != Gdiplus::Ok)
            return false;
    }
    IDirect3D9* graphics = Direct3DCreate9(D3D_SDK_VERSION);
    if (!graphics)
        return false;
    display = settings;
    if (!rasterizer)
        rasterizer = LoadLibraryW(L"rgb9rast.dll");
    if (rasterizer)
    {
        FARPROC info = GetProcAddress(rasterizer, "D3D9GetSWInfo");
        if (info)
            graphics->RegisterSoftwareDevice(reinterpret_cast<void*>(info));
    }
    bool created = CreateDevice(*graphics, renderer);
    graphics->Release();
    if (created)
    {
        static char materialStorage[3] = {};
        static Material* materials[3] = {reinterpret_cast<Material*>(&materialStorage[0]),
                                         reinterpret_cast<Material*>(&materialStorage[1]),
                                         reinterpret_cast<Material*>(&materialStorage[2])};
        renderer.materials = materials;
        for (unsigned int i = 0; i < 3; ++i)
            renderer.materialClasses[i] = materials[i];
        renderer.engineState = 0x1000;
        g_hRenderWindow = display.window;
    }
    return created;
}

}

bool RenderManager::IsRGBRast() const
{
    D3DCAPS9 caps;
    return device && SUCCEEDED(device->GetDeviceCaps(&caps)) && caps.DeviceType == D3DDEVTYPE_SW;
}

void RenderManager::SetBackground(bool enabled, unsigned int color)
{
    clearBackground = enabled;
    clearColor = color;
}

void RenderManager::Render(bool present)
{
    if (!device)
        return;
    if (display)
    {
        IDirect3DSurface9* target = 0;
        if (SUCCEEDED(device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &target)) && target)
        {
            D3DSURFACE_DESC desc = {};
            bool resize =
                SUCCEEDED(target->GetDesc(&desc)) && (desc.Width != display->width || desc.Height != display->height);
            target->Release();
            if (resize)
            {
                if (ResetSwapChain(*this, display->width, display->height))
                    ResetFrameClock();
            }
        }
    }
    if (!redraw || FAILED(device->BeginScene()))
        return;
    if (root)
        root->UpdateZero();
    HRESULT result = device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    if (SUCCEEDED(result) && (clearBackground || showFill))
        result = device->Clear(0, 0, D3DCLEAR_TARGET, showFill ? 0 : clearColor, 1.0f, 0);

    redraw = false;
    if (SUCCEEDED(result))
    {
        if (root)
        {
            for (unsigned int layer = 0; layer < 6; ++layer)
                root->Render(layer);
        }
        for (unsigned int layer = 0; layer < 6; ++layer)
        {
            for (unsigned int i = 0; i < topLevelNodes.count; ++i)
                topLevelNodes.data[i]->Render(layer);
        }
    }
    if (FAILED(device->EndScene()) || FAILED(result) || (present && FAILED(device->Present(0, 0, 0, 0))))
        redraw = true;
}
