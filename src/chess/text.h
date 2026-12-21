#pragma once

#include <d3d9.h>
#include <d3dx9core.h>
#include "str.h"

class DecalMgr;

class Text : public Str
{
  public:
    Text(Str fontName, int height, unsigned int color, bool centered);
    ~Text();
    int OnCreateDevice(IDirect3DDevice9* device);
    int OnResetDevice(IDirect3DDevice9* device);
    void OnLostDevice();
    void OnDestroyDevice();
    void ClearText();
    Str GetText() const;
    int GetHeight() const
    {
        return m_totalHeight;
    }
    void OnFrameRender(IDirect3DDevice9* device, DecalMgr& decalMgr, int x, int y);
    void OnFramePreRender(IDirect3DDevice9* device);
    void SetText(const Str& text, int maxWidth);
    void UpdateFontSize(IDirect3DDevice9* device, int height, int width);

  private:
    int m_fontHeight;
    unsigned int m_color;
    bool m_centered;
    ID3DXFont* m_font;
    IDirect3DTexture9* m_texture;
    int m_textureWidth;
    int m_textureHeight;
    bool m_textureDirty;
    Str m_text;
    int m_maxWidth;
    int m_lineCount;
    Str m_lines[32];
    int m_totalHeight;
};
