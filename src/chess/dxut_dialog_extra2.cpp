#include "dxut_ui.h"
#include "dxut.h"
#include <d3d9.h>
#include <d3dx9core.h>

double __stdcall DXUTGetTime();
bool __stdcall DXUTGetAutomation();

static bool s_dialogDrag;

struct DXUT_SCREEN_VERTEX
{
    float x, y, z, rhw;
    DWORD color;
    float u, v;
};

// FUNCTION: CHESS 0x01045421
long CDXUTDialog::OnRender(float elapsedTime)
{
    if (!m_pResourceManager || !m_pResourceManager->m_pStateBlock)
        return E_FAIL;
    if (s_fTimeRefresh > m_fLastRefreshTime)
    {
        m_fLastRefreshTime = DXUTGetTime();
        Refresh();
    }
    if (m_bVisible)
    {
        float left = static_cast<float>(m_rcClient.left);
        float top = static_cast<float>(m_rcClient.top);
        float right = static_cast<float>(m_rcClient.right) + left;
        float bottom = static_cast<float>(m_rcClient.bottom) + top;
        DXUT_SCREEN_VERTEX vertices[4];
        vertices[0].x = left;
        vertices[0].y = top;
        vertices[0].z = 0.5f;
        vertices[0].rhw = 1.0f;
        vertices[0].color = m_dwBackgroundColors[0];
        vertices[0].u = 0.0f;
        vertices[0].v = 0.5f;
        vertices[1].x = right;
        vertices[1].y = top;
        vertices[1].z = 0.5f;
        vertices[1].rhw = 1.0f;
        vertices[1].color = m_dwBackgroundColors[1];
        vertices[1].u = 1.0f;
        vertices[1].v = 0.5f;
        vertices[2].x = right;
        vertices[2].y = bottom;
        vertices[2].z = 0.5f;
        vertices[2].rhw = 1.0f;
        vertices[2].color = m_dwBackgroundColors[3];
        vertices[2].u = 1.0f;
        vertices[2].v = 1.0f;
        vertices[3].x = left;
        vertices[3].y = bottom;
        vertices[3].z = 0.5f;
        vertices[3].rhw = 1.0f;
        vertices[3].color = m_dwBackgroundColors[2];
        vertices[3].u = 0.0f;
        vertices[3].v = 1.0f;
        IDirect3DStateBlock9* stateBlock = m_pResourceManager->m_pStateBlock;
        IDirect3DDevice9* device = m_pResourceManager->m_pD3DDevice;
        stateBlock->Capture();
        device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
        device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
        device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
        device->SetVertexShader(0);
        device->SetPixelShader(0);
        device->SetRenderState(D3DRS_ZENABLE, FALSE);
        if (!m_bMinimized)
        {
            device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
            device->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, vertices, sizeof(DXUT_SCREEN_VERTEX));
        }
        device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        DXUTTextureNode* texture = GetTexture(0);
        device->SetTexture(0, texture->m_pTexture);
        m_pResourceManager->m_pSprite->Begin(D3DXSPRITE_DONOTSAVESTATE);
        if (m_bCaption)
        {
            RECT rc;
            rc.left = 0;
            rc.top = -m_nCaptionHeight;
            rc.right = m_rcClient.right;
            rc.bottom = 0;
            DrawSprite(&m_element, &rc);
            rc.left = 5;
            wchar_t title[256];
            wcscpy_s(title, 0x100, m_szTitle);
            if (m_bMinimized)
                wcscat_s(title, 0x100, L" (Minimized)");
            DrawTextW(title, &m_element, &rc, true, -1);
        }
        if (!m_bMinimized)
        {
            for (int i = 0; i < m_controls.GetSize(); ++i)
            {
                CDXUTControl* control = m_controls.GetAt(i);
                if (control != s_pControlFocus)
                    control->Render(device, elapsedTime);
            }
            if (s_pControlFocus && s_pControlFocus->m_pDialog == this)
                s_pControlFocus->Render(device, elapsedTime);
        }
        m_pResourceManager->m_pSprite->End();
        stateBlock->Apply();
    }
    return 0;
}

// FUNCTION: CHESS 0x0104584b
bool CDXUTDialog::MsgProc(HWND hWnd, unsigned int message, WPARAM wParam, LPARAM lParam)
{
    (void)hWnd;
    if (!m_bVisible)
        return false;
    if (DXUTGetAutomation() && (message == 513 || message == 515 || message == 256))
        m_pResourceManager->EnableKeyboardInputForAllDialogs();
    if (m_bCaption)
    {
        if (message == 513 || message == 515)
        {
            short x = static_cast<short> LOWORD(lParam);
            short y = static_cast<short> HIWORD(lParam);
            if (x >= m_rcClient.left && x < m_rcClient.left + m_rcClient.right && y >= m_rcClient.top &&
                y < m_rcClient.top + m_nCaptionHeight)
            {
                s_dialogDrag = true;
                SetCapture(DXUTGetHWND());
                return true;
            }
        }
        else if (message == 514)
        {
            short x = static_cast<short> LOWORD(lParam);
            short y = static_cast<short> HIWORD(lParam);
            if (s_dialogDrag && x >= m_rcClient.left && x < m_rcClient.left + m_rcClient.right && y >= m_rcClient.top &&
                y < m_rcClient.top + m_nCaptionHeight)
            {
                ReleaseCapture();
                m_bMinimized = !m_bMinimized;
                s_dialogDrag = false;
                return true;
            }
        }
    }
    if (m_bMinimized)
        return false;
    CDXUTControl* focus = s_pControlFocus;
    if (focus && focus->m_pDialog == this)
    {
        if (focus->CanHaveFocus() && focus->MsgProc(message, wParam, lParam))
            return true;
        focus = s_pControlFocus;
    }
    if (message > 0x101)
    {
        if (message < 0x104)
            return false;
        if (message > 0x105)
        {
            if (message <= 0x1ff || message > 0x20d || !m_bMouseInputEnabled)
                return false;
            POINT pt;
            pt.x = static_cast<short> LOWORD(lParam) - m_rcClient.left;
            pt.y = static_cast<short> HIWORD(lParam) - m_rcClient.top;
            if (m_bCaption)
                pt.y -= m_nCaptionHeight;
            if (!focus || focus->m_pDialog != this || !focus->CanHaveFocus() ||
                !focus->HandleMouse(message, pt, wParam, lParam))
            {
                CDXUTControl* hit = GetControlAtPoint(pt);
                if (hit && hit->CanHaveFocus())
                {
                    if (hit->HandleMouse(message, pt, wParam, lParam))
                        return true;
                }
                else if (message == 513)
                {
                    if (!s_pControlFocus || s_pControlFocus->m_pDialog != this)
                        return false;
                    s_pControlFocus->OnFocusOut();
                    s_pControlFocus = 0;
                }
                if (message == 512)
                    OnMouseMove(pt);
                return false;
            }
            return true;
        }
    }
    else
    {
        if (message < 0x100)
        {
            if (message == 3 || message == 5)
            {
                POINT pt = {-1, -1};
                OnMouseMove(pt);
            }
            else if (message == 28 && focus && focus->m_pDialog == this && focus->CanHaveFocus())
            {
                if (wParam)
                    s_pControlFocus->OnFocusIn();
                else
                    s_pControlFocus->OnFocusOut();
            }
            return false;
        }
    }
    if (focus && focus->m_pDialog == this && focus->CanHaveFocus() && focus->HandleKeyboard(message, wParam, lParam))
        return true;
    focus = s_pControlFocus;
    if (message != 256)
        return false;
    if (!focus || (focus->m_Type != 6 && focus->m_Type != 7))
    {
        for (int i = 0; i < m_controls.GetSize(); ++i)
        {
            CDXUTControl* control = m_controls.GetAt(i);
            if (control->m_dwHotkey == static_cast<int>(wParam))
            {
                control->OnHotkey();
                return true;
            }
        }
    }
    if (!m_bKeyboardInputEnabled)
        return false;
    if (wParam == VK_TAB)
        return OnCycleFocus((GetKeyState(VK_SHIFT) & 0x8000) == 0);
    if (wParam <= VK_END)
        return false;
    if (wParam > 0x26)
    {
        if (wParam <= 0x28 && focus)
            return OnCycleFocus(true);
        return false;
    }
    if (!focus)
        return false;
    return OnCycleFocus(false);
}
