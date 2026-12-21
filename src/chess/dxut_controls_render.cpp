#include "dxut_ui.h"

// FUNCTION: CHESS 0x010444f2
void CDXUTStatic::Render(IDirect3DDevice9* device, float elapsedTime)
{
    (void)device;
    if (m_bVisible)
    {
        unsigned int state = (m_bEnabled == 0);
        CDXUTElement* element = m_Elements.GetAt(0);
        element->m_FontColor.Blend(state, elapsedTime, 0.7f);
        m_pDialog->DrawTextW(m_strText, element, &m_rcBoundingBox, true, -1);
    }
}

// FUNCTION: CHESS 0x01044543
void CDXUTButton::Render(IDirect3DDevice9* device, float elapsedTime)
{
    (void)device;
    unsigned int state = 0;
    int offsetX = 0;
    int offsetY = 0;
    if (!m_bVisible)
    {
        state = 2;
    }
    else if (!m_bEnabled)
    {
        state = 1;
    }
    else if (m_bPressed)
    {
        state = 5;
        offsetX = 1;
        offsetY = 2;
    }
    else if (m_bMouseOver)
    {
        state = 4;
        offsetX = -1;
        offsetY = -2;
    }
    else if (m_bHasFocus)
    {
        state = 3;
    }
    CDXUTElement* element = m_Elements.GetAt(0);
    float rate = (state == 5) ? 0.0f : 0.8f;
    RECT rc = m_rcBoundingBox;
    OffsetRect(&rc, offsetX, offsetY);
    element->m_TextureColor.Blend(state, elapsedTime, rate);
    element->m_FontColor.Blend(state, elapsedTime, rate);
    m_pDialog->DrawSprite(element, &rc);
    m_pDialog->DrawTextW(m_strText, element, &rc, false, -1);
    CDXUTElement* element2 = m_Elements.GetAt(1);
    element2->m_TextureColor.Blend(state, elapsedTime, rate);
    element2->m_FontColor.Blend(state, elapsedTime, rate);
    m_pDialog->DrawSprite(element2, &rc);
    m_pDialog->DrawTextW(m_strText, element2, &rc, false, -1);
}

// FUNCTION: CHESS 0x01044691
void CDXUTCheckBox::Render(IDirect3DDevice9* device, float elapsedTime)
{
    (void)device;
    unsigned int state = 0;
    if (m_bVisible)
    {
        if (!m_bEnabled)
            state = 1;
        else if (m_bPressed)
            state = 5;
        else if (m_bMouseOver)
            state = 4;
        else if (m_bHasFocus)
            state = 3;
    }
    else
    {
        state = 2;
    }
    float rate = (state == 5) ? 0.0f : 0.8f;
    CDXUTElement* element = m_Elements.GetAt(0);
    element->m_TextureColor.Blend(state, elapsedTime, rate);
    element->m_FontColor.Blend(state, elapsedTime, rate);
    m_pDialog->DrawSprite(element, &m_rcCheckBox);
    m_pDialog->DrawTextW(m_strText, element, &m_rcText, true, -1);
    if (!m_bChecked)
        state = 2;
    CDXUTElement* element2 = m_Elements.GetAt(1);
    element2->m_TextureColor.Blend(state, elapsedTime, rate);
    m_pDialog->DrawSprite(element2, &m_rcCheckBox);
}
