#include <wchar.h>
#pragma once
#include "containers.h"

class NodeBase;
class IEventListener;
class Material;
struct HMONITOR__;
struct HWND__;
struct IDirect3DDevice9;

enum MaterialType
{
    DefaultMaterial = 0,
    FirstMaterial = 1,
    UnknownMaterial = 3
};

struct DisplaySettings
{
    HWND__* window;
    unsigned int width;
    unsigned int height;
    unsigned int bitsPerPixel;
    bool fullscreen;
};

// VTABLE: PURBLEPLACE 0x01034778
class TextRenderer
{
  public:
    virtual void Cleanup();
    virtual bool CreateDXFont(unsigned int* font, unsigned int size, const wchar_t* face, bool bold, bool italic,
                              bool underline);
};

class RenderManager
{
  public:
    RenderManager();
    void RegisterTopLevelNode(NodeBase* node);
    Material* GetMaterial(MaterialType type) const;
    HMONITOR__* GetAdapterMonitor();
    void GetMaxTextureSize(int* width, int* height) const;
    bool Is16Bit();
    void MarkSceneDirty();
    MaterialType MaterialClassFromPtr(const Material* material) const;
    void Render(bool present);
    void SetBack(const wchar_t* path);
    void SetBackground(bool enabled, unsigned int color);
    bool IsRGBRast() const;
    bool SaveScreenshotToMemory(unsigned int width, unsigned int height, Array<unsigned char>& buffer,
                                const wchar_t* fileName);
    void UnregisterTopLevelNode(NodeBase* node);

    unsigned int backBufferFormat;
    unsigned int clearColor;
    int maxTextureWidth;
    int maxTextureHeight;
    bool sceneDirty;
    bool clearBackground;
    HMONITOR__* monitor;
    Material** materials;
    DisplaySettings* display;
    IDirect3DDevice9* device;
    bool redraw;
    Material* materialClasses[3];
    NodeBase* root;
    Array<NodeBase*> topLevelNodes;
    NodeBase* backgroundNode;
    float renderScaleX;
    float renderScaleY;
    bool suppressSprites;
    bool showFill;
    int engineState;
};

class UserInterface
{
  public:
    UserInterface();
    void Initialize();
    void GetLayoutResolution(unsigned int* width, unsigned int* height);
    bool IsLastInputKeyboard();
    static void __stdcall SetLastInputAsKeyboard(bool keyboard);
    void MarkLayoutDirty();
    void SetCaptureNode(NodeBase* node);
    void ReleaseCaptureNode();
    void SetInitialTabOverride(IEventListener* listener);
    void SetLayoutOffsetRect(unsigned int x, unsigned int y, unsigned int w, unsigned int h);
    void SetLayoutResolution(unsigned int width, unsigned int height);
    void UpdateLayout();
    void Access_OnNodeAccessible(NodeBase* node);
    void Access_ClipNode(NodeBase* node);
    void Access_OnNodeImport(NodeBase* parent, NodeBase* child, NodeBase* oldParent);
    void AddToDeleteList(NodeBase* node);
    void RegisterNodeForFocus(NodeBase* node);
    void UnRegisterNodeForFocus(NodeBase* node);
    NodeBase* GetNodeFromTabIndex(unsigned int key);
    void SetFocus(NodeBase* node);
    NodeBase* GetCurrentFocus();
    void LayoutToRender(int x, int y, int& outX, int& outY) const;
    void ScreenToLayout(int x, int y, int* outX, int* outY) const;
    void ClearFocus();
    void ClearFocusAndLastFocus();
    void RemoveGlobalKeyHandler(IEventListener* listener);
    void AddGlobalKeyHandler(IEventListener* listener);
    void AddGlobalMouseHandler(IEventListener* listener);
    void RemoveGlobalMouseHandler(IEventListener* listener);
    void UnregisterTopLevelNode(NodeBase* node);
    void ProcessMouseMove(bool force);
    void UpdateMouseOverFocus();
    NodeBase* HitTest();
    void ProcessMouseDown(int button, __int64 lParam);
    void ProcessMouseUp(int button, __int64 lParam);
    void ProcessMouseStatusBarClick(int part, __int64 lParam);
    void ProcessKeyDown(unsigned short key);
    void ProcessKeyUp(unsigned short key);
    void ProcessChar(unsigned short ch);
    void StandardUpdate(NodeBase* root, float deltaTime);
    void LostFocusInternal();

    static bool m_bDefaultLastInputKeyboard;
    SortedListI<NodeBase*> focusNodes;
    int currentFocus;
    Array<IEventListener*> globalKeyHandlers;
    Array<IEventListener*> globalMouseHandlers;
    IEventListener* initialTabOverride;
    NodeBase* lastHoverNode;
    NodeBase* mouseDownNodes[3];
    int pressedFocusKey;
    NodeBase* lastClickedNode;
    int lastClickTime;
    int lastFocusKey;
    Array<NodeBase*> pendingDeletion;
    unsigned int layoutWidth;
    unsigned int layoutHeight;
    int mouseX;
    int mouseY;
    bool mouseButtons[3];
    bool layoutDirty;
    bool focusSetByMouse;
    unsigned int offsetX;
    unsigned int offsetY;
    unsigned int renderWidth;
    unsigned int renderHeight;
    bool lastInputKeyboard;
    NodeBase* captureNode;
    bool captureChanged;
};

class CommonControllerThread
{
  private:
    friend class UITile;
    void ActivateRumble(bool left, unsigned short strength);
    void DeactivateRumble(bool left);
};

extern CommonControllerThread* g_pCommonController;
extern class TextRenderer* g_pTextRenderer;

bool GetTextFontDescription(unsigned int font, int* size, wchar_t* face, unsigned int faceCapacity, bool* bold,
                            bool* italic, bool* underline);

extern RenderManager* g_pRenderManager;
extern bool g_bWindowActive;
extern TextRenderer* g_pTextRenderer;
extern UserInterface* g_pUserInterface;
bool __stdcall Engine_IsForegroundWindow();
void __stdcall Engine_ShowContextMenu(bool show, int x, int y);
bool __stdcall Engine_IsMediaCenter();
void __stdcall Engine_SetStatusBarText(unsigned int part, const wchar_t* text);
void __stdcall Engine_ToggleCursor(bool show);
void __stdcall Engine_ResetTimer();
void __stdcall Engine_ShowHelp();
enum BackStyle
{
    DefaultBackStyle = 0,
    LoadingBackStyle = 1
};
void __stdcall Engine_SetBackMode(BackStyle style, const wchar_t* path, bool force);
void __stdcall Engine_SetLayout(unsigned int width, unsigned int height, bool resetLayout);
bool __stdcall GetCommandLineFilename(wchar_t* path, unsigned int size);
bool __stdcall CheckCommandLineArg(const wchar_t* arg);
void __stdcall Engine_RegisterSecondTimer(void(__stdcall* callback)());
void __stdcall Engine_PollSecondTimer();
void __stdcall EatUserInputMessages(bool first, bool second);
extern bool g_AlreadyUsedCommandLine;
class Str;
Str __stdcall RequestGetUsername(unsigned long maxLength);

extern BackStyle g_CurrentBackStyle;
extern bool g_bDoubleDPI;
extern bool g_bScaleToLowDPI;
extern HWND__* g_hRenderWindow;
