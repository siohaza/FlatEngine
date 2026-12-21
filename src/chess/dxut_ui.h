#pragma once

#include <windows.h>
#include <d3d9.h>
#include <d3dx9math.h>
#include "move.h"

class CDXUTDialog;
class CDXUTControl;
class CDXUTElement;
class CDXUTDialogResourceManager;
class CDXUTComboBoxItem;
struct ID3DXFont;
struct ID3DXSprite;

struct DXUTFontNode
{
    wchar_t m_strFont[260];
    ID3DXFont* m_pFont;
    int m_nHeight;
    int m_nWeight;
};

struct DXUTTextureNode
{
    wchar_t m_strFilename[260];
    IDirect3DTexture9* m_pTexture;
    int m_nWidth;
    int m_nHeight;
};

class CDXUTDialogResourceManager
{
  public:
    CDXUTDialogResourceManager();
    ~CDXUTDialogResourceManager();
    long OnCreateDevice(IDirect3DDevice9* device);
    long OnResetDevice();
    void OnLostDevice();
    void OnDestroyDevice();
    bool RegisterDialog(CDXUTDialog* dialog);
    void EnableKeyboardInputForAllDialogs();
    bool MsgProc(HWND hWnd, unsigned int message, WPARAM wParam, LPARAM lParam);
    int AddFont(const wchar_t* name, long height, long weight);
    int AddTexture(const wchar_t* filename);
    int CreateFontW(unsigned int index);
    int CreateTexture(unsigned int index);

    IDirect3DStateBlock9* m_pStateBlock;
    ID3DXSprite* m_pSprite;
    CGrowableArray<CDXUTDialog*> m_dialogs;
    CGrowableArray<DXUTTextureNode*> m_textures;
    CGrowableArray<DXUTFontNode*> m_fonts;
    IDirect3DDevice9* m_pD3DDevice;
};

struct DXUTBlendColor
{
    void Init(DWORD defaultColor, DWORD color1, DWORD color2);
    void Blend(unsigned int state, float elapsedTime, float rate);
    void SetState(unsigned int state, DWORD color)
    {
        m_StateColors[state] = color;
    }

    DWORD m_StateColors[6];
    D3DXCOLOR m_CurrentColor;
};

struct CDXUTElement
{
    void SetTexture(unsigned int texture, RECT* rect, DWORD color);
    void SetFont(unsigned int font, DWORD color, DWORD stateColor);
    void Refresh();

    DWORD m_iTexture;
    DWORD m_iFont;
    DWORD m_dwFontColor;
    RECT m_rcTexture;
    DXUTBlendColor m_TextureColor;
    DXUTBlendColor m_FontColor;
};

class CDXUTControl
{
  public:
    CDXUTControl(CDXUTDialog* dialog);
    virtual ~CDXUTControl();
    virtual long OnInit();
    virtual void Refresh();
    virtual void Render(IDirect3DDevice9* device, float elapsedTime);
    virtual bool MsgProc(unsigned int message, WPARAM wParam, LPARAM lParam);
    virtual bool HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam);
    virtual bool HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam);
    virtual bool CanHaveFocus();
    virtual void OnFocusIn();
    virtual void OnFocusOut();
    virtual void OnMouseEnter();
    virtual void OnMouseLeave();
    virtual void OnHotkey();
    virtual int ContainsPoint(POINT point);
    virtual void SetEnabled(bool enabled);
    virtual bool GetEnabled();
    virtual void SetVisible(bool visible);
    virtual bool GetVisible();
    virtual void SetTextColor(DWORD color);

    void SetLocation(int x, int y);
    void SetSize(int width, int height);
    long SetElement(unsigned int index, CDXUTElement* element);

    bool m_bVisible;
    bool m_bMouseOver;
    bool m_bHasFocus;
    bool m_bIsDefault;
    int m_x;
    int m_y;
    int m_width;
    int m_height;
    CDXUTDialog* m_pDialog;
    int m_index;
    CGrowableArray<CDXUTElement*> m_Elements;
    int m_ID;
    int m_Type;
    int m_dwHotkey;
    bool m_bEnabled;
    RECT m_rcBoundingBox;

  protected:
    virtual void UpdateRects();
};

class CDXUTStatic : public CDXUTControl
{
  public:
    CDXUTStatic(CDXUTDialog* dialog);
    virtual ~CDXUTStatic();
    virtual void Render(IDirect3DDevice9* device, float elapsedTime);
    long SetText(const wchar_t* text);

    wchar_t m_strText[260];
};

class CDXUTButton : public CDXUTStatic
{
  public:
    CDXUTButton(CDXUTDialog* dialog);
    virtual ~CDXUTButton();
    virtual void Render(IDirect3DDevice9* device, float elapsedTime);
    virtual bool HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam);
    virtual bool HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam);
    virtual bool CanHaveFocus();
    virtual void OnHotkey();
    virtual int ContainsPoint(POINT point);

    bool m_bPressed;
};

struct CDXUTElementHolder
{
    DWORD m_dwType;
    DWORD m_dwState;
    CDXUTElement m_Element;
};

class CDXUTCheckBox : public CDXUTButton
{
  public:
    CDXUTCheckBox(CDXUTDialog* dialog);
    virtual ~CDXUTCheckBox();
    virtual void Render(IDirect3DDevice9* device, float elapsedTime);
    virtual bool HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam);
    virtual bool HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam);
    virtual void OnHotkey();
    virtual int ContainsPoint(POINT point);
    virtual void UpdateRects();
    virtual void SetCheckedInternal(bool checked, bool sendEvent);

    bool m_bChecked;
    RECT m_rcCheckBox;
    RECT m_rcText;
};

class CDXUTComboBoxItem
{
  public:
    wchar_t m_strText[256];
    DWORD m_value;
    RECT m_rcItem;
    bool m_bVisible;
};

class CDXUTScrollBar : public CDXUTControl
{
  public:
    CDXUTScrollBar(CDXUTDialog* dialog);
    virtual ~CDXUTScrollBar();
    virtual void Render(IDirect3DDevice9* device, float elapsedTime);
    virtual void UpdateRects();
    virtual bool HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam);
    bool HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam);

    void SetPageSize(int pageSize);
    void ShowItem(int item);
    void Scroll(int amount);
    void SetTrackRange(int start, int end);

    bool m_bShowArrows;
    RECT m_rcArrowUp;
    RECT m_rcArrowDown;
    RECT m_rcTrack;
    RECT m_rcThumb;
    int m_nPosition;
    int m_nPageSize;
    int m_nStart;
    int m_nEnd;
    POINT m_ptDrag;
    int m_nDragState;
    double m_fLastClickTime;

  protected:
    void UpdateThumbRect();
    void Cap();
};

class CDXUTComboBox : public CDXUTButton
{
  public:
    CDXUTComboBox(CDXUTDialog* dialog);
    virtual ~CDXUTComboBox();
    virtual void Render(IDirect3DDevice9* device, float elapsedTime);
    virtual void UpdateRects();
    virtual bool HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam);
    virtual bool HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam);
    virtual bool CanHaveFocus();
    virtual void OnFocusOut();
    virtual void OnHotkey();
    virtual void SetTextColor(DWORD color);
    virtual long OnInit();

    long AddItem(const wchar_t* text, DWORD data);
    bool ContainsItem(const wchar_t* text, int start);
    int FindItem(const wchar_t* text, int start);
    DWORD GetSelectedData();
    long SetSelectedByData(DWORD data);
    void RemoveAllItems();

    int m_iSelected;
    int m_iHighlighted;
    int m_nDropDownHeight;
    CDXUTScrollBar m_scrollBar;
    int m_nArrowWidth;
    bool m_bDropDown;
    RECT m_rcSelection;
    RECT m_rcArrowButton;
    RECT m_rcDropDown;
    RECT m_rcDropDownItems;
    CGrowableArray<CDXUTComboBoxItem*> m_items;
};

class CDXUTDialog
{
  public:
    CDXUTDialog();
    ~CDXUTDialog();
    void Init(CDXUTDialogResourceManager* resourceManager, bool registerDialog = true);

    static CDXUTControl* s_pControlFocus;
    static CDXUTControl* s_pControlPressed;
    static double s_fTimeRefresh;

    void SetCallback(void(__stdcall* callback)(unsigned int, int, CDXUTControl*, void*), void* userContext);
    void RequestFocus(CDXUTControl* control);
    static void ClearFocus();
    void SendEvent(unsigned int eventId, bool force, CDXUTControl* control);
    void SetBackgroundColors(DWORD color0, DWORD color1, DWORD color2, DWORD color3);
    CDXUTControl* GetControlAtPoint(POINT point);
    CDXUTElement* GetDefaultElement(unsigned int type, unsigned int state);
    CDXUTControl* GetControl(int id, unsigned int type, bool visibleOnly);
    static CDXUTControl* __stdcall GetNextControl(CDXUTControl* control);
    static CDXUTControl* __stdcall GetPrevControl(CDXUTControl* control);
    void FocusDefaultControl();
    void Refresh();
    void RemoveAllControls();
    long SetDefaultElement(unsigned int type, unsigned int state, CDXUTElement* element);
    long InitControl(CDXUTControl* control);
    long AddControl(CDXUTControl* control);
    long AddStatic(int id, const wchar_t* text, int x, int y, int width, int height, bool isDefault,
                   CDXUTStatic** outStatic);
    long AddButton(int id, const wchar_t* text, int x, int y, int width, int height, unsigned int hotkey,
                   bool isDefault, CDXUTButton** outButton);
    long AddCheckBox(int id, const wchar_t* text, int x, int y, int width, int height, bool checked,
                     unsigned int hotkey, bool isDefault, CDXUTCheckBox** outCheckBox);
    long AddComboBox(int id, int x, int y, int width, int height, unsigned int hotkey, bool isDefault,
                     CDXUTComboBox** outCombo);
    DXUTFontNode* GetFont(unsigned int index);
    DXUTTextureNode* GetTexture(unsigned int index);
    long SetFont(unsigned int index, const wchar_t* fontName, long height, long weight);
    long SetTexture(unsigned int index, const wchar_t* filename);
    long DrawSprite(CDXUTElement* element, RECT* rect);
    long DrawTextW(const wchar_t* text, CDXUTElement* element, RECT* rect, bool shadow, int noSizeChange);
    bool OnCycleFocus(bool forward);
    long OnRender(float elapsedTime);
    bool MsgProc(HWND hWnd, unsigned int message, WPARAM wParam, LPARAM lParam);

    bool m_bEventDispatchEnabled;
    bool m_bKeyboardInputEnabled;
    bool m_bMouseInputEnabled;
    int m_dwSpareState;
    double m_fLastRefreshTime;
    CDXUTControl* m_pControlMouseOver;
    bool m_bVisible;
    bool m_bCaption;
    bool m_bMinimized;
    wchar_t m_szTitle[256];
    RECT m_rcClient;
    int m_nCaptionHeight;
    DWORD m_dwBackgroundColors[4];
    CDXUTDialogResourceManager* m_pResourceManager;
    void(__stdcall* m_pCallback)(unsigned int, int, CDXUTControl*, void*);
    void* m_pCallbackUserContext;
    CGrowableArray<int> m_textureIndices;
    CGrowableArray<int> m_fontIndices;
    CGrowableArray<CDXUTControl*> m_controls;
    CGrowableArray<CDXUTElementHolder*> m_defaultElements;
    CDXUTElement m_element;
    CDXUTDialog* m_pNextDialog;
    CDXUTDialog* m_pPreviousDialog;

  private:
    friend class CDXUTDialogResourceManager;
    void InitDefaultElements();
    void SetNextDialog(CDXUTDialog* nextDialog);
    void OnMouseMove(POINT point);
};

extern CDXUTDialog g_HUD;
