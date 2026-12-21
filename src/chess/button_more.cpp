#include "button.h"
#include "dxut.h"
#include "managers.h"
#include <stdlib.h>

// FUNCTION: CHESS 0x0102f4ac
void Button::OnFrameRenderText(IDirect3DDevice9* device, DecalMgr& decalMgr, bool useSecond)
{
    int width = DXUTGetBackBufferSurfaceDesc()->Width;
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
        width = rect.right - rect.left;
    float scale = static_cast<float>(width);
    Text* text = useSecond ? &m_text2 : &m_text1;
    int x = static_cast<int>(m_left * scale);
    int y = static_cast<int>(m_top * scale) + (static_cast<int>(m_height * scale) - m_text2.GetHeight()) / 2;
    text->OnFrameRender(device, decalMgr, x, y);
}

// FUNCTION: CHESS 0x0102f675
long Button::OnResetDevice(IDirect3DDevice9* device)
{
    m_text1.OnResetDevice(device);
    m_text2.OnResetDevice(device);

    int width = DXUTGetBackBufferSurfaceDesc()->Width;
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
        width = rect.right - rect.left;
    float scale = static_cast<float>(width);
    int lineWidth = static_cast<int>(m_width * scale);
    int boxHeight = static_cast<int>(m_height * scale);
    Str maxSizeText(0x132);
    int maxSize = _wtoi(maxSizeText.text);
    if (maxSize > 0)
    {
        if (maxSize > 80)
            maxSize = 80;
    }
    else
    {
        maxSize = 20;
    }
    float factor = static_cast<float>(maxSize) * 0.6f / 20.0f;
    int fontHeight = static_cast<int>(boxHeight * factor);
    m_text1.UpdateFontSize(device, fontHeight, lineWidth);
    m_text2.UpdateFontSize(device, fontHeight, lineWidth);
    return 0;
}

// FUNCTION: CHESS 0x0102f776
void Button::OnFramePreRender(IDirect3DDevice9* device)
{
    int width = DXUTGetBackBufferSurfaceDesc()->Width;
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
        width = rect.right - rect.left;
    int lineWidth = static_cast<int>(m_width * static_cast<double>(width));
    Str text1 = m_text1.GetText();
    if (text1.length == 0)
        m_text1.SetText(*this, lineWidth);
    Str text2 = m_text2.GetText();
    if (text2.length == 0)
        m_text2.SetText(*this, lineWidth);
    m_text1.OnFramePreRender(device);
    m_text2.OnFramePreRender(device);
}

// FUNCTION: CHESS 0x0102f82d
void Button::OnFrameRenderDecal(DecalMgr& decalMgr, bool useSecond)
{
    int width = DXUTGetBackBufferSurfaceDesc()->Width;
    int height = DXUTGetBackBufferSurfaceDesc()->Height;
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
    {
        width = rect.right - rect.left;
        height = rect.bottom - rect.top;
    }
    float w = static_cast<float>(width);
    float h = static_cast<float>(height);
    float left = m_left * 2.0f - 1.0f;
    float top = 1.0f - m_top * 2.0f * w / h;
    float right = left + m_width * 2.0f;
    float bottom = top - 2.0f * m_height * w / h;

    DecalVertex topLeft;
    topLeft.x = left;
    topLeft.y = top;
    topLeft.z = 0.0f;
    topLeft.w = 1.0f;
    DecalVertex topRight;
    topRight.x = right;
    topRight.y = top;
    topRight.z = 0.0f;
    topRight.w = 1.0f;
    DecalVertex bottomLeft;
    bottomLeft.x = left;
    bottomLeft.y = bottom;
    bottomLeft.z = 0.0f;
    bottomLeft.w = 1.0f;
    DecalVertex bottomRight;
    bottomRight.x = right;
    bottomRight.y = bottom;
    bottomRight.z = 0.0f;
    bottomRight.w = 1.0f;

    if (useSecond)
        decalMgr.AddQuad(m_text4, topLeft, topRight, bottomLeft, bottomRight);
    else
        decalMgr.AddQuad(m_text3, topLeft, topRight, bottomLeft, bottomRight);
}
