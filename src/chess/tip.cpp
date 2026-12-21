#include "tip.h"
#include "dxut.h"

// FUNCTION: CHESS 0x01053d0f
Tip::Tip()
    : m_bubble(0), m_text1(Str(0xc6), 22, 0xff014d9c, false), m_text2(Str(0xc6), 15, 0xff494a4d, false),
      m_text3(Str(0xc6), 15, 0xff494a4d, false), m_timeRemaining(0.0f), m_dirty(false), m_hoverBody(false),
      m_hoverClose(false), m_closeHeld(false), m_wasMouseDown(false), m_currentHeight(0), m_targetHeight(0),
      m_slidePosition(0.0f), m_scale(1.0f)
{
}

// FUNCTION: CHESS 0x01053dd8
Tip::~Tip() {}

// FUNCTION: CHESS 0x01053e1c
int Tip::OnCreateDevice(IDirect3DDevice9* device)
{
    m_text1.OnCreateDevice(device);
    m_text2.OnCreateDevice(device);
    m_text3.OnCreateDevice(device);
    return 0;
}

// FUNCTION: CHESS 0x01053e52
int Tip::OnResetDevice(IDirect3DDevice9* device)
{
    m_text1.OnResetDevice(device);
    m_text2.OnResetDevice(device);
    m_text3.OnResetDevice(device);
    return 0;
}

// FUNCTION: CHESS 0x01054058
void Tip::OnLostDevice()
{
    m_text1.OnLostDevice();
    m_text2.OnLostDevice();
    m_text3.OnLostDevice();
}

// FUNCTION: CHESS 0x0105407c
void Tip::OnDestroyDevice()
{
    m_text1.OnDestroyDevice();
    m_text2.OnDestroyDevice();
    m_text3.OnDestroyDevice();
}

// FUNCTION: CHESS 0x010540a0
void Tip::Hide()
{
    m_text1.ClearText();
    m_text2.ClearText();
    m_text3.ClearText();
    m_timeRemaining = 0.0f;
    m_slidePosition = 0.0f;
    m_dirty = true;
    m_hoverBody = false;
    m_hoverClose = false;
    m_closeHeld = false;
    m_wasMouseDown = false;
    m_currentHeight = 0;
}

// FUNCTION: CHESS 0x010540fa
void Tip::GetLocation(RECT* rect) const
{
    int height = DXUTGetBackBufferSurfaceDesc()->Height;
    const D3DSURFACE_DESC* surfaceDesc = DXUTGetBackBufferSurfaceDesc();
    (void)surfaceDesc;
    RECT clientRect;
    if (GetClientRect(DXUTGetHWND(), &clientRect))
    {
        height = clientRect.bottom - clientRect.top;
    }
    if (DXUTGetOverrideMediaCenter())
    {
        height = static_cast<int>(static_cast<double>(height) * 0.925);
    }
    if (rect)
    {
        POINT point;
        POINT bottomRight;
        point.x = static_cast<int>(m_scale * 10.0);
        point.y = static_cast<int>(height - static_cast<int>(m_scale * 16.0) - m_currentHeight - m_text2.GetHeight() -
                                   m_text1.GetHeight());
        bottomRight.x = point.x + static_cast<int>(m_scale * 256.0);
        bottomRight.y = static_cast<int>(height - static_cast<int>(m_scale * 16.0) - m_currentHeight);
        if (ClientToScreen(DXUTGetHWND(), &point) == TRUE && ClientToScreen(DXUTGetHWND(), &bottomRight) == TRUE)
        {
            rect->left = point.x;
            rect->top = point.y;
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
}
// FUNCTION: CHESS 0x0105421b
Str Tip::GetText() const
{
    return m_text2.GetText();
}

// FUNCTION: CHESS 0x0105423a
bool Tip::IsVisible() const
{
    return m_timeRemaining != 0.0f;
}

// FUNCTION: CHESS 0x01054d4b
bool Tip::KeyboardProc(unsigned int key, bool down, bool alt, bool ctrl)
{
    if (key != VK_ESCAPE || !down || !IsVisible())
        return false;
    Hide();
    return true;
}
