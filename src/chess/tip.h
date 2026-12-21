#pragma once

#include "text.h"

class DecalMgr;
enum ETipBubble
{
    TIP_BUBBLE_BLUE = 0,
    TIP_BUBBLE_RED = 1
};

class Tip
{
  public:
    Tip();
    ~Tip();
    int OnCreateDevice(IDirect3DDevice9* device);
    int OnResetDevice(IDirect3DDevice9* device);
    void OnLostDevice();
    void OnDestroyDevice();
    bool KeyboardProc(unsigned int key, bool down, bool alt, bool ctrl);
    bool IsVisible() const;
    void Hide();
    Str GetText() const;
    void GetLocation(RECT* rect) const;
    void OnFramePreRender(IDirect3DDevice9* device);
    void OnFrameRenderText(IDirect3DDevice9* device, DecalMgr& decalMgr);
    void SetTipScale(float scale);
    bool OnFrameMove(float deltaTime);
    void OnFrameRenderDecal(DecalMgr& decalMgr);
    bool MouseProc(bool left, bool right, bool middle, bool x1, bool x2, int unused, int x, int y);
    void Show(ETipBubble bubble, const Str& title, const Str& text, float duration);

  private:
    int m_bubble;
    Text m_text1;
    Text m_text2;
    Text m_text3;
    float m_timeRemaining;
    bool m_dirty;
    bool m_hoverBody;
    bool m_hoverClose;
    bool m_closeHeld;
    bool m_wasMouseDown;
    int m_currentHeight;
    int m_targetHeight;
    float m_slidePosition;
    float m_scale;
};

extern Tip g_Tip;
