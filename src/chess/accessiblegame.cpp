#include "accessible.h"
#include "game.h"

// FUNCTION: CHESS 0x0102a35a
long __stdcall AccessibleGame::accHitTest(long xLeft, long yTop, VARIANT* pvarChild)
{
    if (!pvarChild)
        return E_INVALIDARG;
    if (!m_hwnd)
        return E_FAIL;
    RECT rect;
    GetClientRect(m_hwnd, &rect);
    POINT point;
    point.x = rect.left;
    point.y = rect.top;
    ClientToScreen(m_hwnd, &point);
    rect.left = point.x;
    rect.top = point.y;
    point.x = rect.right;
    point.y = rect.bottom;
    ClientToScreen(m_hwnd, &point);
    rect.right = point.x;
    rect.bottom = point.y;
    if (rect.left > xLeft || xLeft > point.x || rect.top > yTop || yTop > point.y)
    {
        VariantInit(pvarChild);
        pvarChild->vt = VT_EMPTY;
        return S_FALSE;
    }
    if (m_tip->accHitTest(xLeft, yTop, pvarChild) == S_OK)
    {
        if (pvarChild->vt == VT_I4)
            pvarChild->lVal = 1;
    }
    else
    {
        for (int i = 0; i < 64; ++i)
        {
            if (m_tiles[i]->accHitTest(xLeft, yTop, pvarChild) == S_OK)
            {
                if (pvarChild->vt == VT_I4)
                    pvarChild->lVal = i + 2;
                return S_OK;
            }
        }
        VariantInit(pvarChild);
        pvarChild->lVal = 0;
        pvarChild->vt = VT_I4;
    }
    return S_OK;
}

// FUNCTION: CHESS 0x0102a472
long __stdcall AccessibleGame::accLocation(long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild)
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
    {
        LONG index = varChild.lVal;
        if (index < 1)
            return E_INVALIDARG;
        if (index > 65)
            return E_INVALIDARG;
        varChild.vt = VT_I4;
        varChild.lVal = 0;
        if (index == 1)
            return static_cast<IAccessible*>(m_tip)->accLocation(pxLeft, pyTop, pcxWidth, pcyHeight, varChild);
        return static_cast<IAccessible*>(m_tiles[index - 2])->accLocation(pxLeft, pyTop, pcxWidth, pcyHeight, varChild);
    }
    if (!m_hwnd)
        return E_FAIL;
    RECT rect;
    GetClientRect(m_hwnd, &rect);
    POINT point;
    point.x = rect.left;
    point.y = rect.top;
    ClientToScreen(m_hwnd, &point);
    rect.left = point.x;
    rect.top = point.y;
    point.x = rect.right;
    point.y = rect.bottom;
    ClientToScreen(m_hwnd, &point);
    rect.right = point.x;
    rect.bottom = point.y;
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.right - rect.left;
    *pcyHeight = rect.bottom - rect.top;
    return S_OK;
}

// FUNCTION: CHESS 0x0102a57b
long __stdcall AccessibleGame::accNavigate(long navDir, VARIANT varStart, VARIANT* pvarEndUpAt)
{
    if (varStart.vt != VT_I4)
        return E_INVALIDARG;
    if (varStart.lVal && (varStart.lVal < 1 || varStart.lVal > 65))
        return E_INVALIDARG;
    if (!pvarEndUpAt)
        return E_INVALIDARG;
    if (!varStart.lVal)
    {
        switch (navDir)
        {
        case 7:
            VariantInit(pvarEndUpAt);
            pvarEndUpAt->vt = VT_I4;
            pvarEndUpAt->lVal = 1;
            return S_OK;
        case 8:
            VariantInit(pvarEndUpAt);
            pvarEndUpAt->vt = VT_I4;
            pvarEndUpAt->lVal = 65;
            return S_OK;
        default:
            return E_FAIL;
        }
    }
    if (varStart.lVal == 1)
    {
        if (navDir > 0)
        {
            if (navDir <= 5)
            {
                VariantInit(pvarEndUpAt);
                pvarEndUpAt->vt = VT_I4;
                pvarEndUpAt->lVal = 2;
                return S_OK;
            }
            if (navDir == 6)
            {
                VariantInit(pvarEndUpAt);
                pvarEndUpAt->vt = VT_I4;
                pvarEndUpAt->lVal = 65;
            }
        }
        return S_OK;
    }
    int index = varStart.lVal - 2;
    switch (navDir)
    {
    case 1:
        VariantInit(pvarEndUpAt);
        pvarEndUpAt->vt = VT_I4;
        if (index >= 8)
            index -= 8;
        break;
    case 2:
        VariantInit(pvarEndUpAt);
        pvarEndUpAt->vt = VT_I4;
        if (index < 56)
            index += 8;
        break;
    case 3:
        VariantInit(pvarEndUpAt);
        pvarEndUpAt->vt = VT_I4;
        if (index % 8)
            --index;
        break;
    case 4:
    {
        VariantInit(pvarEndUpAt);
        pvarEndUpAt->vt = VT_I4;
        int next = index + 1;
        if ((index + 1) % 8 == 0)
            next = index;
        pvarEndUpAt->lVal = next + 2;
        return S_OK;
    }
    case 5:
        VariantInit(pvarEndUpAt);
        pvarEndUpAt->vt = VT_I4;
        pvarEndUpAt->lVal = varStart.lVal == 65 ? 1 : varStart.lVal + 1;
        return S_OK;
    case 6:
        VariantInit(pvarEndUpAt);
        pvarEndUpAt->vt = VT_I4;
        pvarEndUpAt->lVal = varStart.lVal - 1;
        return S_OK;
    default:
        return E_FAIL;
    }
    pvarEndUpAt->lVal = index + 2;
    return S_OK;
}

// FUNCTION: CHESS 0x0102a7b9
long __stdcall AccessibleGame::get_accDescription(VARIANT varChild, BSTR* pszDescription)
{
    if (varChild.vt != VT_I4)
        return E_INVALIDARG;
    if (varChild.lVal && (varChild.lVal < 1 || varChild.lVal > 65))
        return E_INVALIDARG;
    if (!pszDescription)
        return E_INVALIDARG;
    if (!varChild.lVal)
        return S_FALSE;
    LONG index = varChild.lVal;
    varChild.lVal = 0;
    varChild.vt = VT_I4;
    if (index == 1)
        return static_cast<IAccessible*>(m_tip)->get_accDescription(varChild, pszDescription);
    return static_cast<IAccessible*>(m_tiles[index - 2])->get_accDescription(varChild, pszDescription);
}
// FUNCTION: CHESS 0x0102ab5a
AccessibleGame::AccessibleGame(HWND hwnd, Game* game)
{
    m_refCount = 0;
    m_hwnd = hwnd;
    m_game = game;
    m_tip = new AccessibleTip(this, game);
    m_tip->AddRef();
    for (int y = 0; y < 8; ++y)
    {
        for (int x = 0; x < 8; ++x)
        {
            m_tiles[y * 8 + x] = new AccessibleTile(this, game, x, y);
            m_tiles[y * 8 + x]->AddRef();
        }
    }
    for (int i = 0; i < 3; ++i)
    {
        m_buttons[i] = new AccessibleButton(this, game, i);
        m_buttons[i]->AddRef();
    }
}
