#include "dxut_ui.h"
#include <math.h>

// FUNCTION: CHESS 0x0104201b
void CDXUTControl::UpdateRects()
{
    SetRect(&m_rcBoundingBox, m_x, m_y, m_x + m_width, m_y + m_height);
}

// FUNCTION: CHESS 0x01042701
void CDXUTControl::OnFocusIn()
{
    m_bHasFocus = true;
}

// FUNCTION: CHESS 0x01042706
void CDXUTControl::OnFocusOut()
{
    m_bHasFocus = false;
}

// FUNCTION: CHESS 0x0104270b
void CDXUTControl::SetLocation(int x, int y)
{
    m_x = x;
    m_y = y;
    UpdateRects();
}

// FUNCTION: CHESS 0x01042725
void CDXUTControl::SetSize(int width, int height)
{
    m_width = width;
    m_height = height;
    UpdateRects();
}

// FUNCTION: CHESS 0x01042b8b
void CDXUTControl::SetTextColor(DWORD color)
{
    CDXUTElement* element = m_Elements.GetAt(0);
    if (element)
        element->m_FontColor.m_StateColors[0] = color;
}

// FUNCTION: CHESS 0x0104374a
void DXUTBlendColor::Init(DWORD defaultColor, DWORD color1, DWORD color2)
{
    for (int i = 0; i < 6; ++i)
        m_StateColors[i] = defaultColor;
    m_StateColors[1] = color1;
    m_StateColors[2] = color2;
    m_CurrentColor = D3DXCOLOR(color2);
}

// FUNCTION: CHESS 0x010437c6
void DXUTBlendColor::Blend(unsigned int state, float elapsedTime, float rate)
{
    D3DXCOLOR color(m_StateColors[state]);
    float scaledTime = elapsedTime * 30.0;
    float factor = pow(rate, scaledTime);
    float inverse = 1.0f - factor;
    m_CurrentColor.r = (color.r - m_CurrentColor.r) * inverse + m_CurrentColor.r;
    m_CurrentColor.g = (color.g - m_CurrentColor.g) * inverse + m_CurrentColor.g;
    m_CurrentColor.b = (color.b - m_CurrentColor.b) * inverse + m_CurrentColor.b;
    m_CurrentColor.a = inverse * (color.a - m_CurrentColor.a) + m_CurrentColor.a;
}

// FUNCTION: CHESS 0x0104388f
void CDXUTElement::SetTexture(unsigned int texture, RECT* rect, DWORD color)
{
    m_iTexture = texture;
    if (rect)
        m_rcTexture = *rect;
    else
        SetRectEmpty(&m_rcTexture);
    m_TextureColor.Init(color, 0xC8808080, 0);
}

// FUNCTION: CHESS 0x010438d1
void CDXUTElement::SetFont(unsigned int font, DWORD color, DWORD stateColor)
{
    m_iFont = font;
    m_dwFontColor = stateColor;
    m_FontColor.Init(color, 0xC8808080, 0);
}

// FUNCTION: CHESS 0x010438f8
void CDXUTElement::Refresh()
{
    m_TextureColor.m_CurrentColor = D3DXCOLOR(m_TextureColor.m_StateColors[2]);
    m_FontColor.m_CurrentColor = D3DXCOLOR(m_FontColor.m_StateColors[2]);
}

// FUNCTION: CHESS 0x01044455
long CDXUTControl::SetElement(unsigned int index, CDXUTElement* element)
{
    if (!element)
        return E_INVALIDARG;
    for (unsigned int i = m_Elements.GetSize(); i <= index; ++i)
    {
        CDXUTElement* newElement = new CDXUTElement;
        if (!newElement)
            return E_OUTOFMEMORY;
        long result = m_Elements.Add(newElement);
        if (result < 0)
        {
            delete newElement;
            return result;
        }
    }
    memcpy(m_Elements.GetAt(index), element, sizeof(CDXUTElement));
    return S_OK;
}

// FUNCTION: CHESS 0x010444c9
void CDXUTControl::Refresh()
{
    m_bMouseOver = false;
    m_bHasFocus = false;
    for (int i = 0; i < m_Elements.GetSize(); ++i)
        m_Elements.GetAt(i)->Refresh();
}

// FUNCTION: CHESS 0x01046bc0
CDXUTControl::CDXUTControl(CDXUTDialog* dialog)
{
    m_Type = 0;
    m_ID = 0;
    m_index = 0;
    m_bMouseOver = false;
    m_bHasFocus = false;
    m_bIsDefault = false;
    m_pDialog = 0;
    m_x = 0;
    m_y = 0;
    m_width = 0;
    m_height = 0;
    m_bEnabled = true;
    m_bVisible = true;
    memset(&m_rcBoundingBox, 0, sizeof(m_rcBoundingBox));
    (void)dialog;
}

// FUNCTION: CHESS 0x01046c0b
void CDXUTControl::Render(IDirect3DDevice9* device, float elapsedTime)
{
    (void)device;
    (void)elapsedTime;
}

// FUNCTION: CHESS 0x01046c0e
bool CDXUTControl::HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam)
{
    (void)message;
    (void)wParam;
    (void)lParam;
    return false;
}

bool CDXUTControl::MsgProc(unsigned int message, WPARAM wParam, LPARAM lParam)
{
    (void)message;
    (void)wParam;
    (void)lParam;
    return false;
}

// FUNCTION: CHESS 0x01046c13
bool CDXUTControl::HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam)
{
    (void)message;
    (void)point;
    (void)wParam;
    (void)lParam;
    return false;
}

// FUNCTION: CHESS 0x01046c18
void CDXUTControl::OnMouseEnter()
{
    m_bMouseOver = true;
}

// FUNCTION: CHESS 0x01046c1d
void CDXUTControl::OnMouseLeave()
{
    m_bMouseOver = false;
}

// FUNCTION: CHESS 0x01046c22
void CDXUTControl::SetEnabled(bool enabled)
{
    m_bEnabled = enabled;
}

// FUNCTION: CHESS 0x01046c31
bool CDXUTControl::GetEnabled()
{
    return m_bEnabled;
}

// FUNCTION: CHESS 0x01046c35
void CDXUTControl::SetVisible(bool visible)
{
    m_bVisible = visible;
}

// FUNCTION: CHESS 0x01046c44
bool CDXUTControl::GetVisible()
{
    return m_bVisible;
}

// FUNCTION: CHESS 0x01046c48
CDXUTControl::~CDXUTControl()
{
    for (int i = 0; i < m_Elements.GetSize(); ++i)
    {
        delete m_Elements.GetAt(i);
        m_Elements.GetAt(i) = 0;
    }
    m_Elements.SetSize(0);
}

// FUNCTION: CHESS 0x01046d3a
int CDXUTControl::ContainsPoint(POINT point)
{
    return PtInRect(&m_rcBoundingBox, point);
}

long CDXUTControl::OnInit()
{
    return 0;
}

bool CDXUTControl::CanHaveFocus()
{
    return false;
}

void CDXUTControl::OnHotkey() {}
