#include "../../purbleplace/gamewindow.h"
#include "state.h"
#include "nodebase.h"
#include "engine.h"
#include <windows.h>
#include <commctrl.h>
#include <stdlib.h>

extern HWND g_hStatusBar;

// GLOBAL: PURBLEPLACE 0x010b773c
bool UserInterface::m_bDefaultLastInputKeyboard = true;

// GLOBAL: PURBLEPLACE 0x010ba820
RenderManager* g_pRenderManager;

// GLOBAL: PURBLEPLACE 0x010bb688
TextRenderer* g_pTextRenderer;

// GLOBAL: PURBLEPLACE 0x010ba858
UserInterface* g_pUserInterface;

// GLOBAL: PURBLEPLACE 0x010ba867
bool g_bMediaCenter;

// GLOBAL: PURBLEPLACE 0x010ba868
bool g_bMouseHidden;

// GLOBAL: PURBLEPLACE 0x010ba86a
bool g_bWindowActive;

bool g_AlreadyUsedCommandLine;

namespace
{
NodeBase* HitTestAt(int x, int y)
{
    if (!g_pRenderManager)
        return 0;
    for (unsigned int i = g_pRenderManager->topLevelNodes.count; i-- > 0;)
    {
        NodeBase* node = g_pRenderManager->topLevelNodes.data[i];
        if (!node || !node->visible)
            continue;
        NodeBase* hit = node->HitTest(x, y, false);
        if (hit)
            return hit;
    }
    if (g_pRenderManager->root)
        return g_pRenderManager->root->HitTest(x, y, false);
    return 0;
}

void DispatchMouseEvent(NodeBase* node, Event::GameEventId type, bool* buttons, int x, int y, bool control, bool shift,
                        int button, bool* handledOut = 0)
{
    if (!node)
        return;
    Event* event = Event::CreateGameEvent(type);
    if (!event)
        return;
    Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
    mouse->mouseButtons = buttons;
    mouse->x = x;
    mouse->y = y;
    mouse->control = control;
    mouse->shift = shift;
    mouse->button = button;
    node->HandleEvent(event);
    if (handledOut)
        *handledOut = mouse->handled;
    event->Delete();
}

void InsertFocusNode(UserInterface* ui, int key, NodeBase* node)
{
    SortedListI<NodeBase*>& list = ui->focusNodes;
    int pos = 0;
    while (pos < list.count && list.keys[pos] < key)
        ++pos;
    if (list.count >= list.capacity)
    {
        int newCapacity = list.capacity ? list.capacity * 2 : 4;
        int* newKeys = static_cast<int*>(realloc(list.keys, sizeof(int) * newCapacity));
        NodeBase** newValues = static_cast<NodeBase**>(realloc(list.values, sizeof(NodeBase*) * newCapacity));
        if (newKeys)
            list.keys = newKeys;
        if (newValues)
            list.values = newValues;
        if (!newKeys || !newValues)
            return;
        list.capacity = newCapacity;
    }
    for (int i = list.count; i > pos; --i)
    {
        list.keys[i] = list.keys[i - 1];
        list.values[i] = list.values[i - 1];
    }
    list.keys[pos] = key;
    list.values[pos] = node;
    ++list.count;
}

void RemoveFocusNode(UserInterface* ui, int key)
{
    SortedListI<NodeBase*>& list = ui->focusNodes;
    for (int i = 0; i < list.count; ++i)
    {
        if (list.keys[i] != key)
            continue;
        for (int j = i; j + 1 < list.count; ++j)
        {
            list.keys[j] = list.keys[j + 1];
            list.values[j] = list.values[j + 1];
        }
        --list.count;
        return;
    }
}
}
UserInterface::UserInterface()
{
    Initialize();
}

void UserInterface::Initialize()
{
    focusNodes.keys = 0;
    focusNodes.values = 0;
    focusNodes.count = 0;
    focusNodes.capacity = 0;
    currentFocus = -1;
    initialTabOverride = 0;
    lastHoverNode = 0;
    for (int i = 0; i < 3; ++i)
        mouseDownNodes[i] = 0;
    pressedFocusKey = -1;
    lastClickedNode = 0;
    lastClickTime = 0;
    lastFocusKey = -1;
    layoutWidth = 800;
    layoutHeight = 600;
    mouseX = 0;
    mouseY = 0;
    for (int i = 0; i < 3; ++i)
        mouseButtons[i] = false;
    layoutDirty = true;
    focusSetByMouse = false;
    offsetX = 0;
    offsetY = 0;
    renderWidth = 0;
    renderHeight = 0;
    lastInputKeyboard = m_bDefaultLastInputKeyboard;
    captureNode = 0;
    captureChanged = false;
}

Material* RenderManager::GetMaterial(MaterialType type) const
{
    if (type == DefaultMaterial)
        type = FirstMaterial;
    return materials[type];
}

HMONITOR__* RenderManager::GetAdapterMonitor()
{
    return monitor;
}

void RenderManager::GetMaxTextureSize(int* width, int* height) const
{
    *width = maxTextureWidth;
    *height = maxTextureHeight;
}

bool RenderManager::Is16Bit()
{
    return display->bitsPerPixel == 16;
}

void RenderManager::MarkSceneDirty()
{
    sceneDirty = true;
    redraw = true;
}

MaterialType RenderManager::MaterialClassFromPtr(const Material* material) const
{
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (materialClasses[i] == material)
            return static_cast<MaterialType>(i);
    }
    return UnknownMaterial;
}

void UserInterface::GetLayoutResolution(unsigned int* width, unsigned int* height)
{
    *width = layoutWidth;
    *height = layoutHeight;
}

bool UserInterface::IsLastInputKeyboard()
{
    return lastInputKeyboard;
}

void __stdcall UserInterface::SetLastInputAsKeyboard(bool keyboard)
{
    if (g_pUserInterface)
        g_pUserInterface->lastInputKeyboard = keyboard;
    m_bDefaultLastInputKeyboard = keyboard;
}

void UserInterface::MarkLayoutDirty()
{
    layoutDirty = true;
}

void UserInterface::SetCaptureNode(NodeBase* node)
{
    captureNode = node;
    captureChanged = true;
}

void UserInterface::SetInitialTabOverride(IEventListener* listener)
{
    initialTabOverride = listener;
}

void UserInterface::SetLayoutOffsetRect(unsigned int x, unsigned int y, unsigned int w, unsigned int h)
{
    if (this)
    {
        offsetX = x;
        offsetY = y;
        renderWidth = w;
        renderHeight = h;
    }
}

void UserInterface::SetLayoutResolution(unsigned int width, unsigned int height)
{
    layoutWidth = width;
    layoutHeight = height;
}

void UserInterface::UpdateLayout()
{
    if (layoutDirty)
    {
        if (g_pRenderManager->root)
            g_pRenderManager->root->UpdateZero();
        layoutDirty = false;
    }
}

void UserInterface::Access_OnNodeAccessible(NodeBase* node)
{
    (void)node;
}

void UserInterface::Access_OnNodeImport(NodeBase* parent, NodeBase* child, NodeBase* oldParent)
{
    (void)parent;
    (void)child;
    (void)oldParent;
}

void UserInterface::Access_ClipNode(NodeBase* node)
{
    (void)node;
}

bool __stdcall Engine_IsForegroundWindow()
{
    return g_bWindowActive;
}

bool __stdcall Engine_IsMediaCenter()
{
    return g_bMediaCenter;
}

void __stdcall Engine_ToggleCursor(bool show)
{
    if (!g_bMediaCenter)
        return;
    if (show)
    {
        if (g_bMouseHidden)
        {
            g_bMouseHidden = false;
            ShowCursor(TRUE);
        }
    }
    else if (!g_bMouseHidden)
    {
        g_bMouseHidden = true;
        ShowCursor(FALSE);
    }
}

void UserInterface::AddToDeleteList(NodeBase* node)
{
    if (node && pendingDeletion.Find(node) == static_cast<unsigned int>(-1))
        pendingDeletion.Add(node);
}

void UserInterface::RegisterNodeForFocus(NodeBase* node)
{
    if (!node)
        return;
    int key = 1;
    if (focusNodes.count > 0)
        key = focusNodes.keys[focusNodes.count - 1] + 1;
    node->tabIndex = static_cast<unsigned int>(key);
    InsertFocusNode(this, key, node);
}

static void ClearMouseReferences(UserInterface& ui, NodeBase* node)
{
    if (ui.lastHoverNode == node)
        ui.lastHoverNode = 0;
    if (ui.captureNode == node)
        ui.captureNode = 0;
    if (ui.lastClickedNode == node)
        ui.lastClickedNode = 0;
    for (int button = 0; button < 3; ++button)
        if (ui.mouseDownNodes[button] == node)
            ui.mouseDownNodes[button] = 0;
}

void UserInterface::UnRegisterNodeForFocus(NodeBase* node)
{
    if (!node)
        return;
    ClearMouseReferences(*this, node);
    for (int i = 0; i < focusNodes.count; ++i)
    {
        if (focusNodes.values[i] == node)
        {
            int key = focusNodes.keys[i];
            RemoveFocusNode(this, key);
            if (currentFocus == key)
                currentFocus = -1;
            return;
        }
    }
}

NodeBase* UserInterface::GetNodeFromTabIndex(unsigned int key)
{
    NodeBase* node = 0;
    if (focusNodes.TryGet(static_cast<int>(key), &node))
        return node;
    return 0;
}

void UserInterface::ReleaseCaptureNode()
{
    if (captureNode)
    {
        captureNode = 0;
        ProcessMouseMove(true);
    }
    captureNode = 0;
}

void UserInterface::SetFocus(NodeBase* node)
{
    if (!node)
    {
        ClearFocus();
        return;
    }
    if (static_cast<int>(node->tabIndex) == currentFocus)
        return;

    Event* check = Event::CreateGameEvent(Event::FocusCheck);
    if (check)
    {
        static_cast<Event_FocusCheck*>(check)->accepted = false;
        node->HandleEvent(check);
        bool accepted = static_cast<Event_FocusCheck*>(check)->accepted;
        check->Delete();
        if (!accepted)
        {
            NodeBase* previous = GetCurrentFocus();
            if (previous && node->IsDescendentOf(previous))
                return;
            ClearFocus();
            return;
        }
    }

    NodeBase* previous = GetCurrentFocus();
    if (previous && previous != node)
    {
        Event* lost = Event::CreateGameEvent(Event::FocusLost);
        if (lost)
        {
            previous->HandleEvent(lost);
            lost->Delete();
        }
    }
    Event* got = Event::CreateGameEvent(Event::FocusGot);
    if (got)
    {
        node->HandleEvent(got);
        got->Delete();
    }
    currentFocus = static_cast<int>(node->tabIndex);
    lastFocusKey = currentFocus;
    if (node->accessible)
    {
    }
}

__declspec(noinline) bool RenderManager::SaveScreenshotToMemory(unsigned int width, unsigned int height,
                                                                Array<unsigned char>& buffer, const wchar_t* fileName)
{
    (void)width;
    (void)height;
    (void)buffer;
    (void)fileName;
    return false;
}

template <class T> int SortedListI<T>::BinSearch(int key, int first, int end) const
{
    while (first != end)
    {
        int middle = first + (end - first) / 2;
        if (keys[middle] == key)
            return middle;
        if (keys[middle] > key)
            end = middle;
        else
            first = middle + 1;
    }
    return ~first;
}

template <class T> bool SortedListI<T>::TryGet(int key, T* value) const
{
    int index = BinSearch(key, 0, count);
    if (index < 0)
        return false;
    *value = values[index];
    return true;
}

NodeBase* UserInterface::GetCurrentFocus()
{
    if (currentFocus == -1)
        return 0;
    NodeBase* node;
    if (!focusNodes.TryGet(currentFocus, &node))
    {
        ClearFocus();
        return 0;
    }
    return node;
}

void UserInterface::ClearFocus()
{
    if (currentFocus == -1)
        return;
    NodeBase* node;
    if (focusNodes.TryGet(currentFocus, &node) == true)
    {
        Event* event = Event::CreateGameEvent(Event::FocusLost);
        node->HandleEvent(event);
        event->Delete();
    }
    currentFocus = -1;
}

void UserInterface::ClearFocusAndLastFocus()
{
    ClearFocus();
    lastFocusKey = -1;
}

void UserInterface::RemoveGlobalKeyHandler(IEventListener* listener)
{
    if (listener)
        globalKeyHandlers.FindRemove(listener);
}

void UserInterface::AddGlobalKeyHandler(IEventListener* listener)
{
    if (listener)
        globalKeyHandlers.Add(listener);
}

void UserInterface::AddGlobalMouseHandler(IEventListener* listener)
{
    if (listener)
        globalMouseHandlers.Add(listener);
}

void UserInterface::RemoveGlobalMouseHandler(IEventListener* listener)
{
    if (listener)
        globalMouseHandlers.FindRemove(listener);
}

void RenderManager::SetBack(const wchar_t* path)
{
    if (backgroundNode)
    {
        if (backgroundNode->parent)
            backgroundNode->DeleteSelf();
        else if (g_pUserInterface)
            g_pUserInterface->AddToDeleteList(backgroundNode);
        backgroundNode = 0;
    }
    if (path && *path && root)
    {
        NodeBase* node = NodeBase::Create(path, root);
        if (node)
        {
            node->MoveToBack();
            node->SetVisible(true);
            node->UpdateZero();
            backgroundNode = node;
        }
    }
    if (root)
        root->UpdateZero();
    MarkSceneDirty();
}

void UserInterface::UnregisterTopLevelNode(NodeBase* node)
{
    if (node && g_pRenderManager)
        g_pRenderManager->UnregisterTopLevelNode(node);
}

namespace
{
void(__stdcall* g_secondTimerCallback)();
DWORD g_secondTimerLast;

}

void __stdcall Engine_PollSecondTimer()
{
    if (!g_secondTimerCallback)
        return;
    DWORD now = GetTickCount();
    unsigned int guard = 0;
    while (g_secondTimerCallback && now - g_secondTimerLast >= 1000 && guard++ < 8)
    {
        g_secondTimerLast += 1000;
        void(__stdcall * callback)() = g_secondTimerCallback;
        callback();
    }
}

void __stdcall Engine_ResetTimer()
{
    ResetFrameClock();
    g_secondTimerLast = GetTickCount();
}

void __stdcall Engine_RegisterSecondTimer(void(__stdcall* callback)())
{
    g_secondTimerCallback = callback;
    g_secondTimerLast = GetTickCount();
}

void __stdcall Engine_SetLayout(unsigned int width, unsigned int height, bool resetLayout)
{
    if (!width || !height)
        return;
    if (g_pUserInterface)
    {
        g_pUserInterface->SetLayoutResolution(width, height);
        g_pUserInterface->SetLayoutOffsetRect(0, 0, width, height);
    }
    if (g_pRenderManager)
    {
        if (g_pRenderManager->display)
        {
            g_pRenderManager->display->width = width;
            g_pRenderManager->display->height = height;
        }
        if (resetLayout)
            g_pRenderManager->MarkSceneDirty();
        else
            g_pRenderManager->redraw = true;
    }
#ifdef MINESWEEPER_TARGET
    RefreshGameWindowLayout();
#else
    if (g_hRenderWindow)
        SetWindowPos(g_hRenderWindow, 0, 0, 0, static_cast<int>(width), static_cast<int>(height),
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
#endif
}

void __stdcall Engine_MakeMCEOwnerDrawn(HMENU menu)
{
    (void)menu;
}

// GLOBAL: PURBLEPLACE 0x010ba89c
BackStyle g_CurrentBackStyle;

// GLOBAL: PURBLEPLACE 0x010bb5e8
bool g_bDoubleDPI;

// GLOBAL: PURBLEPLACE 0x010bb5e9
bool g_bScaleToLowDPI;

// GLOBAL: PURBLEPLACE 0x010bb5f8
HWND g_hRenderWindow;

void UserInterface::LayoutToRender(int x, int y, int& outX, int& outY) const
{
    outX = x;
    outY = y;
    outX = static_cast<int>(static_cast<float>(renderWidth) / layoutWidth * outX);
    outY = static_cast<int>(static_cast<float>(renderHeight) / layoutHeight * outY);
    if (g_CurrentBackStyle == DefaultBackStyle && g_bDoubleDPI)
    {
        outX *= 2;
        outY *= 2;
    }
    outX += offsetX;
    outY += offsetY;
    outX = static_cast<int>(static_cast<float>(outX) / g_pRenderManager->renderScaleX);
    outY = static_cast<int>(static_cast<float>(outY) / g_pRenderManager->renderScaleY);
}

void UserInterface::ScreenToLayout(int x, int y, int* outX, int* outY) const
{
    RECT client;
    POINT point = {x, y};
    if (!g_hRenderWindow || !GetClientRect(g_hRenderWindow, &client) || IsRectEmpty(&client))
    {
        *outX = x;
        *outY = y;
        return;
    }
    ScreenToClient(g_hRenderWindow, &point);
    x = point.x - static_cast<int>(offsetX);
    y = point.y - static_cast<int>(offsetY);
    if (!renderWidth || !renderHeight)
    {
        *outX = x;
        *outY = y;
        return;
    }
    *outX = static_cast<int>(static_cast<double>(layoutWidth) / renderWidth * x);
    *outY = static_cast<int>(static_cast<double>(layoutHeight) / renderHeight * y);
}

namespace
{
unsigned int NextFocusFor(UserInterface* ui, int direction)
{
    NodeBase* current = ui->GetCurrentFocus();
    if (!current && ui->lastFocusKey != -1)
        ui->focusNodes.TryGet(ui->lastFocusKey, &current);
    if (current && current->handlesDirectionalFocus)
    {
        Event* event = Event::CreateGameEvent(Event::FocusGetNodeAtDir);
        if (!event)
            return static_cast<unsigned int>(-1);
        static_cast<Event_FocusGetNodeAtDir*>(event)->direction =
            static_cast<Event_FocusGetNodeAtDir::Direction>(direction);
        static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex = static_cast<unsigned int>(-1);
        current->HandleEvent(event);
        unsigned int result = static_cast<Event_FocusGetNodeAtDir*>(event)->tabIndex;
        event->Delete();
        return result;
    }

    if (ui->focusNodes.count <= 0)
        return static_cast<unsigned int>(-1);
    int startIndex = 0;
    for (int i = 0; i < ui->focusNodes.count; ++i)
    {
        if (ui->focusNodes.values[i] == current)
        {
            startIndex = i;
            break;
        }
    }
    int step = (direction == Event_FocusGetNodeAtDir::Up || direction == Event_FocusGetNodeAtDir::Left) ? -1 : 1;
    for (int attempt = 1; attempt <= ui->focusNodes.count; ++attempt)
    {
        int index = (startIndex + step * attempt) % ui->focusNodes.count;
        if (index < 0)
            index += ui->focusNodes.count;
        NodeBase* candidate = ui->focusNodes.values[index];
        if (!candidate || !candidate->tabStop)
            continue;
        return candidate->tabIndex;
    }
    return static_cast<unsigned int>(-1);
}
}

void UserInterface::ProcessMouseMove(bool force)
{
    if (!this || g_bMouseHidden)
        return;
    UpdateLayout();
    POINT point;
    if (!GetCursorPos(&point))
        return;
    int x = 0, y = 0;
    ScreenToLayout(point.x, point.y, &x, &y);
    bool moved = force || x != mouseX || y != mouseY;
    if (!moved)
        return;
    if (lastInputKeyboard)
        lastInputKeyboard = false;
    mouseX = x;
    mouseY = y;

    if (captureNode)
    {
        NodeBase* hit = HitTestAt(x, y);
        bool over = (hit == captureNode);
        if (captureChanged)
        {
            if (!over)
                DispatchMouseEvent(captureNode, Event::MouseLeave, mouseButtons, x, y, false, false, 0);
        }
        else if (over)
        {
            DispatchMouseEvent(captureNode, Event::MouseEnter, mouseButtons, x, y, false, false, 0);
        }
        captureChanged = over;
        lastHoverNode = captureNode;
        return;
    }

    NodeBase* hit = HitTestAt(x, y);
    if (hit == lastHoverNode)
        return;
    if (lastHoverNode)
        DispatchMouseEvent(lastHoverNode, Event::MouseLeave, mouseButtons, x, y, false, false, 0);
    lastHoverNode = hit;
    SetFocus(hit);
    if (hit)
        DispatchMouseEvent(hit, Event::MouseEnter, mouseButtons, x, y, false, false, 0);
}

NodeBase* UserInterface::HitTest()
{
    if (g_pRenderManager)
        g_pRenderManager->root->UpdateZero();
    return HitTestAt(mouseX, mouseY);
}

void UserInterface::UpdateMouseOverFocus()
{
    ProcessMouseMove(true);
}

void UserInterface::ProcessMouseDown(int button, __int64 lParam)
{
    StandardUpdate(0, 0.0f);
    if (button < 0 || button >= 3 || mouseButtons[button])
        return;
    mouseButtons[button] = true;
    bool control = (lParam & MK_CONTROL) != 0;
    bool shift = (lParam & MK_SHIFT) != 0;

    Event* event = Event::CreateGameEvent(Event::MouseDown);
    if (!event)
        return;
    Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
    mouse->mouseButtons = mouseButtons;
    mouse->x = mouseX;
    mouse->y = mouseY;
    mouse->control = control;
    mouse->shift = shift;
    mouse->button = button;
    mouse->handled = false;
    for (unsigned int i = 0; i < globalMouseHandlers.count; ++i)
    {
        IEventListener* listener = globalMouseHandlers.data[i];
        if (listener)
            listener->HandleEvent(event);
        if (mouse->handled)
            break;
    }
    if (mouse->handled)
    {
        event->Delete();
        return;
    }

    NodeBase* hit = 0;
    if (mouseX >= 0 && mouseY >= 0 && mouseX < static_cast<int>(layoutWidth) && mouseY < static_cast<int>(layoutHeight))
        hit = HitTestAt(mouseX, mouseY);
    if (hit)
    {
        mouseDownNodes[button] = hit;
        hit->HandleEvent(event);
        if (button == 0)
        {
            DWORD now = GetTickCount();
            if (hit == lastClickedNode &&
                static_cast<int>(now - static_cast<DWORD>(lastClickTime)) < static_cast<int>(GetDoubleClickTime()))
            {
                Event* doubleClick = Event::CreateGameEvent(Event::MouseDoubleClick);
                if (doubleClick)
                {
                    Event_Mouse* dm = static_cast<Event_Mouse*>(doubleClick);
                    dm->mouseButtons = mouseButtons;
                    dm->x = mouseX;
                    dm->y = mouseY;
                    dm->control = control;
                    dm->shift = shift;
                    dm->button = button;
                    hit->HandleEvent(doubleClick);
                    doubleClick->Delete();
                }
                lastClickedNode = 0;
            }
            else
            {
                lastClickedNode = hit;
                lastClickTime = static_cast<int>(now);
            }
            if (pressedFocusKey == -1 && currentFocus != -1 && static_cast<int>(hit->tabIndex) == currentFocus)
            {
                NodeBase* focusNode = 0;
                if (focusNodes.TryGet(currentFocus, &focusNode) && focusNode)
                {
                    Event* select = Event::CreateGameEvent(Event::FocusSelect);
                    if (select)
                    {
                        static_cast<Event_FocusSelect*>(select)->tabIndex = currentFocus;
                        static_cast<Event_FocusSelect*>(select)->shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                        focusNode->HandleEvent(select);
                        pressedFocusKey = static_cast<int>(focusNode->tabIndex);
                        select->Delete();
                    }
                }
            }
        }
    }
    event->Delete();
    ProcessMouseMove(false);
}

void UserInterface::ProcessMouseUp(int button, __int64 lParam)
{
    StandardUpdate(0, 0.0f);
    if (button < 0 || button >= 3 || !mouseButtons[button])
        return;
    mouseButtons[button] = false;
    bool control = (lParam & MK_CONTROL) != 0;
    bool shift = (lParam & MK_SHIFT) != 0;

    Event* global = Event::CreateGameEvent(Event::MouseGlobalRelease);
    if (global)
    {
        Event_Mouse* mouse = static_cast<Event_Mouse*>(global);
        mouse->mouseButtons = mouseButtons;
        mouse->x = mouseX;
        mouse->y = mouseY;
        mouse->control = control;
        mouse->shift = shift;
        mouse->button = button;
        mouse->handled = false;
        for (unsigned int i = 0; i < globalMouseHandlers.count; ++i)
        {
            IEventListener* listener = globalMouseHandlers.data[i];
            if (listener)
                listener->HandleEvent(global);
        }
        global->Delete();
    }

    NodeBase* down = mouseDownNodes[button];
    bool inside =
        mouseX >= 0 && mouseY >= 0 && mouseX < static_cast<int>(layoutWidth) && mouseY < static_cast<int>(layoutHeight);
    NodeBase* hit = inside ? HitTestAt(mouseX, mouseY) : 0;
    if (hit && down == hit)
    {
        ReleaseCaptureNode();
        DispatchMouseEvent(hit, Event::MouseRelease, mouseButtons, mouseX, mouseY, control, shift, button);
    }
    else if (down)
    {
        ReleaseCaptureNode();
        DispatchMouseEvent(down, Event::MouseReleaseOut, mouseButtons, mouseX, mouseY, control, shift, button);
    }
    if (button >= 0 && button < 3)
        mouseDownNodes[button] = 0;

    if (button == 0)
    {
        if (pressedFocusKey != -1 || currentFocus != -1)
        {
            Event* unselect = Event::CreateGameEvent(Event::FocusUnSelect);
            if (unselect)
            {
                Event_FocusUnSelect* focusEvent = static_cast<Event_FocusUnSelect*>(unselect);
                focusEvent->stillFocused = (currentFocus == pressedFocusKey);
                NodeBase* focusNode = 0;
                if (focusNodes.TryGet(pressedFocusKey, &focusNode) && focusNode && focusNode->interactive)
                    focusNode->HandleEvent(unselect);
                pressedFocusKey = -1;
                unselect->Delete();
            }
        }
    }
    ProcessMouseMove(false);
}

void UserInterface::ProcessMouseStatusBarClick(int part, __int64 lParam)
{
    StandardUpdate(0, 0.0f);
    if (part < 0 || part > 2)
        return;
    Event* event = Event::CreateGameEvent(Event::MouseStatusBarClick);
    if (!event)
        return;
    Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
    mouse->mouseButtons = mouseButtons;
    mouse->x = mouseX;
    mouse->y = mouseY;
    mouse->control = (lParam & MK_CONTROL) != 0;
    mouse->shift = (lParam & MK_SHIFT) != 0;
    mouse->button = part;
    for (unsigned int i = 0; i < globalMouseHandlers.count; ++i)
    {
        IEventListener* listener = globalMouseHandlers.data[i];
        if (listener)
            listener->HandleEvent(event);
    }
    event->Delete();
}

void UserInterface::ProcessKeyDown(unsigned short key)
{
    Event* event = Event::CreateGameEvent(Event::KeyDown);
    if (event)
    {
        Event_Key* keyEvent = static_cast<Event_Key*>(event);
        keyEvent->sender = 0;
        keyEvent->key = key;
        keyEvent->handled = false;
        for (unsigned int i = 0; i < globalKeyHandlers.count; ++i)
        {
            IEventListener* listener = globalKeyHandlers.data[i];
            if (listener)
                listener->HandleEvent(event);
            if (keyEvent->handled)
                break;
        }
        bool handled = keyEvent->handled;
        event->Delete();
        if (handled)
            return;
    }

    bool shiftHeld = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    if (key == VK_TAB)
    {
        lastInputKeyboard = true;
        if (focusNodes.count <= 0)
            return;
        NodeBase* oldFocus = 0;
        bool hasFocus = currentFocus != -1 && focusNodes.TryGet(currentFocus, &oldFocus) && oldFocus;
        NodeBase* nextFocus = 0;
        if (hasFocus && oldFocus->tabStop)
        {
            Event* tab = Event::CreateGameEvent(Event::FocusGetNextTabNode);
            if (tab)
            {
                static_cast<Event_FocusGetNextTabNode*>(tab)->tabIndex = static_cast<unsigned int>(-1);
                static_cast<Event_FocusGetNextTabNode*>(tab)->shiftHeld = shiftHeld;
                oldFocus->HandleEvent(tab);
                unsigned int result = static_cast<Event_FocusGetNextTabNode*>(tab)->tabIndex;
                if (result != static_cast<unsigned int>(-1))
                    focusNodes.TryGet(static_cast<int>(result), &nextFocus);
                tab->Delete();
            }
        }
        else if (currentFocus == -1)
        {
            if (initialTabOverride)
            {
                Event* tab = Event::CreateGameEvent(Event::FocusGetNextTabNode);
                if (tab)
                {
                    static_cast<Event_FocusGetNextTabNode*>(tab)->tabIndex = static_cast<unsigned int>(-1);
                    static_cast<Event_FocusGetNextTabNode*>(tab)->shiftHeld = shiftHeld;
                    initialTabOverride->HandleEvent(tab);
                    unsigned int result = static_cast<Event_FocusGetNextTabNode*>(tab)->tabIndex;
                    if (result != static_cast<unsigned int>(-1))
                        focusNodes.TryGet(static_cast<int>(result), &nextFocus);
                    tab->Delete();
                }
            }
            else
            {
                int startKey = lastFocusKey != -1 ? lastFocusKey : 0;
                int start = 0;
                if (!shiftHeld)
                {
                    while (start < focusNodes.count && focusNodes.keys[start] <= startKey)
                        ++start;
                    if (start >= focusNodes.count)
                        start = 0;
                }
                else
                {
                    start = focusNodes.count - 1;
                    while (start > 0 && focusNodes.keys[start] >= startKey)
                        --start;
                }
                for (int attempt = 0; attempt < focusNodes.count; ++attempt)
                {
                    int index = shiftHeld ? (start - attempt + focusNodes.count) % focusNodes.count
                                          : (start + attempt) % focusNodes.count;
                    NodeBase* candidate = focusNodes.values[index];
                    if (!candidate || !candidate->tabStop)
                        continue;
                    Event* check = Event::CreateGameEvent(Event::FocusCheck);
                    bool accepted = false;
                    if (check)
                    {
                        static_cast<Event_FocusCheck*>(check)->accepted = false;
                        candidate->HandleEvent(check);
                        accepted = static_cast<Event_FocusCheck*>(check)->accepted;
                        check->Delete();
                    }
                    if (accepted)
                    {
                        nextFocus = candidate;
                        break;
                    }
                }
            }
        }
        else
        {
            int startKey = currentFocus;
            int start = 0;
            if (!shiftHeld)
            {
                while (start < focusNodes.count && focusNodes.keys[start] <= startKey)
                    ++start;
                if (start >= focusNodes.count)
                    start = 0;
            }
            else
            {
                start = focusNodes.count - 1;
                while (start > 0 && focusNodes.keys[start] >= startKey)
                    --start;
            }
            for (int attempt = 0; attempt < focusNodes.count; ++attempt)
            {
                int index = shiftHeld ? (start - attempt + focusNodes.count) % focusNodes.count
                                      : (start + attempt) % focusNodes.count;
                NodeBase* candidate = focusNodes.values[index];
                if (!candidate || !candidate->tabStop)
                    continue;
                Event* check = Event::CreateGameEvent(Event::FocusCheck);
                bool accepted = false;
                if (check)
                {
                    static_cast<Event_FocusCheck*>(check)->accepted = false;
                    candidate->HandleEvent(check);
                    accepted = static_cast<Event_FocusCheck*>(check)->accepted;
                    check->Delete();
                }
                if (accepted)
                {
                    nextFocus = candidate;
                    break;
                }
            }
        }
        if (nextFocus && nextFocus->interactive)
            SetFocus(nextFocus);
        return;
    }

    int direction = -1;
    if (key == VK_DOWN)
        direction = Event_FocusGetNodeAtDir::Down;
    else if (key == VK_UP)
        direction = Event_FocusGetNodeAtDir::Up;
    else if (key == VK_LEFT)
        direction = Event_FocusGetNodeAtDir::Left;
    else if (key == VK_RIGHT)
        direction = Event_FocusGetNodeAtDir::Right;
    if (direction != -1)
    {
        lastInputKeyboard = true;
        unsigned int result = NextFocusFor(this, direction);
        if (result != static_cast<unsigned int>(-1))
        {
            NodeBase* node = 0;
            if (focusNodes.TryGet(static_cast<int>(result), &node) && node && node->interactive)
                SetFocus(node);
        }
        return;
    }

    if (key == VK_SPACE || key == VK_RETURN)
    {
        lastInputKeyboard = true;
        if (pressedFocusKey == -1 && currentFocus != -1)
        {
            NodeBase* focusNode = 0;
            if (focusNodes.TryGet(currentFocus, &focusNode) && focusNode && focusNode->interactive)
            {
                Event* select = Event::CreateGameEvent(Event::FocusSelect);
                if (select)
                {
                    static_cast<Event_FocusSelect*>(select)->tabIndex = -1;
                    static_cast<Event_FocusSelect*>(select)->shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                    focusNode->HandleEvent(select);
                    select->Delete();
                }
                pressedFocusKey = static_cast<int>(focusNode->tabIndex);
            }
        }
    }
}

void UserInterface::ProcessKeyUp(unsigned short key)
{
    Event* event = Event::CreateGameEvent(Event::KeyUp);
    if (event)
    {
        Event_Key* keyEvent = static_cast<Event_Key*>(event);
        keyEvent->sender = 0;
        keyEvent->key = key;
        keyEvent->handled = false;
        for (unsigned int i = 0; i < globalKeyHandlers.count; ++i)
        {
            IEventListener* listener = globalKeyHandlers.data[i];
            if (listener)
                listener->HandleEvent(event);
            if (keyEvent->handled)
                break;
        }
        bool handled = keyEvent->handled;
        event->Delete();
        if (handled)
            return;
    }
    if (key == VK_SPACE || key == VK_RETURN)
    {
        if (pressedFocusKey != -1 || currentFocus != -1)
        {
            Event* unselect = Event::CreateGameEvent(Event::FocusUnSelect);
            if (unselect)
            {
                static_cast<Event_FocusUnSelect*>(unselect)->stillFocused = (currentFocus == pressedFocusKey);
                NodeBase* focusNode = 0;
                if (focusNodes.TryGet(pressedFocusKey, &focusNode) && focusNode && focusNode->interactive)
                    focusNode->HandleEvent(unselect);
                pressedFocusKey = -1;
                unselect->Delete();
            }
        }
    }
}

void UserInterface::ProcessChar(unsigned short ch)
{
    (void)ch;
}

void UserInterface::LostFocusInternal()
{
    if (!this)
        return;
    for (int i = 0; i < 3; ++i)
    {
        if (mouseButtons[i])
            ProcessMouseUp(i, 0);
    }
    ReleaseCaptureNode();
    for (int i = 0; i < 3; ++i)
    {
        mouseDownNodes[i] = 0;
        mouseButtons[i] = false;
    }
    pressedFocusKey = -1;
}

void UserInterface::StandardUpdate(NodeBase* root, float deltaTime)
{
    (void)root;
    (void)deltaTime;
    for (unsigned int i = 0; i < pendingDeletion.count; ++i)
    {
        NodeBase* node = pendingDeletion.data[i];
        if (!node)
            continue;
        ClearMouseReferences(*this, node);
        if (node->topLevel && g_pRenderManager)
            g_pRenderManager->UnregisterTopLevelNode(node);
        delete node;
    }
    pendingDeletion.count = 0;
}

RenderManager::RenderManager()
    : backBufferFormat(0), clearColor(0), maxTextureWidth(0), maxTextureHeight(0), sceneDirty(false),
      clearBackground(false), monitor(0), materials(0), display(0), device(0), redraw(false), root(0),
      backgroundNode(0), renderScaleX(1.0f), renderScaleY(1.0f), suppressSprites(false), showFill(false), engineState(0)
{
    for (unsigned int i = 0; i < 3; ++i)
        materialClasses[i] = 0;
}

void RenderManager::RegisterTopLevelNode(NodeBase* node)
{
    topLevelNodes.Add(node);
    node->topLevel = true;
}

void RenderManager::UnregisterTopLevelNode(NodeBase* node)
{
    topLevelNodes.FindRemove(node);
    if (node)
        node->topLevel = false;
}

void __stdcall Engine_ShowContextMenu(bool show, int x, int y)
{
    (void)show;
    (void)x;
    (void)y;
}

static bool ShouldGoHighDPI(unsigned int width, unsigned int height)
{
    if (g_pUserInterface && width > g_pUserInterface->layoutWidth && height > g_pUserInterface->layoutHeight)
        return true;
    return Engine_IsMediaCenter() && width > 800;
}

static bool Engine_SetDPIInternal(bool doubleDpi)
{
    if (g_bDoubleDPI == doubleDpi)
        return true;
    g_bDoubleDPI = doubleDpi;
    if (g_pRenderManager)
        g_pRenderManager->MarkSceneDirty();
    return true;
}

static void SetDPIFromWindowSize()
{
    if (!g_hRenderWindow || !g_pRenderManager)
        return;
    RECT rect;
    if (!GetClientRect(g_hRenderWindow, &rect))
        return;
    unsigned int width = static_cast<unsigned int>(rect.right - rect.left);
    unsigned int height = static_cast<unsigned int>(rect.bottom - rect.top);
#ifdef MINESWEEPER_TARGET
    extern bool g_bMinesweeperStyle;
    if (g_bMinesweeperStyle && g_CurrentBackStyle == LoadingBackStyle)
    {
        ++width;
        ++height;
    }
#endif
    bool doubleDpi = ShouldGoHighDPI(width, height);
    Engine_SetDPIInternal(doubleDpi);
}

void __stdcall Engine_SetBackMode(BackStyle style, const wchar_t* path, bool force)
{
    if (g_CurrentBackStyle == style)
    {
        if (style == LoadingBackStyle && g_pRenderManager)
            g_pRenderManager->SetBack(path);
        return;
    }
    g_CurrentBackStyle = style;
    if (g_pRenderManager)
        g_pRenderManager->SetBack(style == LoadingBackStyle ? path : 0);
    SetDPIFromWindowSize();
    if (!force && g_pRenderManager)
        g_pRenderManager->MarkSceneDirty();
}

__declspec(noinline) void TextRenderer::Cleanup() {}

namespace
{
struct TextFontInfo
{
    unsigned int id;
    int size;
    int pointSize;
    wchar_t face[64];
    bool bold;
    bool italic;
    bool underline;
};

TextFontInfo g_textFonts[128];
unsigned int g_textFontCount;
}

bool GetTextFontDescription(unsigned int font, int* size, wchar_t* face, unsigned int faceCapacity, bool* bold,
                            bool* italic, bool* underline)
{
    for (unsigned int i = 0; i < g_textFontCount; ++i)
    {
        const TextFontInfo& info = g_textFonts[i];
        if (info.id != font)
            continue;
        if (size)
            *size = info.size;
        if (face && faceCapacity)
        {
            wcsncpy_s(face, faceCapacity, info.face, _TRUNCATE);
        }
        if (bold)
            *bold = info.bold;
        if (italic)
            *italic = info.italic;
        if (underline)
            *underline = info.underline;
        return true;
    }
    return false;
}

__declspec(noinline) bool TextRenderer::CreateDXFont(unsigned int* font, unsigned int size, const wchar_t* face,
                                                     bool bold, bool italic, bool underline)
{
    if (!font || !face || size < 4)
        return false;
    for (unsigned int i = 0; i < g_textFontCount; ++i)
    {
        TextFontInfo& info = g_textFonts[i];
        if (info.pointSize == static_cast<int>(size) && info.bold == bold && info.italic == italic &&
            info.underline == underline && !_wcsicmp(info.face, face))
        {
            *font = info.id;
            return true;
        }
    }
    if (g_textFontCount >= 128)
        return false;
    int dpi = (g_bDoubleDPI && !g_bScaleToLowDPI) ? 192 : 96;
    int pixelSize = MulDiv(static_cast<int>(size), dpi, 72);
    TextFontInfo& info = g_textFonts[g_textFontCount++];
    info.id = g_textFontCount;
    info.size = pixelSize;
    info.pointSize = static_cast<int>(size);
    wcsncpy_s(info.face, 64, face, _TRUNCATE);
    info.bold = bold;
    info.italic = italic;
    info.underline = underline;
    *font = info.id;
    return true;
}

__declspec(noinline) void __stdcall Engine_ShowHelp()
{
    static const wchar_t helpText[] =
        L"Purble Place Help\n\n"
        L"Game menu: start a new game, choose Options, view Statistics, or return to the Main Menu.\n\n"
        L"Build-a-Purble: choose colors and features for the hidden Purble, then press the green check mark to guess.\n\n"
        L"ComfyCakes: use the tool stations and arrow buttons to match the recipe shown at the top.\n\n"
        L"Purble Pairs: flip two cards to find matching pairs before time runs out.";
    MessageBoxW(g_hRenderWindow, helpText, L"Purble Place Help", MB_OK | MB_ICONINFORMATION);
}

#include "gdiplus_runtime.h"

Gdiplus::Status Gdiplus::Image::SetStatus(Status status) const
{
    const_cast<Image*>(this)->status = status;
    return status;
}

Gdiplus::Status Gdiplus::Graphics::SetStatus(Status status) const
{
    const_cast<Graphics*>(this)->status = status;
    return status;
}

void ForceDeleteGraphics(Gdiplus::Graphics* graphics)
{
    delete graphics;
}
