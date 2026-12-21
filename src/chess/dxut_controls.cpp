#include "dxut_ui.h"

// FUNCTION: CHESS 0x01046c9c
CDXUTStatic::CDXUTStatic(CDXUTDialog* dialog) : CDXUTControl(0)
{
    m_pDialog = dialog;
    m_Type = 1;
    memset(m_strText, 0, sizeof(m_strText));
}

// FUNCTION: CHESS 0x01046d09
CDXUTButton::CDXUTButton(CDXUTDialog* dialog) : CDXUTStatic(0)
{
    m_Type = 0;
    m_dwHotkey = 0;
    m_pDialog = dialog;
    m_bPressed = false;
}

// FUNCTION: CHESS 0x01046d73
CDXUTButton::~CDXUTButton() {}

// FUNCTION: CHESS 0x01046d78
CDXUTCheckBox::CDXUTCheckBox(CDXUTDialog* dialog) : CDXUTButton(0)
{
    m_pDialog = dialog;
    m_Type = 2;
    m_bChecked = false;
}

// FUNCTION: CHESS 0x01046dcc
CDXUTScrollBar::CDXUTScrollBar(CDXUTDialog* dialog) : CDXUTControl(0)
{
    m_pDialog = dialog;
    m_Type = 9;
    m_bShowArrows = true;
    SetRect(&m_rcArrowUp, 0, 0, 0, 0);
    SetRect(&m_rcArrowDown, 0, 0, 0, 0);
    SetRect(&m_rcTrack, 0, 0, 0, 0);
    SetRect(&m_rcThumb, 0, 0, 0, 0);
    m_fLastClickTime = 0.0;
    m_nPosition = 0;
    m_nStart = 0;
    m_nDragState = 0;
    m_nPageSize = 1;
    m_nEnd = 1;
}

// FUNCTION: CHESS 0x01046e58
CDXUTScrollBar::~CDXUTScrollBar() {}

// FUNCTION: CHESS 0x0104704c
CDXUTComboBox::CDXUTComboBox(CDXUTDialog* dialog) : CDXUTButton(0), m_scrollBar(dialog)
{
    m_iSelected = -1;
    m_iHighlighted = -1;
    m_pDialog = dialog;
    m_bDropDown = false;
    m_Type = 4;
    m_nDropDownHeight = 100;
    m_nArrowWidth = 16;
}

// FUNCTION: CHESS 0x010470ca
long CDXUTComboBox::OnInit()
{
    return m_pDialog->InitControl(&m_scrollBar);
}
