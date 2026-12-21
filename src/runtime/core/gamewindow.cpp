#include "gamewindow.h"
#include "handlers.h"
#include "engine.h"
#ifndef VISTA_RUNTIME_GENERIC
#include "buildapurble.h"
#include "menu.h"
#endif
#include "resources.h"
#include "xmlnode.h"
#include "widgets.h"
#include "audio.h"
#include "timer.h"
#include "../oberlib/dialog.h"
#include "../oberlib/logging.h"
#include "../oberengine/graphics.h"
#include <mmsystem.h>
#include <commctrl.h>
#include <string.h>

// GLOBAL: PURBLEPLACE 0x010bb608
HACCEL g_Accelerator;
HWND g_hStatusBar;
static unsigned int g_statusBarHeight;
static unsigned int g_clientAspectWidth;
static unsigned int g_clientAspectHeight;
static bool frameResetPending;

void ResetFrameClock()
{
    frameResetPending = true;
}

namespace
{
void UpdateGameWindowLayout(HWND window)
{
    if (!window || !g_pUserInterface || !g_pRenderManager || !g_pRenderManager->display)
        return;
    RECT client;
    if (!GetClientRect(window, &client))
        return;
    int width = client.right - client.left;
    int height = client.bottom - client.top;
    if (width <= 0 || height <= 0)
        return;
    unsigned int statusHeight = g_hStatusBar ? g_statusBarHeight : 0;
    int renderHeight = height - static_cast<int>(statusHeight);
    if (renderHeight < 1)
        renderHeight = 1;
    int offsetX = 0;
    int offsetY = 0;
    int layoutRenderWidth = width;
    int layoutRenderHeight = renderHeight;
    const unsigned int layoutWidth = g_pUserInterface->layoutWidth;
    const unsigned int layoutHeight = g_pUserInterface->layoutHeight;
    if (layoutWidth && layoutHeight)
    {
        const double scaleX = static_cast<double>(width) / static_cast<double>(layoutWidth);
        const double scaleY = static_cast<double>(renderHeight) / static_cast<double>(layoutHeight);
        const double scale = scaleX < scaleY ? scaleX : scaleY;
        layoutRenderWidth = static_cast<int>(static_cast<double>(layoutWidth) * scale + 0.5);
        layoutRenderHeight = static_cast<int>(static_cast<double>(layoutHeight) * scale + 0.5);
        if (layoutRenderWidth < 1)
            layoutRenderWidth = 1;
        if (layoutRenderWidth > width)
            layoutRenderWidth = width;
        if (layoutRenderHeight < 1)
            layoutRenderHeight = 1;
        if (layoutRenderHeight > renderHeight)
            layoutRenderHeight = renderHeight;
        offsetX = (width - layoutRenderWidth) / 2;
        offsetY = (renderHeight - layoutRenderHeight) / 2;
    }
    int childWidth = width;
    int childHeight = renderHeight;
    int childX = 0;
    int childY = 0;
    if (g_hRenderWindow && g_hRenderWindow != window)
    {
        childX = offsetX;
        childY = offsetY;
        offsetX = 0;
        offsetY = 0;
        childWidth = layoutRenderWidth;
        childHeight = layoutRenderHeight;
    }
    g_pUserInterface->SetLayoutOffsetRect(offsetX, offsetY, layoutRenderWidth, layoutRenderHeight);
    g_pRenderManager->display->width = childWidth;
    g_pRenderManager->display->height = childHeight;
    if (g_hRenderWindow && g_hRenderWindow != window)
        SetWindowPos(g_hRenderWindow, 0, childX, childY, childWidth, childHeight, SWP_NOZORDER | SWP_NOACTIVATE);
    if ((layoutRenderWidth != childWidth || layoutRenderHeight != childHeight) && !g_pRenderManager->clearBackground)
        g_pRenderManager->SetBackground(true, 0);
    g_pRenderManager->MarkSceneDirty();
    if (g_hStatusBar)
    {
        MoveWindow(g_hStatusBar, 0, height - static_cast<int>(statusHeight), width, static_cast<int>(statusHeight),
                   TRUE);
        if (g_pInterface)
        {
            unsigned int parts[32] = {0};
            unsigned int count = g_pInterface->ShouldCreateStatusBar();
            if (count > 32)
                count = 32;
            RECT windowRect;
            unsigned int paneWidth = width;
            if (GetWindowRect(window, &windowRect))
                paneWidth = windowRect.right - windowRect.left;
            g_pInterface->GetStatusBarParts(paneWidth, g_pUserInterface->layoutHeight, parts);
            SendMessageW(g_hStatusBar, SB_SETPARTS, count, reinterpret_cast<LPARAM>(parts));
        }
    }
}
}

#ifdef MINESWEEPER_TARGET
void RefreshGameWindowLayout()
{
    if (!g_hWnd || !g_pUserInterface)
        return;
    unsigned int width = g_pUserInterface->layoutWidth;
    unsigned int height = g_pUserInterface->layoutHeight;
    if (width != g_clientAspectWidth || height != g_clientAspectHeight)
    {
        g_clientAspectWidth = width;
        g_clientAspectHeight = height;
        if (!IsZoomed(g_hWnd) && !IsIconic(g_hWnd))
        {
            RECT bounds = {0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
            if (AdjustWindowRectEx(&bounds, GetWindowLongW(g_hWnd, GWL_STYLE), GetMenu(g_hWnd) != 0,
                                   GetWindowLongW(g_hWnd, GWL_EXSTYLE)))
                SetWindowPos(g_hWnd, 0, 0, 0, bounds.right - bounds.left, bounds.bottom - bounds.top,
                             SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER);
        }
    }
    UpdateGameWindowLayout(g_hWnd);
}
#endif

namespace
{
bool __stdcall LoadSharedResourceBytes(const wchar_t* path, const unsigned char** data, unsigned int* size)
{
    return g_pXmlManager && g_pXmlManager->LoadResourceBytes(path, data, size);
}

void SanitizeTree(NodeBase* node);
}

void __stdcall Engine_PumpMessages()
{
    MSG message;
    while (PeekMessageW(&message, 0, 0, 0, PM_NOREMOVE) && GetMessageW(&message, 0, 0, 0))
    {
        if (!g_Accelerator || !TranslateAcceleratorW(g_hWnd, g_Accelerator, &message))
        {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
}

namespace
{
struct StatusPane
{
    wchar_t text[128];
    unsigned int tick;
};

StatusPane statusPanes[12];
const unsigned int flashTicks = 8;
const unsigned int fadeTicks = 10;
const unsigned int statusTickMs = 100;

void CALLBACK AdvanceStatusText(HWND bar, UINT, UINT_PTR timer, DWORD)
{
    unsigned int index = static_cast<unsigned int>(timer) - 1;
    if (index >= ARRAYSIZE(statusPanes))
        return;
    StatusPane& pane = statusPanes[index];
    if (pane.tick == flashTicks + fadeTicks)
    {
        KillTimer(bar, timer);
        SendMessageW(bar, SB_SETTEXTW, index, reinterpret_cast<LPARAM>(pane.text));
        return;
    }
    ++pane.tick;
    SendMessageW(bar, SB_SETTEXTW, index | SBT_OWNERDRAW, index + 1);
}
}

static bool DrawStatusText(const DRAWITEMSTRUCT& item)
{
    if (!g_hStatusBar || item.hwndItem != g_hStatusBar || item.itemID >= ARRAYSIZE(statusPanes))
        return false;
    const StatusPane& pane = statusPanes[item.itemID];
    if (item.itemData != item.itemID + 1 || !pane.tick)
        return false;
    unsigned int frame = pane.tick - 1;
    if (frame < flashTicks && frame % 2)
        return true;
    COLORREF color = RGB(255, 0, 0);
    if (frame >= flashTicks)
    {
        unsigned int step = frame - flashTicks;
        COLORREF normal = GetSysColor(COLOR_WINDOWTEXT);
        color = RGB(255 - step * ((255 - GetRValue(normal)) / fadeTicks), step * GetGValue(normal) / fadeTicks,
                    step * GetBValue(normal) / fadeTicks);
    }
    int saved = SaveDC(item.hDC);
    RECT bounds = item.rcItem;
    bounds.left += 2;
    SetBkMode(item.hDC, TRANSPARENT);
    SetTextColor(item.hDC, color);
    DrawTextW(item.hDC, pane.text, -1, &bounds, DT_VCENTER | DT_SINGLELINE | DT_WORD_ELLIPSIS);
    RestoreDC(item.hDC, saved);
    return true;
}

__declspec(noinline) void __stdcall Engine_SetStatusBarText(unsigned int part, const wchar_t* text)
{
    unsigned int index = LOBYTE(part);
    if (!g_hStatusBar || index >= ARRAYSIZE(statusPanes))
        return;
    StatusPane& pane = statusPanes[index];
    if (!text)
        text = L"";
    bool animate = HIBYTE(part) == 3;
    if (animate && wcscmp(pane.text, text) == 0)
        return;
    KillTimer(g_hStatusBar, index + 1);
    wcsncpy_s(pane.text, ARRAYSIZE(pane.text), text, _TRUNCATE);
    pane.tick = 0;
    if (animate && SetTimer(g_hStatusBar, index + 1, statusTickMs, AdvanceStatusText))
        return;
    SendMessageW(g_hStatusBar, SB_SETTEXTW, index, reinterpret_cast<LPARAM>(text));
}

LRESULT CALLBACK GameWindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (g_pInterface)
    {
        bool handled = false;
        LRESULT result = g_pInterface->HandleWindowsMessage(window, message, wParam, lParam, handled);
        if (handled)
            return result;
        if (message == WM_COMMAND || message == WM_CHAR)
            return result;
    }
    switch (message)
    {
    case WM_DRAWITEM:
        if (lParam && DrawStatusText(*reinterpret_cast<const DRAWITEMSTRUCT*>(lParam)))
            return TRUE;
        break;
    case WM_SIZE:
        if (wParam != SIZE_MINIMIZED && window == g_hWnd)
            UpdateGameWindowLayout(window);
        return 0;
    case WM_DISPLAYCHANGE:
        if (window == g_hWnd)
            UpdateGameWindowLayout(window);
        return 0;
    case WM_WINDOWPOSCHANGING:
#ifdef MINESWEEPER_TARGET
        if (window == g_hWnd && g_pUserInterface && g_pUserInterface->layoutWidth && g_pUserInterface->layoutHeight)
        {
            g_clientAspectWidth = g_pUserInterface->layoutWidth;
            g_clientAspectHeight = g_pUserInterface->layoutHeight;
        }
#endif
        if (g_clientAspectWidth && g_clientAspectHeight && window == g_hWnd && lParam && !IsIconic(window) &&
            !IsZoomed(window))
        {
            WINDOWPOS* position = reinterpret_cast<WINDOWPOS*>(lParam);
            if (!(position->flags & SWP_NOSIZE) && position->cx > 0 && position->cy > 0)
            {
                DWORD style = static_cast<DWORD>(GetWindowLongW(window, GWL_STYLE));
                DWORD exStyle = static_cast<DWORD>(GetWindowLongW(window, GWL_EXSTYLE));
                BOOL hasMenu = GetMenu(window) != 0;
                RECT frame = {0, 0, 0, 0};
                AdjustWindowRectEx(&frame, style, hasMenu, exStyle);
                int borderWidth = frame.right - frame.left;
                int borderHeight = frame.bottom - frame.top;
                int newClientWidth = position->cx - borderWidth;
                int newClientHeight = position->cy - borderHeight;
                const int statusHeight = g_hStatusBar ? static_cast<int>(g_statusBarHeight) : 0;
                if (newClientWidth > 0 && newClientHeight > statusHeight)
                {
                    RECT currentClient;
                    GetClientRect(window, &currentClient);
                    int oldWidth = currentClient.right - currentClient.left;
                    int oldHeight = currentClient.bottom - currentClient.top;
                    int newRenderHeight = newClientHeight - statusHeight;
                    int targetRenderWidth = newClientWidth;
                    int targetRenderHeight = newRenderHeight;
                    if (newClientWidth == oldWidth && newClientHeight != oldHeight)
                    {
                        targetRenderWidth = static_cast<int>(
                            (static_cast<long long>(newRenderHeight) * g_clientAspectWidth) / g_clientAspectHeight);
                    }
                    else
                    {
                        targetRenderHeight = static_cast<int>(
                            (static_cast<long long>(newClientWidth) * g_clientAspectHeight) / g_clientAspectWidth);
                    }
                    const int layoutWidth = static_cast<int>(g_clientAspectWidth);
                    const int layoutHeight = static_cast<int>(g_clientAspectHeight);
                    const int snapDistance = 34;
#ifdef MINESWEEPER_TARGET
                    if (targetRenderWidth <= layoutWidth + snapDistance ||
                        targetRenderHeight <= layoutHeight + snapDistance)
                    {
                        targetRenderWidth = layoutWidth;
                        targetRenderHeight = layoutHeight;
                    }
                    else if (abs(targetRenderWidth - 2 * layoutWidth) <= snapDistance ||
                             abs(targetRenderHeight - 2 * layoutHeight) <= snapDistance)
                    {
                        targetRenderWidth = 2 * layoutWidth;
                        targetRenderHeight = 2 * layoutHeight;
                    }
#else
                    for (int multiple = 1; multiple <= 2; ++multiple)
                    {
                        if (abs(targetRenderWidth - multiple * layoutWidth) <= snapDistance ||
                            abs(targetRenderHeight - multiple * layoutHeight) <= snapDistance)
                        {
                            targetRenderWidth = multiple * layoutWidth;
                            targetRenderHeight = multiple * layoutHeight;
                            break;
                        }
                    }
#endif
                    if (targetRenderWidth < 1)
                        targetRenderWidth = 1;
                    if (targetRenderHeight < 1)
                        targetRenderHeight = 1;
                    int targetWidth = targetRenderWidth;
                    int targetHeight = targetRenderHeight + statusHeight;
                    RECT adjusted = {0, 0, targetWidth, targetHeight};
                    AdjustWindowRectEx(&adjusted, style, hasMenu, exStyle);
                    int outerWidth = adjusted.right - adjusted.left;
                    int outerHeight = adjusted.bottom - adjusted.top;
#ifndef MINESWEEPER_TARGET
                    if (outerWidth < 640 || outerHeight < 480)
                    {
                        outerWidth = 640;
                        outerHeight = 480;
                    }
#endif
                    position->cx = outerWidth;
                    position->cy = outerHeight;
                }
            }
        }
        return DefWindowProcW(window, message, wParam, lParam);
    case WM_PAINT:
    {
        PAINTSTRUCT paint;
        BeginPaint(window, &paint);
        if (window == g_hWnd && g_hRenderWindow && g_hRenderWindow != window)
            FillRect(paint.hdc, &paint.rcPaint, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
        if (g_pRenderManager)
            g_pRenderManager->MarkSceneDirty();
        EndPaint(window, &paint);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_SETFOCUS:
        ResetFrameClock();
        g_bWindowActive = true;
        if (g_pInterface)
            g_pInterface->OnGainFocus();
        return 0;
    case WM_KILLFOCUS:
        g_bWindowActive = false;
        if (g_pUserInterface)
            g_pUserInterface->LostFocusInternal();
        if (g_pInterface)
            g_pInterface->OnLostFocus();
        return 0;
    case WM_MOUSEMOVE:
        if (g_pUserInterface)
            g_pUserInterface->ProcessMouseMove(false);
        return 0;
    case WM_LBUTTONDOWN:
        SetCapture(window);
        if (g_pUserInterface)
            g_pUserInterface->ProcessMouseDown(0, lParam);
        return 0;
    case WM_RBUTTONDOWN:
        SetCapture(window);
        if (g_pUserInterface)
            g_pUserInterface->ProcessMouseDown(1, lParam);
        return 0;
    case WM_MBUTTONDOWN:
        if (g_pUserInterface)
            g_pUserInterface->ProcessMouseDown(2, lParam);
        return 0;
    case WM_LBUTTONUP:
        if (g_pUserInterface)
            g_pUserInterface->ProcessMouseUp(0, lParam);
        if (!g_pUserInterface || (!g_pUserInterface->mouseButtons[0] && !g_pUserInterface->mouseButtons[1] &&
                                  !g_pUserInterface->mouseButtons[2]))
            ReleaseCapture();
        return 0;
    case WM_RBUTTONUP:
        if (g_pUserInterface)
            g_pUserInterface->ProcessMouseUp(1, lParam);
        if (!g_pUserInterface || (!g_pUserInterface->mouseButtons[0] && !g_pUserInterface->mouseButtons[1] &&
                                  !g_pUserInterface->mouseButtons[2]))
            ReleaseCapture();
        return 0;
    case WM_MBUTTONUP:
        if (g_pUserInterface)
            g_pUserInterface->ProcessMouseUp(2, lParam);
        if (!g_pUserInterface || (!g_pUserInterface->mouseButtons[0] && !g_pUserInterface->mouseButtons[1] &&
                                  !g_pUserInterface->mouseButtons[2]))
            ReleaseCapture();
        return 0;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
        if (g_pUserInterface)
            g_pUserInterface->ProcessKeyDown(static_cast<unsigned short>(wParam));
        return 0;
    case WM_KEYUP:
    case WM_SYSKEYUP:
        if (g_pUserInterface)
            g_pUserInterface->ProcessKeyUp(static_cast<unsigned short>(wParam));
        return 0;
    case WM_CLOSE:
        if (g_pInterface && g_pInterface->OnClose())
            DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        if (window == g_hWnd)
            PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

namespace
{

class FrameClock
{
  public:
    FrameClock() : last(timeGetTime()) {}
    bool Due(DWORD now)
    {
        if (frameResetPending)
        {
            last = timeGetTime();
            frameResetPending = false;
            return false;
        }
        const DWORD step = 1000 / 30;
        DWORD elapsed = now - last;
        if (elapsed <= step)
            return false;
        last = elapsed > 2000 ? now : last + step;
        return true;
    }

  private:
    DWORD last;
};

#ifndef VISTA_RUNTIME_GENERIC
bool RunMenuLoop(MenuScene& menu)
{
    FrameClock clock;
    MSG message;
    while (g_bRun)
    {
        if (PeekMessageW(&message, 0, 0, 0, PM_NOREMOVE))
        {
            BOOL status = GetMessageW(&message, 0, 0, 0);
            if (status <= 0)
                return status == 0;
            if (!g_Accelerator || !TranslateAcceleratorW(g_hWnd, g_Accelerator, &message))
            {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
            continue;
        }

        DWORD now = timeGetTime();
        if (IsIconic(g_hWnd) || !clock.Due(now))
        {
            SleepEx(1, FALSE);
            continue;
        }
        do
        {
            g_pInterface->UpdateGameCode();
            if (g_pUserInterface)
                g_pUserInterface->ProcessMouseMove(false);
            menu.root.Update(0.03333f);
            if (g_pUserInterface)
                g_pUserInterface->StandardUpdate(&menu.root, 0.03333f);
        } while (g_bRun && clock.Due(now));
        g_pRenderManager->Render(true);
    }
    return true;
}

bool RunScene(DisplaySettings& settings, const wchar_t* resourceDirectory)
{
    OberEngine::Graphics graphics;
    XmlManager resources;
    if (!resources.OpenResources(resourceDirectory) || !graphics.Initialize(settings))
        return false;
    UserInterface ui;
    ui.SetLayoutResolution(settings.width, settings.height);
    ui.SetLayoutOffsetRect(0, 0, settings.width, settings.height);
    g_pRenderManager = &graphics.renderer;
    g_pUserInterface = &ui;
    g_pXmlManager = &resources;
    bool success = false;
    {
        MenuScene menu;
        if (menu.Load())
        {
            graphics.renderer.root = &menu.root;
            graphics.renderer.SetBackground(true, 0);
            ShowWindow(g_hWnd, SW_SHOWNORMAL);
            UpdateWindow(g_hWnd);
            success = RunMenuLoop(menu);
            graphics.renderer.root = 0;
        }
    }
    g_pXmlManager = 0;
    g_pUserInterface = 0;
    g_pRenderManager = 0;
    return success;
}
#endif
}

#ifndef VISTA_RUNTIME_GENERIC
bool RunMenuWindow(IEngineInterface& engine, const wchar_t* resourceDirectory)
{
    HINSTANCE windowInstance = GetModuleHandleW(0);
    HINSTANCE resourceInstance = g_hResourceInstance ? g_hResourceInstance : windowInstance;
    WNDCLASSW windowClass = {};
    windowClass.hInstance = windowInstance;
    windowClass.lpfnWndProc = GameWindowProc;
    windowClass.lpszClassName = engine.GetProjectName();
    windowClass.hCursor = LoadCursorW(0, MAKEINTRESOURCEW(32512));
    windowClass.hIcon = LoadIconW(windowInstance, engine.GetWindowIcon());
    if (!RegisterClassW(&windowClass))
        return false;

    DisplaySettings settings = {};
    engine.GetInitialLayout(&settings.width, &settings.height);
    settings.bitsPerPixel = 32;
    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_THICKFRAME | WS_CLIPSIBLINGS;
    const wchar_t* menuName = engine.GetWindowMenu();
    HMENU menu = menuName ? LoadMenuW(resourceInstance, menuName) : 0;
    RECT bounds = {0, 0, static_cast<LONG>(settings.width), static_cast<LONG>(settings.height)};
    AdjustWindowRect(&bounds, style, menu != 0);
    g_pInterface = &engine;
    g_hWnd = CreateWindowExW(0, windowClass.lpszClassName, engine.GetWindowTitle(), style, CW_USEDEFAULT, CW_USEDEFAULT,
                             bounds.right - bounds.left, bounds.bottom - bounds.top, 0, menu, windowInstance, 0);
    settings.window = g_hWnd;
    g_Accelerator = LoadAcceleratorsW(resourceInstance, engine.GetKeyAcceleratorResId());
    g_bRun = true;
    bool success = g_hWnd && RunScene(settings, resourceDirectory);
    g_hWnd = 0;
    if (IsWindow(settings.window))
        DestroyWindow(settings.window);
    g_Accelerator = 0;
    g_pInterface = 0;
    UnregisterClassW(windowClass.lpszClassName, windowInstance);
    return success;
}
#endif

namespace
{
void SanitizeTree(NodeBase* node)
{
    if (!node)
        return;
    for (unsigned int i = node->children.count; i-- > 0;)
    {
        NodeBase* child = node->children.data[i];
        if (!child)
        {
            node->children.Remove(i);
            continue;
        }
        SanitizeTree(child);
    }
}

#ifndef VISTA_RUNTIME_GENERIC
void AttachManagerToRoot(NodeBase& root)
{
    PurblePlaceManager* manager = g_pPurblePlaceManager;
    if (!manager)
        return;
    NodeBase* containers[] = {manager->menuContainer, manager->shopContainer, manager->cakesContainer,
                              manager->pairsContainer, manager->loadingContainer};
    for (unsigned int i = 0; i < sizeof(containers) / sizeof(containers[0]); ++i)
    {
        NodeBase* node = containers[i];
        if (node && !node->parent)
        {
            node->parent = &root;
            root.children.Add(node);
        }
    }
    if (g_bHostShell)
    {
        if (manager->settings)
            manager->settings->showTips = false;
        if (manager->loadingContainer)
            manager->loadingContainer->SetVisible(false);
        if (manager->shopContainer)
            manager->shopContainer->SetVisible(false);
        if (manager->cakesContainer)
            manager->cakesContainer->SetVisible(false);
        if (manager->pairsContainer)
            manager->pairsContainer->SetVisible(false);
    }
}

#endif

bool RunGameScene(DisplaySettings& settings, IEngineInterface& engine, XmlManager& resources, unsigned int layoutWidth,
                  unsigned int layoutHeight)
{
    OberEngine::Graphics graphics;
    if (!graphics.Initialize(settings))
        return false;

    UserInterface ui;
    ui.SetLayoutResolution(layoutWidth, layoutHeight);
    ui.SetLayoutOffsetRect(0, 0, layoutWidth, layoutHeight);

    struct SceneRoot : NodeBase
    {
    };
    SceneRoot root;
    XmlManager* previousXml = g_pXmlManager;
    g_pRenderManager = &graphics.renderer;
    g_pRenderManager->root = &root;
    g_pRenderManager->SetBackground(true, 0);
    g_pUserInterface = &ui;
    g_pXmlManager = &resources;
    DialogHelper::SetResourceLoader(LoadSharedResourceBytes);
    if (!g_hRenderWindow)
        g_hRenderWindow = g_hWnd;
    g_CurrentBackStyle = DefaultBackStyle;

    g_pAudio = new Audio;
    g_pAudio->Initialize();
    g_pTimer = new Timer;
    memset(g_pTimer, 0, sizeof(Timer));
    g_pTextRenderer = new TextRenderer;

    g_bRun = true;
    g_bWindowActive = false;
    bool started = engine.InitializeGameCode();
    if (started)
    {
#ifndef VISTA_RUNTIME_GENERIC
        AttachManagerToRoot(root);
#endif
        SanitizeTree(&root);
        UpdateGameWindowLayout(g_hWnd);
        ShowWindow(g_hWnd, SW_SHOWNORMAL);
        UpdateWindow(g_hWnd);
        if (g_hRenderWindow && g_hRenderWindow != g_hWnd)
        {
            ShowWindow(g_hRenderWindow, SW_SHOW);
            UpdateWindow(g_hRenderWindow);
        }
        g_pRenderManager->MarkSceneDirty();

        FrameClock clock;
        MSG message;
        while (g_bRun)
        {
            if (PeekMessageW(&message, 0, 0, 0, PM_NOREMOVE))
            {
                BOOL status = GetMessageW(&message, 0, 0, 0);
                if (status <= 0)
                    break;
                if (!g_Accelerator || !TranslateAcceleratorW(g_hWnd, g_Accelerator, &message))
                {
                    TranslateMessage(&message);
                    DispatchMessageW(&message);
                }
                continue;
            }
            DWORD now = timeGetTime();
            if (IsIconic(g_hWnd) || !clock.Due(now))
            {
                SleepEx(1, FALSE);
                continue;
            }
            do
            {
                if (!g_bHostShell)
                    engine.UpdateGameCode();
                if (!g_bHostShell && g_pTimer)
                    g_pTimer->Update(0.033333335f);
                if (!g_bHostShell)
                {
                    g_pUserInterface->ProcessMouseMove(false);
                    root.Update(0.033333335f);
                    g_pUserInterface->StandardUpdate(&root, 0.033333335f);
                    Engine_PollSecondTimer();
                }
            } while (g_bRun && clock.Due(now));
            g_pRenderManager->Render(true);
        }
        engine.ShutdownGameCode();
    }

    DialogHelper::SetResourceLoader(0);
    g_pXmlManager = previousXml;
    g_pUserInterface = 0;
    g_pRenderManager = 0;
    g_hRenderWindow = 0;
    if (g_pAudio)
    {
        g_pAudio->Cleanup();
        delete g_pAudio;
    }
    g_pAudio = 0;
    delete g_pTimer;
    g_pTimer = 0;
    delete g_pTextRenderer;
    g_pTextRenderer = 0;
    return started;
}
}

namespace
{
HWND CreateGameStatusBar(HWND window, IEngineInterface& engine, unsigned int layoutWidth, unsigned int layoutHeight,
                         unsigned int& statusHeight)
{
    statusHeight = 0;
    unsigned int count = engine.ShouldCreateStatusBar();
    if (!count)
        return 0;
    INITCOMMONCONTROLSEX controls = {sizeof(INITCOMMONCONTROLSEX), ICC_BAR_CLASSES};
    InitCommonControlsEx(&controls);
    HWND bar = CreateWindowExW(0, STATUSCLASSNAMEW, 0, WS_CHILD | WS_VISIBLE, 0, 0, layoutWidth, 24, window,
                               reinterpret_cast<HMENU>(0xE401), GetModuleHandleW(0), 0);
    if (!bar)
        return 0;
    RECT barRect = {0};
    GetWindowRect(bar, &barRect);
    int height = barRect.bottom - barRect.top;
    if (height <= 0)
        height = 22;
    statusHeight = static_cast<unsigned int>(height);

    RECT windowRect = {0};
    GetWindowRect(window, &windowRect);
    int width = windowRect.right - windowRect.left;
    int newHeight = (windowRect.bottom - windowRect.top) + height;
    SetWindowPos(window, 0, 0, 0, width, newHeight, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    RECT client = {0};
    GetClientRect(window, &client);
    MoveWindow(bar, 0, client.bottom - height, client.right, height, TRUE);

    unsigned int parts[32] = {0};
    if (count > 32)
        count = 32;
    engine.GetStatusBarParts(width, layoutHeight, parts);
    SendMessageW(bar, SB_SETPARTS, count, reinterpret_cast<LPARAM>(parts));
    return bar;
}
}

bool RunGameWindow(IEngineInterface& engine, const wchar_t* resourceDirectory)
{
    HINSTANCE windowInstance = GetModuleHandleW(0);
    HINSTANCE resourceInstance = g_hResourceInstance ? g_hResourceInstance : windowInstance;
    WNDCLASSW windowClass = {};
    windowClass.hInstance = windowInstance;
    windowClass.lpfnWndProc = GameWindowProc;
    windowClass.lpszClassName = engine.GetProjectName();
    windowClass.hCursor = LoadCursorW(0, MAKEINTRESOURCEW(32512));
    windowClass.hIcon = LoadIconW(windowInstance, engine.GetWindowIcon());
    if (!RegisterClassW(&windowClass))
        return false;

    g_pInterface = &engine;
    XmlManager resources;
    if (!resources.OpenResources(resourceDirectory))
    {
        g_pInterface = 0;
        UnregisterClassW(windowClass.lpszClassName, windowInstance);
        return false;
    }
    XmlManager* previousXml = g_pXmlManager;
    g_pXmlManager = &resources;
    DialogHelper::Init(resourceInstance, 0, false);
    DisplaySettings settings = {};
    engine.GetInitialLayout(&settings.width, &settings.height);
    if (!settings.width || !settings.height)
    {
        settings.width = 800;
        settings.height = 496;
    }
    settings.bitsPerPixel = 32;
    const unsigned int layoutWidth = settings.width;
    const unsigned int layoutHeight = settings.height;
    const DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
    const wchar_t* menuName = engine.GetWindowMenu();
    HMENU menu = menuName ? LoadMenuW(resourceInstance, menuName) : 0;
    RECT bounds = {0, 0, static_cast<LONG>(settings.width), static_cast<LONG>(settings.height)};
    AdjustWindowRect(&bounds, style, menu != 0);
    g_hWnd = CreateWindowExW(0, windowClass.lpszClassName, engine.GetWindowTitle(), style, CW_USEDEFAULT, CW_USEDEFAULT,
                             bounds.right - bounds.left, bounds.bottom - bounds.top, 0, menu, windowInstance, 0);
    settings.window = g_hWnd;
    ZeroMemory(statusPanes, sizeof(statusPanes));
    g_hStatusBar = 0;
    g_statusBarHeight = 0;
    settings.height = layoutHeight;
    HWND renderWindow = 0;
    if (g_hWnd)
        renderWindow =
            CreateWindowExW(0, L"STATIC", 0, WS_CHILD | WS_VISIBLE | SS_SIMPLE, 0, 0, static_cast<int>(layoutWidth),
                            static_cast<int>(layoutHeight), g_hWnd, 0, windowInstance, 0);
    if (g_hWnd)
        g_hStatusBar = CreateGameStatusBar(g_hWnd, engine, layoutWidth, layoutHeight, g_statusBarHeight);
    if (renderWindow)
        settings.window = renderWindow;
    g_clientAspectWidth = layoutWidth;
    g_clientAspectHeight = layoutHeight;
    g_Accelerator = LoadAcceleratorsW(resourceInstance, engine.GetKeyAcceleratorResId());
    g_bRun = true;
    bool success = g_hWnd && RunGameScene(settings, engine, resources, layoutWidth, layoutHeight);
    g_hStatusBar = 0;
    g_clientAspectWidth = 0;
    g_clientAspectHeight = 0;
    g_hWnd = 0;
    if (IsWindow(settings.window))
        DestroyWindow(settings.window);
    g_Accelerator = 0;
    g_pInterface = 0;
    g_pXmlManager = previousXml;
    UnregisterClassW(windowClass.lpszClassName, windowInstance);
    return success;
}
