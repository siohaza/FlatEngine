#include "accessible.h"
#include "game.h"
#include <string.h>

long __stdcall AccessibleBase::QueryInterface(const GUID&, void** ppvObject)
{
    if (ppvObject)
        *ppvObject = 0;
    return E_NOINTERFACE;
}

unsigned long __stdcall AccessibleBase::AddRef()
{
    return 1;
}

unsigned long __stdcall AccessibleBase::Release()
{
    return 0;
}

long __stdcall AccessibleBase::GetTypeInfoCount(unsigned int*)
{
    return E_NOTIMPL;
}

long __stdcall AccessibleBase::GetTypeInfo(unsigned int, unsigned long, ITypeInfo**)
{
    return E_NOTIMPL;
}

long __stdcall AccessibleBase::GetIDsOfNames(const GUID&, LPOLESTR*, unsigned int, unsigned long, long*)
{
    return E_NOTIMPL;
}

long __stdcall AccessibleBase::Invoke(long, const GUID&, unsigned long, unsigned short, DISPPARAMS*, VARIANT*,
                                      EXCEPINFO*, unsigned int*)
{
    return E_NOTIMPL;
}

long __stdcall AccessibleBase::get_accParent(IDispatch** ppdispParent)
{
    if (ppdispParent)
        *ppdispParent = 0;
    return S_FALSE;
}

long __stdcall AccessibleBase::get_accChildCount(long* pcountChildren)
{
    if (!pcountChildren)
        return E_INVALIDARG;
    *pcountChildren = 0;
    return S_OK;
}

long __stdcall AccessibleBase::get_accChild(VARIANT, IDispatch** ppdispChild)
{
    if (!ppdispChild)
        return E_INVALIDARG;
    *ppdispChild = 0;
    return S_OK;
}

long __stdcall AccessibleBase::get_accName(VARIANT, BSTR* pszName)
{
    if (pszName)
        *pszName = 0;
    return S_FALSE;
}

long __stdcall AccessibleBase::get_accValue(VARIANT, BSTR*)
{
    return DISP_E_MEMBERNOTFOUND;
}

long __stdcall AccessibleBase::get_accDescription(VARIANT, BSTR* pszDescription)
{
    if (pszDescription)
        *pszDescription = 0;
    return S_FALSE;
}

long __stdcall AccessibleBase::get_accRole(VARIANT, VARIANT* pvarRole)
{
    if (!pvarRole)
        return E_INVALIDARG;
    pvarRole->vt = VT_EMPTY;
    return S_OK;
}

long __stdcall AccessibleBase::get_accState(VARIANT, VARIANT* pvarState)
{
    if (!pvarState)
        return E_INVALIDARG;
    pvarState->vt = VT_I4;
    pvarState->lVal = 0;
    return S_OK;
}

long __stdcall AccessibleBase::get_accHelp(VARIANT varChild, BSTR* pszHelp)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    return pszHelp ? S_FALSE : E_INVALIDARG;
}

long __stdcall AccessibleBase::get_accHelpTopic(BSTR*, VARIANT, long*)
{
    return S_FALSE;
}

long __stdcall AccessibleBase::get_accKeyboardShortcut(VARIANT, BSTR*)
{
    return S_FALSE;
}

long __stdcall AccessibleBase::get_accFocus(VARIANT* pvarChild)
{
    if (!pvarChild)
        return E_INVALIDARG;
    pvarChild->lVal = 0;
    pvarChild->vt = VT_I4;
    return S_OK;
}

long __stdcall AccessibleBase::get_accSelection(VARIANT*)
{
    return DISP_E_MEMBERNOTFOUND;
}

long __stdcall AccessibleBase::get_accDefaultAction(VARIANT varChild, BSTR* pszDefaultAction)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    return pszDefaultAction ? S_FALSE : E_INVALIDARG;
}

long __stdcall AccessibleBase::accSelect(long, VARIANT)
{
    return E_INVALIDARG;
}

long __stdcall AccessibleBase::accLocation(long*, long*, long*, long*, VARIANT)
{
    return E_INVALIDARG;
}

long __stdcall AccessibleBase::accNavigate(long, VARIANT, VARIANT*)
{
    return DISP_E_MEMBERNOTFOUND;
}

long __stdcall AccessibleBase::accHitTest(long, long, VARIANT* pvarChild)
{
    if (!pvarChild)
        return E_INVALIDARG;
    pvarChild->vt = VT_EMPTY;
    return S_FALSE;
}

long __stdcall AccessibleBase::accDoDefaultAction(VARIANT varChild)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    return varChild.lVal ? E_INVALIDARG : DISP_E_MEMBERNOTFOUND;
}

long __stdcall AccessibleBase::put_accName(VARIANT, BSTR)
{
    return DISP_E_MEMBERNOTFOUND;
}

long __stdcall AccessibleBase::put_accValue(VARIANT, BSTR)
{
    return DISP_E_MEMBERNOTFOUND;
}

int g_AccTileWidth = 0;
int g_AccTileHeight = 0;

extern "C" const GUID _IID_IAccessible = {0x618736e0, 0x3c3d, 0x11cf, {0x81, 0x0c, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}};
extern "C" const GUID _IID_IDispatch = {0x00020400, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
extern "C" const GUID _IID_IUnknown = {0x00000000, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

// FUNCTION: CHESS 0x01029f72
long __stdcall AccessibleButton::accDoDefaultAction(VARIANT varChild)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    return varChild.lVal ? E_INVALIDARG : DISP_E_MEMBERNOTFOUND;
}

// FUNCTION: CHESS 0x01029f9a
long __stdcall AccessibleButton::accHitTest(long xLeft, long yTop, VARIANT* pvarChild)
{
    if (!pvarChild)
        return E_INVALIDARG;
    RECT rect;
    m_game->GetButtonLocation(0, &rect);
    if (xLeft < rect.left || xLeft >= rect.right || yTop < rect.top || yTop >= rect.bottom)
    {
        VariantInit(pvarChild);
        pvarChild->vt = VT_EMPTY;
        return S_FALSE;
    }
    VariantInit(pvarChild);
    pvarChild->lVal = 0;
    pvarChild->vt = VT_I4;
    return S_OK;
}

// FUNCTION: CHESS 0x0102a003
long __stdcall AccessibleButton::accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight,
                                             VARIANT varChild)
{
    if (!pxLeft)
        return E_INVALIDARG;
    if (!pyTop)
        return E_INVALIDARG;
    if (!pcxWidth)
        return E_INVALIDARG;
    if (!pcyHeight)
        return E_INVALIDARG;
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    RECT rect;
    m_game->GetButtonLocation(0, &rect);
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.right - rect.left;
    *pcyHeight = rect.bottom - rect.top;
    return S_OK;
}

// FUNCTION: CHESS 0x0102a083
long __stdcall AccessibleButton::get_accDefaultAction(VARIANT varChild, BSTR* pszDefaultAction)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    return pszDefaultAction ? S_FALSE : E_INVALIDARG;
}

// FUNCTION: CHESS 0x0102a0b1
long __stdcall AccessibleButton::get_accName(VARIANT varChild, BSTR* pszName)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pszName)
        return E_INVALIDARG;
    *pszName = SysAllocString(L"Button");
    return S_OK;
}

// FUNCTION: CHESS 0x0102a0ed
long __stdcall AccessibleButton::get_accParent(IDispatch** ppdispParent)
{
    if (!ppdispParent)
        return E_INVALIDARG;
    *ppdispParent = static_cast<IDispatch*>(m_parent);
    if (m_parent)
        m_parent->AddRef();
    return S_OK;
}

// FUNCTION: CHESS 0x0102a11d
long __stdcall AccessibleButton::get_accState(VARIANT varChild, VARIANT* pvarState)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    pvarState->vt = VT_I4;
    pvarState->lVal = 0x100000;
    if (m_game->GetButtonFocus(m_id))
        pvarState->lVal |= 4;
    return S_OK;
}

// FUNCTION: CHESS 0x0102a163
unsigned long __stdcall AccessibleButton::Release()
{
    unsigned long result = m_refCount - 1;
    --m_refCount;
    if (!m_refCount)
    {
        delete this;
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x0102a184
long __stdcall AccessibleButton::get_accDescription(VARIANT varChild, BSTR* pszDescription)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pszDescription)
        return E_INVALIDARG;
    Str text = m_game->GetButtonText(0);
    *pszDescription = SysAllocString(text.text);
    return S_OK;
}

// FUNCTION: CHESS 0x0102a1d7
AccessibleButton::AccessibleButton(IAccessible* parent, Game* game, int id)
{
    m_refCount = 0;
    m_parent = parent;
    m_game = game;
    m_id = id;
}

// FUNCTION: CHESS 0x0102a1fe
AccessibleGame::~AccessibleGame()
{
    if (m_tip)
    {
        m_tip->Release();
        m_tip = 0;
    }
    for (int i = 0; i < 64; ++i)
    {
        if (m_tiles[i])
        {
            m_tiles[i]->Release();
            m_tiles[i] = 0;
        }
    }
    for (int i = 0; i < 3; ++i)
    {
        if (m_buttons[i])
        {
            m_buttons[i]->Release();
            m_buttons[i] = 0;
        }
    }
}

// FUNCTION: CHESS 0x0102a27a
long __stdcall AccessibleGame::get_accChildCount(long* pcountChildren)
{
    if (!pcountChildren)
        return E_INVALIDARG;
    *pcountChildren = 65;
    return S_OK;
}

// FUNCTION: CHESS 0x0102a299
long __stdcall AccessibleGame::get_accChild(VARIANT varChild, IDispatch** ppdispChild)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!ppdispChild)
        return E_INVALIDARG;
    if (!varChild.lVal)
    {
        *ppdispChild = this;
        AddRef();
    }
    else if (varChild.lVal == 1)
    {
        *ppdispChild = m_tip;
        m_tip->AddRef();
    }
    else
    {
        *ppdispChild = m_tiles[varChild.lVal - 2];
        m_tiles[varChild.lVal - 2]->AddRef();
    }
    return S_OK;
}

// FUNCTION: CHESS 0x0102a2fa
long __stdcall AccessibleGame::accDoDefaultAction(VARIANT varChild)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!varChild.lVal)
        return S_OK;
    LONG index = varChild.lVal;
    varChild.lVal = 0;
    varChild.vt = VT_I4;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->accDoDefaultAction(varChild);
    return static_cast<IAccessible*>(m_tiles[index - 2])->accDoDefaultAction(varChild);
}

// FUNCTION: CHESS 0x0102a718
long __stdcall AccessibleGame::accSelect(long flagsSelect, VARIANT varChild)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (!varChild.lVal)
        return DISP_E_MEMBERNOTFOUND;
    if (varChild.lVal < 1)
        return E_INVALIDARG;
    if (varChild.lVal > 65)
        return E_INVALIDARG;
    return E_FAIL;
}

// FUNCTION: CHESS 0x0102a74d
long __stdcall AccessibleGame::get_accDefaultAction(VARIANT varChild, BSTR* pszDefaultAction)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!pszDefaultAction)
        return E_INVALIDARG;
    if (!varChild.lVal)
        return S_FALSE;
    LONG index = varChild.lVal;
    varChild.lVal = 0;
    varChild.vt = VT_I4;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->get_accDefaultAction(varChild, pszDefaultAction);
    return static_cast<IAccessible*>(m_tiles[index - 2])->get_accDefaultAction(varChild, pszDefaultAction);
}

// FUNCTION: CHESS 0x0102a825
long __stdcall AccessibleGame::get_accHelp(VARIANT varChild, BSTR* pszHelp)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!pszHelp)
        return E_INVALIDARG;
    if (!varChild.lVal)
        return S_FALSE;
    LONG index = varChild.lVal;
    varChild.lVal = 0;
    varChild.vt = VT_I4;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->get_accHelp(varChild, pszHelp);
    return static_cast<IAccessible*>(m_tiles[index - 2])->get_accHelp(varChild, pszHelp);
}

// FUNCTION: CHESS 0x0102a891
long __stdcall AccessibleGame::get_accHelpTopic(BSTR* pszHelpFile, VARIANT varChild, long* pidTopic)
{
    if (!pszHelpFile)
        return E_INVALIDARG;
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!pidTopic)
        return E_INVALIDARG;
    if (!varChild.lVal)
        return S_FALSE;
    LONG index = varChild.lVal;
    varChild.vt = VT_I4;
    varChild.lVal = 0;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->get_accHelpTopic(pszHelpFile, varChild, pidTopic);
    return static_cast<IAccessible*>(m_tiles[index - 2])->get_accHelpTopic(pszHelpFile, varChild, pidTopic);
}

// FUNCTION: CHESS 0x0102a907
long __stdcall AccessibleGame::get_accKeyboardShortcut(VARIANT varChild, BSTR* pszKeyboardShortcut)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!pszKeyboardShortcut)
        return E_INVALIDARG;
    if (!varChild.lVal)
        return S_FALSE;
    LONG index = varChild.lVal;
    varChild.lVal = 0;
    varChild.vt = VT_I4;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->get_accKeyboardShortcut(varChild, pszKeyboardShortcut);
    return static_cast<IAccessible*>(m_tiles[index - 2])->get_accKeyboardShortcut(varChild, pszKeyboardShortcut);
}

// FUNCTION: CHESS 0x0102a973
long __stdcall AccessibleGame::get_accName(VARIANT varChild, BSTR* pszName)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!pszName)
        return E_INVALIDARG;
    HWND hwnd = m_hwnd;
    if (!hwnd)
        return E_FAIL;
    if (!varChild.lVal)
    {
        WCHAR buffer[1024];
        SendMessageW(hwnd, WM_GETTEXT, 1024, reinterpret_cast<LPARAM>(buffer));
        *pszName = SysAllocString(buffer);
        return S_OK;
    }
    LONG index = varChild.lVal;
    VARIANT varChildSelf;
    varChildSelf.lVal = 0;
    varChildSelf.vt = VT_I4;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->get_accName(varChildSelf, pszName);
    return static_cast<IAccessible*>(m_tiles[index - 2])->get_accName(varChildSelf, pszName);
}

// FUNCTION: CHESS 0x0102aa34
long __stdcall AccessibleGame::get_accParent(IDispatch** ppdispParent)
{
    if (!ppdispParent)
        return E_INVALIDARG;
    *ppdispParent = 0;
    return S_FALSE;
}

// FUNCTION: CHESS 0x0102aa51
long __stdcall AccessibleGame::get_accRole(VARIANT varChild, VARIANT* pvarRole)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!pvarRole)
        return E_INVALIDARG;
    if (!varChild.lVal)
    {
        pvarRole->vt = VT_I4;
        pvarRole->lVal = ROLE_SYSTEM_CLIENT;
        return S_OK;
    }
    LONG index = varChild.lVal;
    varChild.lVal = 0;
    varChild.vt = VT_I4;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->get_accRole(varChild, pvarRole);
    return static_cast<IAccessible*>(m_tiles[index - 2])->get_accRole(varChild, pvarRole);
}

// FUNCTION: CHESS 0x0102aac7
long __stdcall AccessibleGame::get_accState(VARIANT varChild, VARIANT* pvarState)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!pvarState)
        return E_INVALIDARG;
    if (!varChild.lVal)
    {
        pvarState->lVal = 0;
        pvarState->vt = VT_I4;
        return S_OK;
    }
    LONG index = varChild.lVal;
    varChild.lVal = 0;
    varChild.vt = VT_I4;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->get_accState(varChild, pvarState);
    return static_cast<IAccessible*>(m_tiles[index - 2])->get_accState(varChild, pvarState);
}

// FUNCTION: CHESS 0x0102ab39
unsigned long __stdcall AccessibleGame::Release()
{
    unsigned long result = m_refCount - 1;
    --m_refCount;
    if (!m_refCount)
    {
        delete this;
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x0102ac6d
long __stdcall AccessibleButton::GetTypeInfoCount(unsigned int* pctinfo)
{
    return E_NOTIMPL;
}

// FUNCTION: CHESS 0x0102ac75
long __stdcall AccessibleButton::Invoke(long dispIdMember, const GUID& riid, unsigned long lcid, unsigned short wFlags,
                                        DISPPARAMS* pDispParams, VARIANT* pVarResult, EXCEPINFO* pExcepInfo,
                                        unsigned int* puArgErr)
{
    return E_NOTIMPL;
}

// FUNCTION: CHESS 0x0102ac7d
long __stdcall AccessibleTip::get_accChildCount(long* pcountChildren)
{
    if (!pcountChildren)
        return E_INVALIDARG;
    *pcountChildren = 0;
    return S_OK;
}

// FUNCTION: CHESS 0x0102ac99
long __stdcall AccessibleTip::get_accChild(VARIANT varChild, IDispatch** ppdispChild)
{
    if (!ppdispChild)
        return E_INVALIDARG;
    *ppdispChild = 0;
    return S_OK;
}

// FUNCTION: CHESS 0x0102acb5
long __stdcall AccessibleTile::accDoDefaultAction(VARIANT varChild)
{
    if (varChild.vt != VT_I4 || varChild.lVal)
        return E_INVALIDARG;
    m_game->DoDefaultAction(m_x, m_y);
    return S_OK;
}

// FUNCTION: CHESS 0x0102ace5
long __stdcall AccessibleTile::accHitTest(long xLeft, long yTop, VARIANT* pvarChild)
{
    if (!pvarChild)
        return E_INVALIDARG;
    int x = 0;
    int y = 0;
    m_game->GetTileLocation(m_x, m_y, &x, &y);
    if (xLeft < x - g_AccTileWidth / 2 || xLeft >= x + g_AccTileWidth / 2 || yTop < y - g_AccTileHeight / 2 ||
        yTop >= y + g_AccTileHeight / 2)
    {
        VariantInit(pvarChild);
        pvarChild->vt = VT_EMPTY;
        return S_FALSE;
    }
    VariantInit(pvarChild);
    pvarChild->lVal = 0;
    pvarChild->vt = VT_I4;
    return S_OK;
}

// FUNCTION: CHESS 0x0102ad7c
long __stdcall AccessibleTile::accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild)
{
    if (!pxLeft)
        return E_INVALIDARG;
    if (!pyTop)
        return E_INVALIDARG;
    if (!pcxWidth)
        return E_INVALIDARG;
    if (!pcyHeight)
        return E_INVALIDARG;
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    int x = 0;
    int y = 0;
    m_game->GetTileLocation(m_x, m_y, &x, &y);
    *pxLeft = x - g_AccTileWidth / 2;
    *pyTop = y - g_AccTileHeight / 2;
    *pcxWidth = 2 * (g_AccTileWidth / 2);
    *pcyHeight = 2 * (g_AccTileHeight / 2);
    return S_OK;
}

// FUNCTION: CHESS 0x0102ae37
long __stdcall AccessibleTile::get_accDefaultAction(VARIANT varChild, BSTR* pszDefaultAction)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pszDefaultAction)
        return E_INVALIDARG;
    *pszDefaultAction = SysAllocString(L"Push");
    return S_OK;
}

// FUNCTION: CHESS 0x0102ae73
long __stdcall AccessibleTile::get_accFocus(VARIANT* pvarChild)
{
    if (!pvarChild)
        return E_INVALIDARG;
    pvarChild->lVal = 0;
    pvarChild->vt = VT_I4;
    return S_OK;
}

// FUNCTION: CHESS 0x0102ae95
long __stdcall AccessibleTip::get_accHelpTopic(BSTR* pszHelpFile, VARIANT varChild, long* pidTopic)
{
    return S_FALSE;
}

// FUNCTION: CHESS 0x0102ae9b
long __stdcall AccessibleTip::get_accKeyboardShortcut(VARIANT varChild, BSTR* pszKeyboardShortcut)
{
    return S_FALSE;
}

// FUNCTION: CHESS 0x0102aea1
long __stdcall AccessibleTile::get_accState(VARIANT varChild, VARIANT* pvarState)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    pvarState->vt = VT_I4;
    pvarState->lVal = 0x100000;
    if (m_game->GetTileFocus(m_x, m_y))
        pvarState->lVal |= 4;
    return S_OK;
}

long __stdcall AccessibleTip::QueryInterface(const GUID& riid, void** ppvObject)
{
    if (!ppvObject)
        return E_INVALIDARG;
    if (memcmp(&riid, &_IID_IAccessible, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&riid, &_IID_IDispatch, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&riid, &_IID_IUnknown, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    *ppvObject = 0;
    return E_NOINTERFACE;
}

unsigned long __stdcall AccessibleTip::AddRef()
{
    return ++m_refCount;
}

long __stdcall AccessibleTile::QueryInterface(const GUID& riid, void** ppvObject)
{
    if (!ppvObject)
        return E_INVALIDARG;
    if (memcmp(&riid, &_IID_IAccessible, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&riid, &_IID_IDispatch, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&riid, &_IID_IUnknown, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    *ppvObject = 0;
    return E_NOINTERFACE;
}

unsigned long __stdcall AccessibleTile::AddRef()
{
    return ++m_refCount;
}

long __stdcall AccessibleGame::QueryInterface(const GUID& riid, void** ppvObject)
{
    if (!ppvObject)
        return E_INVALIDARG;
    if (memcmp(&riid, &_IID_IAccessible, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&riid, &_IID_IDispatch, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&riid, &_IID_IUnknown, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    *ppvObject = 0;
    return E_NOINTERFACE;
}

unsigned long __stdcall AccessibleGame::AddRef()
{
    return ++m_refCount;
}

long __stdcall AccessibleTip::get_accParent(IDispatch** ppdispParent)
{
    if (!ppdispParent)
        return E_INVALIDARG;
    *ppdispParent = static_cast<IDispatch*>(m_parent);
    if (m_parent)
        m_parent->AddRef();
    return S_OK;
}

long __stdcall AccessibleTip::get_accRole(VARIANT varChild, VARIANT* pvarRole)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pvarRole)
        return E_INVALIDARG;
    pvarRole->vt = VT_I4;
    pvarRole->lVal = 16;
    return S_OK;
}

long __stdcall AccessibleTile::get_accParent(IDispatch** ppdispParent)
{
    if (!ppdispParent)
        return E_INVALIDARG;
    *ppdispParent = static_cast<IDispatch*>(m_parent);
    if (m_parent)
        m_parent->AddRef();
    return S_OK;
}

long __stdcall AccessibleTile::get_accName(VARIANT varChild, BSTR* pszName)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pszName)
        return E_INVALIDARG;
    Str text = m_game->GetTileDescription(m_x, m_y);
    *pszName = SysAllocString(text.text);
    return S_OK;
}

long __stdcall AccessibleButton::get_accRole(VARIANT varChild, VARIANT* pvarRole)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pvarRole)
        return E_INVALIDARG;
    pvarRole->vt = VT_I4;
    pvarRole->lVal = 16;
    return S_OK;
}
// FUNCTION: CHESS 0x0102aeea
unsigned long __stdcall AccessibleTile::Release()
{
    unsigned long result = m_refCount - 1;
    --m_refCount;
    if (!m_refCount)
    {
        delete this;
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x0102af0b
long __stdcall AccessibleTile::get_accDescription(VARIANT varChild, BSTR* pszDescription)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pszDescription)
        return E_INVALIDARG;
    Str text = m_game->GetTileDescription(m_x, m_y);
    *pszDescription = SysAllocString(text.text);
    return S_OK;
}

// FUNCTION: CHESS 0x0102af62
AccessibleTile::AccessibleTile(IAccessible* parent, Game* game, int x, int y)
{
    m_refCount = 0;
    m_parent = parent;
    m_game = game;
    m_x = x;
    m_y = y;
}

// FUNCTION: CHESS 0x0102af8f
long __stdcall AccessibleButton::QueryInterface(const GUID& riid, void** ppvObject)
{
    if (!ppvObject)
        return E_INVALIDARG;
    if (memcmp(&riid, &_IID_IAccessible, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&riid, &_IID_IDispatch, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&riid, &_IID_IUnknown, sizeof(GUID)) == 0)
    {
        *ppvObject = this;
        AddRef();
        return S_OK;
    }
    *ppvObject = 0;
    return E_NOINTERFACE;
}

// FUNCTION: CHESS 0x0102b015
long __stdcall AccessibleTip::accHitTest(long xLeft, long yTop, VARIANT* pvarChild)
{
    if (!pvarChild)
        return E_INVALIDARG;
    RECT rect;
    m_game->GetTipLocation(&rect);
    if (xLeft < rect.left || xLeft >= rect.right || yTop < rect.top || yTop >= rect.bottom)
    {
        VariantInit(pvarChild);
        pvarChild->vt = VT_EMPTY;
        return S_FALSE;
    }
    VariantInit(pvarChild);
    pvarChild->lVal = 0;
    pvarChild->vt = VT_I4;
    return S_OK;
}

// FUNCTION: CHESS 0x0102b07c
long __stdcall AccessibleTip::accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild)
{
    if (!pxLeft)
        return E_INVALIDARG;
    if (!pyTop)
        return E_INVALIDARG;
    if (!pcxWidth)
        return E_INVALIDARG;
    if (!pcyHeight)
        return E_INVALIDARG;
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    RECT rect;
    m_game->GetTipLocation(&rect);
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.right - rect.left;
    *pcyHeight = rect.bottom - rect.top;
    return S_OK;
}

// FUNCTION: CHESS 0x0102b0fb
long __stdcall AccessibleTip::accNavigate(long navDir, VARIANT varStart, VARIANT* pvarEndUpAt)
{
    return DISP_E_MEMBERNOTFOUND;
}

// FUNCTION: CHESS 0x0102b103
long __stdcall AccessibleTip::accSelect(long flagsSelect, VARIANT varChild)
{
    return E_INVALIDARG;
}

// FUNCTION: CHESS 0x0102b10b
long __stdcall AccessibleTip::get_accName(VARIANT varChild, BSTR* pszName)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pszName)
        return E_INVALIDARG;
    *pszName = SysAllocString(L"Tip");
    return S_OK;
}

// FUNCTION: CHESS 0x0102b147
long __stdcall AccessibleTile::get_accRole(VARIANT varChild, VARIANT* pvarRole)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pvarRole)
        return E_INVALIDARG;
    pvarRole->vt = VT_I4;
    pvarRole->lVal = 16;
    return S_OK;
}

// FUNCTION: CHESS 0x0102b179
long __stdcall AccessibleTip::get_accState(VARIANT varChild, VARIANT* pvarState)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    pvarState->vt = VT_I4;
    pvarState->lVal = m_game->IsTipVisible() ? 0 : STATE_SYSTEM_INVISIBLE;
    return S_OK;
}

// FUNCTION: CHESS 0x0102b1be
long __stdcall AccessibleTip::get_accValue(VARIANT varChild, BSTR* pszValue)
{
    return DISP_E_MEMBERNOTFOUND;
}

// FUNCTION: CHESS 0x0102b1c6
long __stdcall AccessibleTip::get_accSelection(VARIANT* pvarSelectedChildren)
{
    return DISP_E_MEMBERNOTFOUND;
}

// FUNCTION: CHESS 0x0102b1ce
unsigned long __stdcall AccessibleTip::Release()
{
    unsigned long result = m_refCount - 1;
    --m_refCount;
    if (!m_refCount)
    {
        delete this;
        return 0;
    }
    return result;
}

// FUNCTION: CHESS 0x0102b1ef
long __stdcall AccessibleTip::get_accDescription(VARIANT varChild, BSTR* pszDescription)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal)
        return E_INVALIDARG;
    if (!pszDescription)
        return E_INVALIDARG;
    Str text = m_game->GetTipText();
    *pszDescription = SysAllocString(text.text);
    return S_OK;
}

// FUNCTION: CHESS 0x0102b240
AccessibleTip::AccessibleTip(IAccessible* parent, Game* game)
{
    m_refCount = 0;
    m_parent = parent;
    m_game = game;
}

// FUNCTION: CHESS 0x0108488f
unsigned long __stdcall AccessibleButton::AddRef()
{
    return ++m_refCount;
}
