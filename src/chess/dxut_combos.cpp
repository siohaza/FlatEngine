#include "dxut_ui.h"
#include "dxut.h"
#ifndef SPI_GETWHEELSCROLLLINES
#define SPI_GETWHEELSCROLLLINES 0x68
#endif
double __stdcall DXUTGetTime();

int s_dragOffset;
bool s_dragging;

// FUNCTION: CHESS 0x010421ee
void CDXUTScrollBar::UpdateThumbRect()
{
    int start = m_nStart;
    int pageSize = m_nPageSize;
    int span = m_nEnd - start;
    if (span <= pageSize)
    {
        m_bShowArrows = false;
        m_rcThumb.bottom = m_rcThumb.top;
        return;
    }
    int thumbSize;
    if (pageSize * (m_rcTrack.bottom - m_rcTrack.top) / span <= 8)
        thumbSize = 8;
    else
        thumbSize = pageSize * (m_rcTrack.bottom - m_rcTrack.top) / span;
    m_bShowArrows = true;
    m_rcThumb.top =
        m_rcTrack.top + (m_nPosition - start) * (m_rcTrack.bottom - m_rcTrack.top - thumbSize) / (span - m_nPageSize);
    m_rcThumb.bottom = m_rcThumb.top + thumbSize;
}

// FUNCTION: CHESS 0x0104227b
void CDXUTScrollBar::ShowItem(int item)
{
    if (item < 0)
        item = 0;
    if (item >= m_nEnd)
        item = m_nEnd - 1;
    if (m_nPosition > item)
    {
        m_nPosition = item;
    }
    else if (m_nPageSize + m_nPosition <= item)
    {
        m_nPosition = item - m_nPageSize + 1;
    }
    UpdateThumbRect();
}

// FUNCTION: CHESS 0x010422c0
void CDXUTScrollBar::Cap()
{
    int start = m_nStart;
    int position = m_nPosition;
    if (position < start || m_nEnd - start <= m_nPageSize)
        m_nPosition = start;
    else if (m_nPageSize + position > m_nEnd)
        m_nPosition = m_nEnd - m_nPageSize;
}

// FUNCTION: CHESS 0x0104273f
void CDXUTScrollBar::SetPageSize(int pageSize)
{
    m_nPageSize = pageSize;
    Cap();
    UpdateThumbRect();
}

// FUNCTION: CHESS 0x01042cc3
void CDXUTComboBox::SetTextColor(DWORD color)
{
    CDXUTElement* element = m_Elements.GetAt(0);
    if (element)
        element->m_FontColor.m_StateColors[0] = color;
    element = m_Elements.GetAt(2);
    if (element)
        element->m_FontColor.m_StateColors[0] = color;
}

// FUNCTION: CHESS 0x01042ce8
void CDXUTComboBox::OnFocusOut()
{
    m_bHasFocus = false;
    m_bDropDown = false;
}

// FUNCTION: CHESS 0x01042cf4
void CDXUTComboBox::OnHotkey()
{
    if (!m_bDropDown && m_iSelected != -1)
    {
        m_pDialog->RequestFocus(this);
        ++m_iSelected;
        if (m_iSelected >= m_items.GetSize())
            m_iSelected = 0;
        m_iHighlighted = m_iSelected;
        m_pDialog->SendEvent(0x201, true, this);
    }
}

// FUNCTION: CHESS 0x01042d4d
int CDXUTComboBox::FindItem(const wchar_t* text, int start)
{
    if (!text)
        return -1;
    int count = m_items.GetSize();
    for (int i = start; i < count; ++i)
    {
        if (wcscmp(m_items.GetAt(i)->m_strText, text) == 0)
            return i;
    }
    return -1;
}

// FUNCTION: CHESS 0x01042dbc
DWORD CDXUTComboBox::GetSelectedData()
{
    int index = m_iSelected;
    if (index < 0)
        return 0;
    return m_items.GetAt(index)->m_value;
}

// FUNCTION: CHESS 0x01042dd9
long CDXUTComboBox::SetSelectedByData(DWORD data)
{
    for (int i = 0; i < m_items.GetSize(); ++i)
    {
        if (m_items.GetAt(i)->m_value == data)
        {
            m_iSelected = i;
            m_iHighlighted = i;
            m_pDialog->SendEvent(0x201, false, this);
            return 0;
        }
    }
    return E_FAIL;
}

// FUNCTION: CHESS 0x01042e32
void CDXUTScrollBar::UpdateRects()
{
    CDXUTControl::UpdateRects();
    int width = m_rcBoundingBox.right - m_rcBoundingBox.left;
    SetRect(&m_rcArrowUp, m_rcBoundingBox.left, m_rcBoundingBox.top, m_rcBoundingBox.right,
            m_rcBoundingBox.top + width);
    SetRect(&m_rcArrowDown, m_rcBoundingBox.left, m_rcBoundingBox.bottom - width, m_rcBoundingBox.right,
            m_rcBoundingBox.bottom);
    SetRect(&m_rcTrack, m_rcArrowUp.left, m_rcArrowUp.bottom, m_rcArrowDown.right, m_rcArrowDown.top);
    m_rcThumb.left = m_rcArrowUp.left;
    m_rcThumb.right = m_rcArrowUp.right;
    UpdateThumbRect();
}

// FUNCTION: CHESS 0x01042ea2
void CDXUTScrollBar::Scroll(int amount)
{
    m_nPosition += amount;
    Cap();
    UpdateThumbRect();
}

// FUNCTION: CHESS 0x01042ebe
bool CDXUTScrollBar::HandleMouse(unsigned int message, POINT point, WPARAM wParam, LPARAM lParam)
{
    (void)wParam;
    (void)lParam;
    m_ptDrag = point;
    if (message == 0x200)
    {
        if (!s_dragging)
            return false;
        int newTop = point.y - s_dragOffset;
        int trackTop = m_rcTrack.top;
        m_rcThumb.bottom += point.y - m_rcThumb.top - s_dragOffset;
        m_rcThumb.top = newTop;
        if (newTop >= trackTop)
        {
            int bottom = m_rcThumb.bottom;
            int trackBottom = m_rcTrack.bottom;
            if (bottom <= trackBottom)
            {
                int range = m_nEnd - m_nStart - m_nPageSize;
                int trackHeightWithThumb = m_rcTrack.bottom + m_rcThumb.top - m_rcThumb.bottom - m_rcTrack.top;
                m_nPosition = m_nStart +
                              range * (m_rcThumb.top + trackHeightWithThumb / 2 - m_rcTrack.top) / trackHeightWithThumb;
                return true;
            }
            OffsetRect(&m_rcThumb, 0, trackBottom - bottom);
        }
        else
        {
            OffsetRect(&m_rcThumb, 0, trackTop - newTop);
        }
        int range = m_nEnd - m_nStart - m_nPageSize;
        int trackHeightWithThumb = m_rcTrack.bottom + m_rcThumb.top - m_rcThumb.bottom - m_rcTrack.top;
        m_nPosition =
            m_nStart + range * (m_rcThumb.top + trackHeightWithThumb / 2 - m_rcTrack.top) / trackHeightWithThumb;
        return true;
    }
    if (message == 0x201 || message == 0x203 || message == 0x202)
    {
        if (message == 0x202)
        {
            s_dragging = false;
            ReleaseCapture();
            UpdateThumbRect();
            m_nDragState = 0;
            return false;
        }
        if (PtInRect(&m_rcArrowUp, point))
        {
            SetCapture(DXUTGetHWND());
            if (m_nPosition > m_nStart)
                --m_nPosition;
            UpdateThumbRect();
            m_nDragState = 1;
            m_fLastClickTime = DXUTGetTime();
            return true;
        }
        if (PtInRect(&m_rcArrowDown, point))
        {
            SetCapture(DXUTGetHWND());
            if (m_nPosition + m_nPageSize < m_nEnd)
                ++m_nPosition;
            UpdateThumbRect();
            m_nDragState = 2;
            m_fLastClickTime = DXUTGetTime();
            return true;
        }
        if (PtInRect(&m_rcThumb, point))
        {
            SetCapture(DXUTGetHWND());
            s_dragOffset = point.y - m_rcThumb.top;
            s_dragging = true;
            return true;
        }
        if (m_rcTrack.left > point.x || m_rcTrack.right <= point.x)
            return false;
        SetCapture(DXUTGetHWND());
        int delta;
        if (m_rcThumb.top > point.y || m_rcTrack.top > point.y)
        {
            if (m_rcThumb.bottom > point.y || m_rcTrack.bottom <= point.y)
                return false;
            delta = m_nPageSize - 1;
        }
        else
        {
            delta = 1 - m_nPageSize;
        }
        Scroll(delta);
        return true;
    }
    return false;
}

// FUNCTION: CHESS 0x010430f5
void CDXUTScrollBar::SetTrackRange(int start, int end)
{
    m_nStart = start;
    m_nEnd = end;
    Cap();
    UpdateThumbRect();
}

// FUNCTION: CHESS 0x010450c8
long CDXUTComboBox::AddItem(const wchar_t* text, DWORD data)
{
    if (!text)
        return E_INVALIDARG;
    CDXUTComboBoxItem* item = new CDXUTComboBoxItem;
    if (!item)
        return E_OUTOFMEMORY;
    memset(item, 0, sizeof(CDXUTComboBoxItem));
    wcscpy_s(item->m_strText, 0x100, text);
    item->m_value = data;
    m_items.Add(item);
    m_scrollBar.SetTrackRange(0, m_items.GetSize());
    if (m_items.GetSize() == 1)
    {
        m_iSelected = 0;
        m_iHighlighted = 0;
        m_pDialog->SendEvent(0x201, false, this);
    }
    return 0;
}

// FUNCTION: CHESS 0x01045170
bool CDXUTComboBox::ContainsItem(const wchar_t* text, int start)
{
    return FindItem(text, start) != -1;
}

// FUNCTION: CHESS 0x01046652
void CDXUTComboBox::RemoveAllItems()
{
    for (int i = 0; i < m_items.GetSize(); ++i)
        delete m_items.GetAt(i);
    m_items.SetSize(0);
    m_scrollBar.SetTrackRange(0, 1);
    m_iSelected = -1;
    m_iHighlighted = -1;
}
