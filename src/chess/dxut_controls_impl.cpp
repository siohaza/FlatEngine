#include "dxut_ui.h"
#include "dxut.h"

// FUNCTION: CHESS 0x0104203c
long CDXUTStatic::SetText(const wchar_t* text)
{
    if (!text)
    {
        m_strText[0] = 0;
    }
    else
    {
        wcscpy_s(m_strText, 0x104, text);
    }
    return 0;
}

// FUNCTION: CHESS 0x01042068
bool CDXUTCheckBox::HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    if (!m_bEnabled || !m_bVisible)
        return false;
    if (message == 256)
    {
        if (wParam == 32)
        {
            m_bPressed = true;
            return true;
        }
    }
    else if (message != 257)
    {
        return false;
    }
    if (wParam != 32)
        return false;
    if (m_bPressed)
    {
        m_bPressed = false;
        SetCheckedInternal(!m_bChecked, true);
    }
    return true;
}

// FUNCTION: CHESS 0x010420c3
bool CDXUTCheckBox::HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam)
{
    (void)wParam;
    (void)lParam;
    if (!m_bEnabled || !m_bVisible)
        return false;
    if (message == 513 || message == 515)
    {
        if (!ContainsPoint(point))
            return false;
        m_bPressed = true;
        SetCapture(DXUTGetHWND());
        if (!m_bHasFocus)
            m_pDialog->RequestFocus(this);
        return true;
    }
    if (message == 514)
    {
        if (!m_bPressed)
            return false;
        m_bPressed = false;
        ReleaseCapture();
        if (ContainsPoint(point))
            SetCheckedInternal(!m_bChecked, true);
        return true;
    }
    return false;
}

// FUNCTION: CHESS 0x0104215c
int CDXUTCheckBox::ContainsPoint(POINT point)
{
    if (PtInRect(&m_rcBoundingBox, point))
        return 1;
    if (PtInRect(&m_rcCheckBox, point))
        return 1;
    return 0;
}

// FUNCTION: CHESS 0x01042197
void CDXUTCheckBox::UpdateRects()
{
    CDXUTControl::UpdateRects();
    m_rcCheckBox = m_rcBoundingBox;
    m_rcCheckBox.right = m_rcCheckBox.left + m_rcCheckBox.bottom - m_rcCheckBox.top;
    m_rcText = m_rcBoundingBox;
    m_rcText.left += static_cast<int>(static_cast<double>(m_rcCheckBox.right - m_rcCheckBox.left) * 1.25);
}

// FUNCTION: CHESS 0x01042ba3
bool CDXUTButton::HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam)
{
    (void)lParam;
    if (!m_bEnabled || !m_bVisible)
        return false;
    if (message == 256)
    {
        if (wParam == 32)
        {
            m_bPressed = true;
            return true;
        }
    }
    else if (message != 257)
    {
        return false;
    }
    if (wParam != 32)
        return false;
    if (m_bPressed)
    {
        m_bPressed = false;
        m_pDialog->SendEvent(0x101, true, this);
    }
    return true;
}

// FUNCTION: CHESS 0x01042bfd
bool CDXUTButton::HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam)
{
    (void)wParam;
    (void)lParam;
    if (!m_bEnabled || !m_bVisible)
        return false;
    if (message == 513 || message == 515)
    {
        if (!ContainsPoint(point))
            return false;
        m_bPressed = true;
        SetCapture(DXUTGetHWND());
        if (!m_bHasFocus)
            m_pDialog->RequestFocus(this);
        return true;
    }
    if (message == 514)
    {
        if (!m_bPressed)
            return false;
        m_bPressed = false;
        ReleaseCapture();
        if (!m_pDialog->m_bKeyboardInputEnabled)
            CDXUTDialog::ClearFocus();
        if (ContainsPoint(point))
            m_pDialog->SendEvent(0x101, true, this);
        return true;
    }
    return false;
}

// FUNCTION: CHESS 0x01042ca0
void CDXUTCheckBox::SetCheckedInternal(bool checked, bool sendEvent)
{
    m_bChecked = checked;
    m_pDialog->SendEvent(0x401, sendEvent, this);
}

bool CDXUTScrollBar::HandleKeyboard(unsigned int message, WPARAM wParam, LPARAM lParam)
{
    (void)message;
    (void)wParam;
    (void)lParam;
    return false;
}

int CDXUTButton::ContainsPoint(POINT point)
{
    return PtInRect(&m_rcBoundingBox, point);
}

// FUNCTION: CHESS 0x01046d53
void CDXUTButton::OnHotkey()
{
    m_pDialog->RequestFocus(this);
    m_pDialog->SendEvent(0x101, true, this);
}

// FUNCTION: CHESS 0x01046da8
void CDXUTCheckBox::OnHotkey()
{
    m_pDialog->RequestFocus(this);
    SetCheckedInternal(!m_bChecked, true);
}

// FUNCTION: CHESS 0x010470bc
bool CDXUTButton::CanHaveFocus()
{
    return m_bVisible && m_bEnabled;
}

bool CDXUTComboBox::CanHaveFocus()
{
    return m_bVisible && m_bEnabled;
}

CDXUTCheckBox::~CDXUTCheckBox() {}

CDXUTStatic::~CDXUTStatic() {}

// FUNCTION: CHESS 0x010470da
CDXUTComboBox::~CDXUTComboBox()
{
    RemoveAllItems();
}
