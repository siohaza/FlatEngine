#include "button.h"
#include "dxut.h"

// FUNCTION: CHESS 0x0102f34b
Button::Button(const Str& label, const Str& text3, const Str& text4, float left, float top, float width, float height,
               float field3bc, float field3c0, float field3c4, float field3c8)
    : Str(label), m_text1(Str(0x7d), 8, 0xffffffff, true), m_text2(Str(0x7d), 8, 0xffffffff, true), m_text3(text3),
      m_text4(text4), m_left(left), m_top(top), m_width(width), m_height(height), m_visible(true)
{
    m_hotspot[0] = field3bc;
    m_hotspot[1] = field3c0;
    m_hotspot[2] = field3c4;
    m_hotspot[3] = field3c8;
}

// FUNCTION: CHESS 0x0102f426
Button::~Button() {}

// FUNCTION: CHESS 0x0102f484
int Button::OnCreateDevice(IDirect3DDevice9* device)
{
    m_text1.OnCreateDevice(device);
    m_text2.OnCreateDevice(device);
    return 0;
}

// FUNCTION: CHESS 0x0102f545
void Button::OnLostDevice()
{
    m_text1.OnLostDevice();
    m_text2.OnLostDevice();
}

// FUNCTION: CHESS 0x0102f55e
void Button::OnDestroyDevice()
{
    m_text1.OnDestroyDevice();
    m_text2.OnDestroyDevice();
}

// FUNCTION: CHESS 0x0102f577
void Button::GetLocation(RECT* rect) const
{
    int width = DXUTGetBackBufferSurfaceDesc()->Width;
    RECT clientRect;
    if (GetClientRect(DXUTGetHWND(), &clientRect))
        width = clientRect.right - clientRect.left;
    float scale = static_cast<float>(width);
    POINT topLeft;
    POINT bottomRight;
    int x = static_cast<int>(m_left * scale);
    int y = static_cast<int>(m_top * scale);
    topLeft.x = x;
    topLeft.y = y;
    bottomRight.x = x + static_cast<int>(m_width * scale);
    bottomRight.y = y + static_cast<int>(m_height * scale);
    if (ClientToScreen(DXUTGetHWND(), &topLeft) == TRUE && ClientToScreen(DXUTGetHWND(), &bottomRight) == TRUE)
    {
        rect->left = topLeft.x;
        rect->top = topLeft.y;
        rect->right = bottomRight.x;
        rect->bottom = bottomRight.y;
    }
    else
    {
        rect->left = 0;
        rect->top = 0;
        rect->right = 0;
        rect->bottom = 0;
    }
}

// FUNCTION: CHESS 0x0102f65b
Str Button::GetText() const
{
    return *this;
}
