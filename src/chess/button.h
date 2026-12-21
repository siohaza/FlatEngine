#pragma once

#include <windows.h>
#include "str.h"
#include "text.h"

class DecalMgr;

class Button : public Str
{
    friend class Game;

  public:
    Button(const Str& label, const Str& text3, const Str& text4, float left, float top, float width, float height,
           float field3bc, float field3c0, float field3c4, float field3c8);
    ~Button();
    int OnCreateDevice(IDirect3DDevice9* device);
    void GetLocation(RECT* rect) const;
    void OnLostDevice();
    void OnDestroyDevice();
    long OnResetDevice(IDirect3DDevice9* device);
    void OnFramePreRender(IDirect3DDevice9* device);
    void OnFrameRenderText(IDirect3DDevice9* device, DecalMgr& decalMgr, bool useSecond);
    void OnFrameRenderDecal(DecalMgr& decalMgr, bool useSecond);
    Str GetText() const;

  private:
    Text m_text1;
    Text m_text2;
    Str m_text3;
    Str m_text4;
    float m_left;
    float m_top;
    float m_width;
    float m_height;
    float m_hotspot[4];
    bool m_visible;
};
