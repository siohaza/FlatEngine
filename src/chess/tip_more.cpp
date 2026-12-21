#include "tip.h"
#include "dxut.h"
#include "managers.h"
#include "dialog.h"

IDirect3DDevice9* __stdcall DXUTGetD3DDevice();

// FUNCTION: CHESS 0x01053e88
void Tip::OnFramePreRender(IDirect3DDevice9* device)
{
    m_text1.OnFramePreRender(device);
    m_text2.OnFramePreRender(device);
    m_text3.OnFramePreRender(device);
}

// FUNCTION: CHESS 0x01053ebc
void Tip::OnFrameRenderText(IDirect3DDevice9* device, DecalMgr& decalMgr)
{
    if (m_timeRemaining == 0.0f)
        return;
    int height = DXUTGetBackBufferSurfaceDesc()->Height;
    int clientHeight = height;
    DXUTGetBackBufferSurfaceDesc();
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
    {
        height = rect.bottom - rect.top;
        clientHeight = rect.bottom - rect.top;
    }
    if (DXUTGetOverrideMediaCenter())
    {
        height = static_cast<int>(static_cast<double>(clientHeight) * 0.925);
        clientHeight = height;
    }
    IsRTL();
    m_text1.OnFrameRender(device, decalMgr, static_cast<int>(m_scale * 10.0),
                          height - static_cast<int>(m_scale * 16.0) - m_currentHeight - m_text1.GetHeight() -
                              m_text2.GetHeight());
    m_text2.OnFrameRender(device, decalMgr, static_cast<int>(m_scale * 10.0),
                          height - static_cast<int>(m_scale * 16.0) - m_currentHeight - m_text2.GetHeight());
    int target = m_targetHeight;
    if (m_currentHeight == target)
        m_text3.OnFrameRender(device, decalMgr, static_cast<int>(m_scale * 37.0),
                              clientHeight + static_cast<int>(m_scale * 5.0) - static_cast<int>(m_scale * 16.0) -
                                  target);
}

// FUNCTION: CHESS 0x01054250
void Tip::SetTipScale(float scale)
{
    m_scale = scale;
    if (scale < 1.0f)
        m_scale = 1.0f;
    else if (scale > 3.0f)
        m_scale = 3.0f;

    Str text1 = m_text1.GetText();
    m_text1.SetText(text1, static_cast<int>(m_scale * 256.0f));
    m_text1.UpdateFontSize(DXUTGetD3DDevice(), static_cast<int>(m_scale * 22.0f), static_cast<int>(m_scale * 256.0f));

    Str text2 = m_text2.GetText();
    m_text2.SetText(text2, static_cast<int>(m_scale * 256.0f));
    m_text2.UpdateFontSize(DXUTGetD3DDevice(), static_cast<int>(m_scale * 15.0f), static_cast<int>(m_scale * 256.0f));

    Str text3 = m_text3.GetText();
    m_text3.SetText(text3, static_cast<int>(m_scale * 224.0f));
    m_text3.UpdateFontSize(DXUTGetD3DDevice(), static_cast<int>(m_scale * 15.0f), static_cast<int>(m_scale * 224.0f));

    m_targetHeight = m_text3.GetHeight() + static_cast<int>(m_scale * 5.0);
}

// FUNCTION: CHESS 0x01054403
bool Tip::OnFrameMove(float deltaTime)
{
    if (m_timeRemaining > 0.0f)
    {
        bool expanding = m_hoverBody;
        if (expanding)
        {
            m_slidePosition += deltaTime;
            if (m_slidePosition > 0.016f)
            {
                while (m_currentHeight < m_targetHeight)
                {
                    m_currentHeight += 1;
                    m_dirty = true;
                    m_slidePosition -= 0.016f;
                    if (m_slidePosition <= 0.016f)
                        break;
                }
                if (m_currentHeight == m_targetHeight)
                    m_slidePosition = 0.2f;
            }
        }
        else
        {
            m_slidePosition -= deltaTime;
            while (m_slidePosition <= -0.012f)
            {
                if (m_currentHeight <= 0)
                    break;
                m_currentHeight -= 1;
                m_dirty = true;
                m_slidePosition += 0.012f;
            }
            if (m_currentHeight == 0)
            {
                if (m_slidePosition <= -1.6f)
                    m_slidePosition = -1.6f;
            }
        }
        if (!expanding && !m_hoverClose && !m_closeHeld && m_currentHeight == 0)
            m_timeRemaining -= deltaTime;
        if (m_timeRemaining <= 0.0f)
            Hide();
    }
    if (!m_dirty)
        return false;
    m_dirty = false;
    return true;
}

// FUNCTION: CHESS 0x01054596
void Tip::OnFrameRenderDecal(DecalMgr& decalMgr)
{
    if (m_timeRemaining == 0.0f)
        return;

    int width = DXUTGetBackBufferSurfaceDesc()->Width;
    float fWidth = static_cast<float>(width);
    width = DXUTGetBackBufferSurfaceDesc()->Height;
    float fHeight = static_cast<float>(width);
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
    {
        fWidth = static_cast<float>(rect.right - rect.left);
        fHeight = static_cast<float>(rect.bottom - rect.top);
    }
    float mceOffset = 0.0f;
    if (DXUTGetOverrideMediaCenter())
        mceOffset = fHeight * 0.075f;
    IsRTL();

    float invWidth = 1.0f / fWidth;
    float invHeight = 1.0f / fHeight;
    float mceTop = mceOffset * 2.0f / fHeight;
    float fullWidth = static_cast<float>(static_cast<int>(m_scale * 512.0f)) * 2.0f / fWidth;
    int zeroScaled = static_cast<int>(m_scale * 0.0f);
    (void)zeroScaled;
    float stripeWidth = static_cast<float>(static_cast<int>(m_scale * 16.0f)) * 2.0f / fWidth;
    float stripeHeight = static_cast<float>(static_cast<int>(m_scale * 16.0f)) * 2.0f / fHeight;
    float bodyHeight = static_cast<float>(m_currentHeight + m_text1.GetHeight() + m_text2.GetHeight()) * 2.0f / fHeight;
    float topInset = bodyHeight + stripeHeight + stripeHeight;
    float closeWidth = static_cast<float>(static_cast<int>(m_scale * 258.0f)) * 2.0f / fWidth;
    float closeHeight = static_cast<float>(static_cast<int>(m_scale * 9.0f)) * 2.0f / fHeight;
    float closeTabWidth = static_cast<float>(static_cast<int>(m_scale * 32.0f)) * 2.0f / fWidth;
    float closeTabHeight = static_cast<float>(static_cast<int>(m_scale * 32.0f)) * 2.0f / fHeight;
    float infoWidth = static_cast<float>(static_cast<int>(m_scale * 10.0f)) * 2.0f / fWidth;
    float infoHeight =
        2.0f * (static_cast<float>(static_cast<int>(m_scale * 6.0f)) + static_cast<float>(m_targetHeight) * 0.5f) /
        fHeight;

    Str topName;
    Str middleName;
    Str bottomName;
    if (m_bubble == 0)
    {
        topName = L"TipBlueTop";
        middleName = L"TipBlueMiddle";
        bottomName = L"TipBlueBottom";
    }
    else if (m_bubble == 1)
    {
        topName = L"TipRedTop";
        middleName = L"TipRedMiddle";
        bottomName = L"TipRedBottom";
    }

    float left = -1.0f - invWidth;
    float right = left + fullWidth;
    float bottom = mceTop - 1.0f - invHeight;
    float top = bottom + topInset;
    float bodyBottom = bottom + stripeHeight;
    float bodyTop = top - stripeHeight;

    DecalVertex topLeft;
    DecalVertex topRight;
    DecalVertex bottomLeft;
    DecalVertex bottomRight;
    topLeft.x = left;
    topLeft.y = top;
    topLeft.z = 0.0f;
    topLeft.w = 1.0f;
    topRight.x = right;
    topRight.y = top;
    topRight.z = 0.0f;
    topRight.w = 1.0f;
    bottomLeft.x = left;
    bottomLeft.y = bodyTop;
    bottomLeft.z = 0.0f;
    bottomLeft.w = 1.0f;
    bottomRight.x = right;
    bottomRight.y = bodyTop;
    bottomRight.z = 0.0f;
    bottomRight.w = 1.0f;
    decalMgr.AddQuad(topName, topLeft, topRight, bottomLeft, bottomRight);

    topLeft.y = bodyTop;
    topRight.y = bodyTop;
    bottomLeft.y = bodyBottom;
    bottomRight.y = bodyBottom;
    decalMgr.AddQuad(middleName, topLeft, topRight, bottomLeft, bottomRight);

    topLeft.y = bodyBottom;
    topRight.y = bodyBottom;
    bottomLeft.y = bottom;
    bottomRight.y = bottom;
    decalMgr.AddQuad(bottomName, topLeft, topRight, bottomLeft, bottomRight);

    float closeLeft = left + closeWidth;
    float closeTop = top - closeHeight;
    float closeRight = closeLeft + stripeWidth;
    float closeBottom = closeTop - stripeHeight;
    topLeft.x = closeLeft;
    topLeft.y = closeTop;
    topRight.x = closeRight;
    topRight.y = closeTop;
    bottomLeft.x = closeLeft;
    bottomLeft.y = closeBottom;
    bottomRight.x = closeRight;
    bottomRight.y = closeBottom;
    const wchar_t* closeName;
    if (!m_closeHeld)
        closeName = m_hoverClose ? L"TipCloseOver" : L"TipCloseUp";
    else
        closeName = m_hoverClose ? L"TipCloseDown" : L"TipCloseUp";
    Str closeStr(closeName);
    decalMgr.AddQuad(closeStr, topLeft, topRight, bottomLeft, bottomRight);

    if (m_currentHeight == m_targetHeight)
    {
        float infoLeft = left + infoWidth;
        float infoTop = bodyBottom + infoHeight;
        float infoRight = infoLeft + closeTabWidth;
        float infoBottom = infoTop - closeTabHeight;
        topLeft.x = infoLeft;
        topLeft.y = infoTop;
        topRight.x = infoRight;
        topRight.y = infoTop;
        bottomLeft.x = infoLeft;
        bottomLeft.y = infoBottom;
        bottomRight.x = infoRight;
        bottomRight.y = infoBottom;
        decalMgr.AddQuad(Str(L"TipInfo"), topLeft, topRight, bottomLeft, bottomRight);
    }
}

// FUNCTION: CHESS 0x01054d74
bool Tip::MouseProc(bool left, bool right, bool middle, bool x1, bool x2, int unused, int x, int y)
{
    (void)right;
    (void)middle;
    (void)x1;
    (void)x2;
    (void)unused;

    int height = DXUTGetBackBufferSurfaceDesc()->Height;
    DXUTGetBackBufferSurfaceDesc();
    RECT rect;
    if (GetClientRect(DXUTGetHWND(), &rect))
        height = rect.bottom - rect.top;
    if (DXUTGetOverrideMediaCenter())
        height = static_cast<int>(static_cast<double>(height) * 0.925);
    IsRTL();

    float scaled3 = m_scale * 3.0f;
    bool previousHoverBody = m_hoverBody;
    bool previousHoverClose = m_hoverClose;
    bool previousCloseHeld = m_closeHeld;
    bool result = false;
    int scaledWidth = static_cast<int>(scaled3);
    int bodyRight = scaledWidth + static_cast<int>(m_scale * 274.0);
    int bodyBottomOffset = 2 * static_cast<int>(m_scale * 16.0);
    bool hoverBody =
        x >= static_cast<int>(scaled3) && x < bodyRight &&
        y >= height + scaledWidth - bodyBottomOffset - m_currentHeight - m_text2.GetHeight() - m_text1.GetHeight() &&
        y < height - static_cast<int>(m_scale * 8.0);
    m_hoverBody = hoverBody;

    int closeLeft = static_cast<int>(m_scale * 258.0);
    bool hoverClose = false;
    if (x >= closeLeft && x < closeLeft + static_cast<int>(m_scale * 12.0))
    {
        int closeHeight = 2 * static_cast<int>(m_scale * 16.0);
        int closeTop = height + static_cast<int>(m_scale * 9.0) - m_text1.GetHeight() - m_text2.GetHeight() -
                       m_currentHeight - closeHeight;
        int closeBottom = height + static_cast<int>(m_scale * 12.0) + static_cast<int>(m_scale * 9.0) -
                          m_text1.GetHeight() - m_text2.GetHeight() - m_currentHeight - closeHeight;
        if (y >= closeTop && y < closeBottom)
            hoverClose = true;
    }

    if (m_wasMouseDown != left)
    {
        m_wasMouseDown = left;
        if (left)
        {
            if (m_timeRemaining != 0.0f && (hoverBody || hoverClose))
                result = true;
            Hide();
            if (m_hoverClose)
                m_closeHeld = true;
        }
        else
        {
            if (previousCloseHeld && hoverClose)
            {
                result = true;
                Hide();
            }
            m_closeHeld = false;
        }
    }

    m_hoverClose = hoverClose;
    if (previousHoverBody != m_hoverBody)
        m_dirty = true;
    if (previousHoverClose != m_hoverClose)
        m_dirty = true;
    if (previousCloseHeld != m_closeHeld)
        m_dirty = true;
    return result;
}

// FUNCTION: CHESS 0x0105500d
void Tip::Show(ETipBubble bubble, const Str& title, const Str& text, float duration)
{
    Hide();
    IsRTL();
    m_bubble = bubble;
    m_text1.SetText(title, static_cast<int>(m_scale * 256.0f));
    m_text2.SetText(text, static_cast<int>(m_scale * 256.0f));
    Str info(0x70);
    m_text3.SetText(info, static_cast<int>(m_scale * 224.0f));
    m_currentHeight = 0;
    m_timeRemaining = duration;
    m_slidePosition = -1.6f;
    m_targetHeight = m_text3.GetHeight() + static_cast<int>(m_scale * 5.0);
    m_dirty = true;
}
