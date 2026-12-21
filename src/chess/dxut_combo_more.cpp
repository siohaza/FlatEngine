#include "dxut_ui.h"
#include "dxut.h"
double __stdcall DXUTGetTime();
#ifndef SPI_GETWHEELSCROLLLINES
#define SPI_GETWHEELSCROLLLINES 0x68
#endif
unsigned char s_comboPageSizeInit;
// FUNCTION: CHESS 0x0104477e
void CDXUTComboBox::UpdateRects()
{
    CDXUTControl::UpdateRects();
    m_rcArrowButton = m_rcBoundingBox;
    m_rcArrowButton.left = m_rcArrowButton.top + m_rcArrowButton.right - m_rcArrowButton.bottom;
    int arrowButtonLeft = m_rcArrowButton.left;
    m_rcSelection = m_rcBoundingBox;
    m_rcSelection.right = arrowButtonLeft;
    m_rcDropDown = m_rcSelection;
    OffsetRect(&m_rcDropDown, 0,
               static_cast<int>(static_cast<double>(m_rcSelection.bottom - m_rcSelection.top) * 0.8999999761581421));
    m_rcDropDown.bottom += m_nDropDownHeight;
    m_rcDropDown.right -= m_nArrowWidth;
    int dropDownRight = m_rcDropDown.right;
    m_rcDropDownItems = m_rcDropDown;
    m_rcDropDownItems.left +=
        static_cast<int>(static_cast<double>(m_rcDropDown.right - m_rcDropDown.left) * 0.1000000014901161);
    m_rcDropDownItems.right +=
        static_cast<int>(static_cast<double>(m_rcDropDown.right - m_rcDropDown.left) * -0.1000000014901161);
    m_rcDropDownItems.top +=
        static_cast<int>(0.1000000014901161 * static_cast<double>(m_rcDropDown.bottom - m_rcDropDown.top));
    m_rcDropDownItems.bottom +=
        static_cast<int>(-0.1000000014901161 * static_cast<double>(m_rcDropDown.bottom - m_rcDropDown.top));
    m_scrollBar.SetLocation(dropDownRight, m_rcDropDown.top + 2);
    m_scrollBar.SetSize(m_nArrowWidth, m_rcDropDown.bottom - m_rcDropDown.top - 2);
    DXUTFontNode* font = m_pDialog->m_pResourceManager->m_fonts.GetAt(m_Elements.GetAt(2)->m_iFont);
    if (font && font->m_nHeight)
    {
        m_scrollBar.SetPageSize((m_rcDropDownItems.bottom - m_rcDropDownItems.top) / font->m_nHeight);
        m_scrollBar.ShowItem(m_iSelected);
    }
}

// FUNCTION: CHESS 0x01044916
bool CDXUTComboBox::HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam)
{
    if (!m_bEnabled || !m_bVisible)
        return false;
    if (m_scrollBar.HandleKeyboard(message, wParam, lParam))
        return true;
    if (message != 256)
        return false;
    if (wParam != 13)
    {
        if (wParam <= 0x24)
            return false;
        if (wParam <= 0x26)
        {
            int index = m_iHighlighted;
            if (index <= 0)
                return true;
            int newIndex = index - 1;
            bool notify = !m_bDropDown;
            m_iHighlighted = newIndex;
            m_iSelected = newIndex;
            if (notify)
                m_pDialog->SendEvent(0x201, true, this);
            return true;
        }
        if (wParam > 0x28)
        {
            if (wParam == 115)
            {
                if (lParam & 0x40000000)
                    return true;
                bool old = m_bDropDown;
                m_bDropDown = !m_bDropDown;
                if (!old)
                    return true;
                m_pDialog->SendEvent(0x201, true, this);
                if (!m_pDialog->m_bKeyboardInputEnabled)
                    CDXUTDialog::ClearFocus();
                return true;
            }
            return false;
        }
        int newIndex = m_iHighlighted + 1;
        if (newIndex >= m_items.GetSize())
            return true;
        bool notify = !m_bDropDown;
        m_iHighlighted = newIndex;
        m_iSelected = newIndex;
        if (notify)
            m_pDialog->SendEvent(0x201, true, this);
        return true;
    }
    if (m_bDropDown)
    {
        int index = m_iHighlighted;
        if (m_iSelected != index)
        {
            m_iSelected = index;
            m_pDialog->SendEvent(0x201, true, this);
        }
        m_bDropDown = false;
        if (!m_pDialog->m_bKeyboardInputEnabled)
            CDXUTDialog::ClearFocus();
        return true;
    }
    return false;
}

// FUNCTION: CHESS 0x01044a4e
bool CDXUTComboBox::HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam)
{
    if (!m_bEnabled || !m_bVisible)
        return false;
    if (m_scrollBar.HandleMouse(message, point, wParam, lParam))
        return true;
    switch (message)
    {
    case 0x200:
        if (m_bDropDown && PtInRect(&m_rcDropDown, point))
        {
            for (int i = 0; i < m_items.GetSize(); ++i)
            {
                CDXUTComboBoxItem* item = m_items.GetAt(i);
                if (item->m_bVisible && PtInRect(&item->m_rcItem, point))
                    m_iHighlighted = i;
            }
            return true;
        }
        return false;
    case 0x201:
    case 0x203:
        if (ContainsPoint(point))
        {
            m_bPressed = true;
            SetCapture(DXUTGetHWND());
            if (m_bHasFocus || (m_pDialog->RequestFocus(this), m_bHasFocus))
            {
                bool wasDropDown = m_bDropDown;
                m_bDropDown = !m_bDropDown;
                if (wasDropDown)
                {
                    if (!m_pDialog->m_bKeyboardInputEnabled)
                        CDXUTDialog::ClearFocus();
                }
            }
            return true;
        }
        if (m_bDropDown)
        {
            if (PtInRect(&m_rcDropDown, point))
            {
                for (int i = m_scrollBar.m_nPosition; i < m_items.GetSize(); ++i)
                {
                    CDXUTComboBoxItem* item = m_items.GetAt(i);
                    if (item->m_bVisible && PtInRect(&item->m_rcItem, point))
                    {
                        m_iSelected = i;
                        m_iHighlighted = i;
                        m_pDialog->SendEvent(0x201, true, this);
                        m_bDropDown = false;
                        if (!m_pDialog->m_bKeyboardInputEnabled)
                            CDXUTDialog::ClearFocus();
                        return true;
                    }
                }
                return true;
            }
            if (m_bDropDown)
            {
                m_iHighlighted = m_iSelected;
                m_pDialog->SendEvent(0x201, true, this);
                m_bDropDown = false;
            }
        }
        m_bPressed = false;
        if (!m_pDialog->m_bKeyboardInputEnabled)
            CDXUTDialog::ClearFocus();
        return false;
    case 0x202:
        if (m_bPressed && ContainsPoint(point))
        {
            m_bPressed = false;
            ReleaseCapture();
            return true;
        }
        return false;
    case 0x20a:
    {
        int steps = static_cast<short>(HIWORD(wParam)) / 120;
        if (!m_bDropDown)
        {
            int index = m_iHighlighted;
            int newIndex;
            if (steps <= 0)
            {
                newIndex = index + 1;
                if (newIndex >= m_items.GetSize())
                    return true;
            }
            else
            {
                if (index <= 0)
                    return true;
                newIndex = index - 1;
            }
            m_iHighlighted = newIndex;
            m_iSelected = newIndex;
            m_pDialog->SendEvent(0x201, true, this);
            return true;
        }
        UINT scrollLines = 0;
        SystemParametersInfoW(SPI_GETWHEELSCROLLLINES, 0, &scrollLines, 0);
        m_scrollBar.Scroll(-(steps * static_cast<int>(scrollLines)));
        return true;
    }
    default:
        return false;
    }
}

// FUNCTION: CHESS 0x01044d0c
void CDXUTComboBox::Render(IDirect3DDevice9* device, float elapsedTime)
{
    unsigned int state = 0;
    if (!m_bDropDown)
        state = 2;
    CDXUTElement* itemTextElement = m_Elements.GetAt(2);
    if (!s_comboPageSizeInit)
    {
        DXUTFontNode* font = m_pDialog->m_pResourceManager->m_fonts.GetAt(itemTextElement->m_iFont);
        int pageSize = m_rcDropDownItems.bottom - m_rcDropDownItems.top;
        if (font->m_nHeight)
            pageSize /= font->m_nHeight;
        m_scrollBar.SetPageSize(pageSize);
        s_comboPageSizeInit = 1;
    }
    if (m_bDropDown)
        m_scrollBar.Render(device, elapsedTime);
    itemTextElement->m_TextureColor.Blend(state, elapsedTime, 0.7f);
    itemTextElement->m_FontColor.Blend(state, elapsedTime, 0.7f);
    m_pDialog->DrawSprite(itemTextElement, &m_rcDropDown);
    CDXUTElement* itemHighlightElement = m_Elements.GetAt(3);
    DWORD color = itemHighlightElement->m_FontColor.m_StateColors[0];
    itemHighlightElement->m_TextureColor.m_CurrentColor = itemTextElement->m_TextureColor.m_CurrentColor;
    itemHighlightElement->m_FontColor.m_CurrentColor.r = static_cast<float>((color >> 16) & 0xff) / 255.0f;
    itemHighlightElement->m_FontColor.m_CurrentColor.g = static_cast<float>((color >> 8) & 0xff) / 255.0f;
    itemHighlightElement->m_FontColor.m_CurrentColor.b = static_cast<float>(color & 0xff) / 255.0f;
    itemHighlightElement->m_FontColor.m_CurrentColor.a = static_cast<float>((color >> 24) & 0xff) / 255.0f;
    DXUTFontNode* font = m_pDialog->GetFont(itemTextElement->m_iFont);
    if (font)
    {
        int y = m_rcDropDownItems.top;
        int remaining = m_rcDropDownItems.bottom - y;
        for (int i = m_scrollBar.m_nPosition; i < m_items.GetSize(); ++i)
        {
            CDXUTComboBoxItem* item = m_items.GetAt(i);
            int height = font->m_nHeight;
            int rem = remaining - height;
            if (rem >= 0)
            {
                SetRect(&item->m_rcItem, m_rcDropDownItems.left, y, m_rcDropDownItems.right, y + height);
                y += height;
                item->m_bVisible = true;
                if (m_bDropDown)
                {
                    if (i == m_iHighlighted)
                    {
                        RECT rc;
                        SetRect(&rc, m_rcDropDown.left, item->m_rcItem.top - 2, m_rcDropDown.right,
                                item->m_rcItem.bottom + 2);
                        m_pDialog->DrawSprite(itemHighlightElement, &rc);
                        m_pDialog->DrawTextW(item->m_strText, itemHighlightElement, &item->m_rcItem, false, -1);
                    }
                    else
                    {
                        m_pDialog->DrawTextW(item->m_strText, itemTextElement, &item->m_rcItem, false, -1);
                    }
                }
            }
            else
            {
                item->m_bVisible = false;
            }
            remaining = rem;
        }
    }
    bool noDraw = !m_bVisible;
    int offsetX = 0;
    int offsetY = 0;
    unsigned int fieldState = 0;
    float rate;
    if (noDraw)
    {
        fieldState = 2;
        rate = 0.8f;
    }
    else if (!m_bEnabled)
    {
        fieldState = 1;
        rate = 0.8f;
    }
    else if (!m_bPressed)
    {
        if (m_bMouseOver)
        {
            offsetX = -1;
            fieldState = 4;
            offsetY = -2;
        }
        else if (m_bHasFocus)
        {
            fieldState = 3;
        }
        rate = 0.8f;
    }
    else
    {
        rate = 0.0f;
        fieldState = 5;
        offsetX = 1;
        offsetY = 2;
    }
    CDXUTElement* element1 = m_Elements.GetAt(1);
    element1->m_TextureColor.Blend(fieldState, elapsedTime, rate);
    RECT rc = m_rcArrowButton;
    OffsetRect(&rc, offsetX, offsetY);
    m_pDialog->DrawSprite(element1, &rc);
    if (m_bDropDown)
        fieldState = 5;
    CDXUTElement* element0 = m_Elements.GetAt(0);
    element0->m_TextureColor.Blend(fieldState, elapsedTime, rate);
    element0->m_FontColor.Blend(fieldState, elapsedTime, rate);
    m_pDialog->DrawSprite(element0, &m_rcSelection);
    int selected = m_iSelected;
    if (selected >= 0 && selected < m_items.GetSize())
    {
        CDXUTComboBoxItem* item = m_items.GetAt(selected);
        if (item)
            m_pDialog->DrawTextW(item->m_strText, element0, &m_rcSelection, false, -1);
    }
}

// FUNCTION: CHESS 0x0104518e
void CDXUTScrollBar::Render(IDirect3DDevice9* device, float elapsedTime)
{
    (void)device;
    unsigned int state = 0;
    if (m_nDragState)
    {
        double time = DXUTGetTime();
        if (PtInRect(&m_rcArrowUp, m_ptDrag))
        {
            if (m_nDragState == 1)
            {
                if (time - m_fLastClickTime <= 0.33)
                {
                    state = 0;
                }
                else
                {
                    Scroll(-1);
                    m_nDragState = 3;
                    m_fLastClickTime = time;
                }
            }
            else if (m_nDragState == 3 && time - m_fLastClickTime > 0.05)
            {
                Scroll(-1);
                m_fLastClickTime = time;
            }
        }
        else if (PtInRect(&m_rcArrowDown, m_ptDrag))
        {
            if (m_nDragState == 2)
            {
                if (time - m_fLastClickTime <= 0.33)
                {
                    state = 0;
                }
                else
                {
                    Scroll(1);
                    m_nDragState = 4;
                    m_fLastClickTime = time;
                }
            }
            else if (m_nDragState == 4 && time - m_fLastClickTime > 0.05)
            {
                Scroll(1);
                m_fLastClickTime = time;
            }
        }
    }
    if (m_bVisible)
    {
        if (!m_bEnabled || !m_bShowArrows)
        {
            state = 1;
        }
        else if (m_bMouseOver)
        {
            state = 4;
        }
        else if (m_bHasFocus)
        {
            state = 3;
        }
    }
    else
    {
        state = 2;
    }
    CDXUTElement* element = m_Elements.GetAt(0);
    element->m_TextureColor.Blend(state, elapsedTime, 0.8f);
    m_pDialog->DrawSprite(element, &m_rcTrack);
    element = m_Elements.GetAt(1);
    element->m_TextureColor.Blend(state, elapsedTime, 0.8f);
    m_pDialog->DrawSprite(element, &m_rcArrowUp);
    element = m_Elements.GetAt(2);
    element->m_TextureColor.Blend(state, elapsedTime, 0.8f);
    m_pDialog->DrawSprite(element, &m_rcArrowDown);
    element = m_Elements.GetAt(3);
    element->m_TextureColor.Blend(state, elapsedTime, 0.8f);
    m_pDialog->DrawSprite(element, &m_rcThumb);
}
