#include <math.h>
#include "text.h"
#include <usp10.h>

// FUNCTION: CHESS 0x0102f32e
Str Text::GetText() const
{
    return m_text;
}
// FUNCTION: CHESS 0x010550eb
Text::Text(Str fontName, int height, unsigned int color, bool centered)
    : Str(fontName), m_fontHeight(height), m_color(color), m_centered(centered), m_font(0), m_texture(0),
      m_textureWidth(0), m_textureHeight(0), m_textureDirty(false), m_text(L""), m_maxWidth(0), m_lineCount(0),
      m_totalHeight(0)
{
}

// FUNCTION: CHESS 0x01055179
Text::~Text() {}

// FUNCTION: CHESS 0x010552a4
void Text::OnLostDevice()
{
    if (m_font)
        m_font->OnLostDevice();
    if (m_texture)
    {
        m_texture->Release();
        m_texture = 0;
    }
}

// FUNCTION: CHESS 0x010552c9
void Text::OnDestroyDevice()
{
    if (m_font)
    {
        m_font->Release();
        m_font = 0;
    }
}

// FUNCTION: CHESS 0x010552e1
bool __stdcall FindBreak(int& index, int start, int end, const SCRIPT_LOGATTR* attrs)
{
    if (end <= start)
    {
        index = end;
        return false;
    }
    int result = end;
    for (int i = start; i < end; ++i)
    {
        if (attrs[i].fSoftBreak || attrs[i].fWhiteSpace)
        {
            result = i;
            break;
        }
    }
    index = result;
    return true;
}

// FUNCTION: CHESS 0x01055316
void Text::ClearText()
{
    m_text = L"";
    m_maxWidth = 0;
    m_lineCount = 0;
    m_totalHeight = 0;
    OnLostDevice();
}

// FUNCTION: CHESS 0x01055377
int Text::OnCreateDevice(IDirect3DDevice9* device)
{
    const wchar_t* faceName = text;
    ID3DXFont** font = &m_font;
    if (D3DXCreateFontW(device, m_fontHeight, 0, 400, 0, 0, DEFAULT_CHARSET, OUT_TT_ONLY_PRECIS, ANTIALIASED_QUALITY,
                        DEFAULT_PITCH | FF_DONTCARE, faceName, font) < 0)
        return E_FAIL;
    return 0;
}

// FUNCTION: CHESS 0x010553b1
int Text::OnResetDevice(IDirect3DDevice9* device)
{
    if (m_font)
        m_font->OnResetDevice();
    if (m_text.length > 0)
    {
        m_textureWidth = 0;
        m_textureHeight = 0;
        frexp(static_cast<float>(m_maxWidth), &m_textureWidth);
        frexp(static_cast<float>(m_totalHeight), &m_textureHeight);
        m_textureWidth = 1 << m_textureWidth;
        m_textureHeight = 1 << m_textureHeight;
        device->CreateTexture(m_textureWidth, m_textureHeight, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &m_texture, 0);
        m_textureDirty = true;
    }
    return 0;
}
