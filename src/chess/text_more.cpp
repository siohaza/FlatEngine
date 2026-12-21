#include "text.h"
#include "dxut.h"
#include "managers.h"
#include "dialog.h"
#include <usp10.h>
#include <string.h>

bool __stdcall FindBreak(int& index, int start, int end, const SCRIPT_LOGATTR* attrs);

// FUNCTION: CHESS 0x010551c0
void Text::OnFrameRender(IDirect3DDevice9* device, DecalMgr& decalMgr, int x, int y)
{
    if (!m_texture)
        return;

    int width = DXUTGetBackBufferSurfaceDesc()->Width;
    int height = DXUTGetBackBufferSurfaceDesc()->Height;
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
    {
        width = rect.right - rect.left;
        height = rect.bottom - rect.top;
    }

    float fHeight = static_cast<float>(height);
    float fWidth = static_cast<float>(width);
    float texHeight = static_cast<float>(m_textureHeight) / fHeight * 2.0f;
    float texWidth = static_cast<float>(m_textureWidth) / fWidth * 2.0f;
    float top = 1.0f - static_cast<double>(y) / fHeight * 2.0;
    float topAdjusted = top - 1.0f / fHeight;
    float left = 2.0 * (static_cast<double>(x) / fWidth) - 1.0 - 1.0f / fWidth;
    decalMgr.RenderQuadImmediate(device, m_texture, left, topAdjusted, texWidth, texHeight);
}

// FUNCTION: CHESS 0x0105543a
void Text::OnFramePreRender(IDirect3DDevice9* device)
{
    if (!m_texture)
        OnResetDevice(device);
    if (!m_texture)
        return;
    if (!m_textureDirty)
        return;

    if (!m_font || !m_lineCount)
        return;

    HDC fontDC = m_font->GetDC();
    HDC dc = CreateCompatibleDC(fontDC);
    if (!dc)
        return;
    BITMAPINFO info = {};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = m_textureWidth;
    info.bmiHeader.biHeight = -m_textureHeight;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* pixels = 0;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels, 0, 0);
    if (!bitmap)
    {
        DeleteDC(dc);
        return;
    }

    SelectObject(dc, bitmap);
    SelectObject(dc, GetCurrentObject(fontDC, OBJ_FONT));
    PatBlt(dc, 0, 0, m_textureWidth, m_textureHeight, BLACKNESS);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    UINT format = DT_SINGLELINE | DT_NOPREFIX;
    if (m_centered)
        format |= DT_CENTER;
    if (IsRTL())
        format |= DT_RTLREADING;
    for (int i = 0; i < m_lineCount; ++i)
    {
        RECT line = {0, i * m_fontHeight, m_maxWidth, (i + 1) * m_fontHeight};
        DrawTextW(dc, m_lines[i].text, -1, &line, format);
    }
    GdiFlush();

    D3DLOCKED_RECT locked;
    if (SUCCEEDED(m_texture->LockRect(0, &locked, 0, 0)))
    {
        const DWORD* mask = static_cast<const DWORD*>(pixels);
        for (int y = 0; y < m_textureHeight; ++y)
        {
            DWORD* row = reinterpret_cast<DWORD*>(static_cast<BYTE*>(locked.pBits) + y * locked.Pitch);
            for (int x = 0; x < m_textureWidth; ++x)
            {
                DWORD coverage = *mask++ & 0xff;
                DWORD alpha = (coverage * (m_color >> 24) + 127) / 255;
                row[x] = (alpha << 24) | (m_color & 0xffffff);
            }
        }
        m_texture->UnlockRect(0);
        m_textureDirty = false;
    }
    DeleteDC(dc);
    DeleteObject(bitmap);
}

// FUNCTION: CHESS 0x0105559f
void Text::SetText(const Str& text, int maxWidth)
{
    if (!m_font)
        return;

    if (&text != &m_text)
        m_text = text;
    m_maxWidth = maxWidth;
    const wchar_t* source = text.text;
    int length = static_cast<int>(text.length);
    if (!length)
    {
        ClearText();
        return;
    }

    SCRIPT_ITEM* items = new SCRIPT_ITEM[length + 1];
    SCRIPT_LOGATTR* attrs = new SCRIPT_LOGATTR[length];
    memset(items, 0, sizeof(SCRIPT_ITEM) * (length + 1));
    memset(attrs, 0, sizeof(SCRIPT_LOGATTR) * length);
    int itemCount = 0;
    if (ScriptItemize(source, length, length + 1, 0, 0, items, &itemCount) < 0)
    {
        delete[] items;
        delete[] attrs;
        return;
    }

    const wchar_t* chars = source;
    for (int item = 0; item < itemCount; ++item)
    {
        int start = items[item].iCharPos;
        int charCount = items[item + 1].iCharPos - start;
        if (ScriptBreak(chars, charCount, &items[item].a, &attrs[start]) < 0)
        {
            delete[] items;
            delete[] attrs;
            return;
        }
        chars += charCount;
    }

    delete[] items;
    m_lineCount = 0;
    int start = 0;
    while (start < length && m_lineCount < 32)
    {
        int end = start;
        int candidate = start;
        while (candidate < length)
        {
            FindBreak(candidate, candidate + 1, length, attrs);
            SIZE extent = {};
            if (GetTextExtentPoint32W(m_font->GetDC(), source + start, candidate - start, &extent) &&
                extent.cx > m_maxWidth && end > start)
                break;
            end = candidate;
        }
        m_lines[m_lineCount++] = Str(source + start, end - start);
        start = end;
        while (start < length && attrs[start].fWhiteSpace)
            ++start;
    }
    delete[] attrs;
    m_totalHeight = m_lineCount * m_fontHeight;
    OnLostDevice();
}

// FUNCTION: CHESS 0x0105580a
void Text::UpdateFontSize(IDirect3DDevice9* device, int height, int width)
{
    if (m_fontHeight != height)
    {
        m_fontHeight = height;
        OnDestroyDevice();
        OnCreateDevice(device);
        SetText(m_text, width);
    }
}
