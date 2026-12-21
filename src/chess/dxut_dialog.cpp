#include "dxut_ui.h"

CDXUTControl* CDXUTDialog::s_pControlFocus;
CDXUTControl* CDXUTDialog::s_pControlPressed;
double CDXUTDialog::s_fTimeRefresh;

// FUNCTION: CHESS 0x01041f58
void CDXUTDialog::SetCallback(void(__stdcall* callback)(unsigned int, int, CDXUTControl*, void*), void* userContext)
{
    m_pCallback = callback;
    m_pCallbackUserContext = userContext;
}

// FUNCTION: CHESS 0x01041f73
void CDXUTDialog::RequestFocus(CDXUTControl* control)
{
    if (s_pControlFocus != control && control->CanHaveFocus())
    {
        if (s_pControlFocus)
            s_pControlFocus->OnFocusOut();
        control->OnFocusIn();
        s_pControlFocus = control;
    }
}

// FUNCTION: CHESS 0x01041fb0
void CDXUTDialog::SetBackgroundColors(DWORD color0, DWORD color1, DWORD color2, DWORD color3)
{
    m_dwBackgroundColors[0] = color0;
    m_dwBackgroundColors[1] = color1;
    m_dwBackgroundColors[2] = color2;
    m_dwBackgroundColors[3] = color3;
}

// FUNCTION: CHESS 0x01041fdd
void CDXUTDialog::SetNextDialog(CDXUTDialog* nextDialog)
{
    if (!nextDialog)
        nextDialog = this;
    m_pNextDialog = nextDialog;
    if (nextDialog)
        nextDialog->m_pPreviousDialog = this;
}

// FUNCTION: CHESS 0x01041fff
void CDXUTDialog::ClearFocus()
{
    if (s_pControlFocus)
    {
        s_pControlFocus->OnFocusOut();
        s_pControlFocus = 0;
    }
    ReleaseCapture();
}

// FUNCTION: CHESS 0x01042892
void CDXUTDialog::SendEvent(unsigned int eventId, bool force, CDXUTControl* control)
{
    if (m_pCallback && (force || m_bEventDispatchEnabled))
        m_pCallback(eventId, control->m_ID, control, m_pCallbackUserContext);
}

// FUNCTION: CHESS 0x010428c2
CDXUTControl* CDXUTDialog::GetControlAtPoint(POINT point)
{
    for (int i = 0; i < m_controls.GetSize(); ++i)
    {
        CDXUTControl* control = m_controls.GetAt(i);
        if (control && control->ContainsPoint(point) && control->GetEnabled() && control->GetVisible())
            return control;
    }
    return 0;
}

// FUNCTION: CHESS 0x01042920
void CDXUTDialog::OnMouseMove(POINT point)
{
    CDXUTControl* control = GetControlAtPoint(point);
    CDXUTControl* oldControl = m_pControlMouseOver;
    if (control != oldControl)
    {
        if (oldControl)
            oldControl->OnMouseLeave();
        m_pControlMouseOver = control;
        if (control)
            control->OnMouseEnter();
    }
}

// FUNCTION: CHESS 0x0104295a
CDXUTElement* CDXUTDialog::GetDefaultElement(unsigned int type, unsigned int state)
{
    for (int i = 0; i < m_defaultElements.GetSize(); ++i)
    {
        CDXUTElementHolder* holder = m_defaultElements.GetAt(i);
        if (holder->m_dwType == type && holder->m_dwState == state)
            return &holder->m_Element;
    }
    return 0;
}

// FUNCTION: CHESS 0x01042999
CDXUTControl* CDXUTDialog::GetControl(int id, unsigned int type, bool visibleOnly)
{
    int count = m_controls.GetSize();
    CDXUTControl* result = 0;
    int index = 0;
    if (count > 0)
    {
        CDXUTControl** control = &m_controls.GetAt(0);
        for (;;)
        {
            CDXUTControl* candidate = *control;
            if (candidate->m_ID == id && candidate->m_Type == type)
            {
                result = candidate;
                break;
            }
            ++index;
            ++control;
            if (index >= count)
                break;
        }
    }
    return result;
}

// FUNCTION: CHESS 0x010429da
CDXUTControl* __stdcall CDXUTDialog::GetNextControl(CDXUTControl* control)
{
    int index = control->m_index + 1;
    CDXUTDialog* dialog = control->m_pDialog;
    if (index >= dialog->m_controls.GetSize())
    {
        index = 0;
        do
        {
            dialog = dialog->m_pNextDialog;
        } while (dialog->m_controls.GetSize() <= 0);
    }
    return dialog->m_controls.GetAt(index);
}

// FUNCTION: CHESS 0x01042a0e
CDXUTControl* __stdcall CDXUTDialog::GetPrevControl(CDXUTControl* control)
{
    int index = control->m_index;
    CDXUTDialog* dialog = control->m_pDialog;
    for (;;)
    {
        int prev = index - 1;
        if (prev >= 0)
            return dialog->m_controls.GetAt(prev);
        dialog = dialog->m_pPreviousDialog;
        if (!dialog)
            dialog = control->m_pDialog;
        index = dialog->m_controls.GetSize();
    }
}

// FUNCTION: CHESS 0x01042a42
void CDXUTDialog::FocusDefaultControl()
{
    for (int i = 0; i < m_controls.GetSize(); ++i)
    {
        CDXUTControl* control = m_controls.GetAt(i);
        if (control->m_bIsDefault)
        {
            ClearFocus();
            s_pControlFocus = control;
            control->OnFocusIn();
            return;
        }
    }
}

// FUNCTION: CHESS 0x01043ae5
void CDXUTDialog::Refresh()
{
    if (s_pControlFocus)
        s_pControlFocus->OnFocusOut();
    if (m_pControlMouseOver)
        m_pControlMouseOver->OnMouseLeave();
    s_pControlFocus = 0;
    s_pControlPressed = 0;
    m_pControlMouseOver = 0;
    for (int i = 0; i < m_controls.GetSize(); ++i)
        m_controls.GetAt(i)->Refresh();
    if (m_bKeyboardInputEnabled)
        FocusDefaultControl();
}

// FUNCTION: CHESS 0x0104429a
bool CDXUTDialog::OnCycleFocus(bool forward)
{
    CDXUTControl* initialFocus = s_pControlFocus;
    CDXUTControl* candidate = 0;
    CDXUTDialog* currentDialog = 0;
    int iterations = 0;
    if (!s_pControlFocus)
    {
        if (forward)
        {
            int dialogCount = m_pResourceManager->m_dialogs.GetSize();
            if (dialogCount <= 0)
                return true;
            int i = 0;
            CDXUTDialog* dialog = 0;
            while (i < dialogCount)
            {
                dialog = m_pResourceManager->m_dialogs.GetAt(i);
                currentDialog = dialog;
                if (dialog && dialog->m_controls.GetSize() > 0)
                {
                    candidate = dialog->m_controls.GetAt(0);
                    break;
                }
                ++i;
            }
            if (!dialog)
                return true;
            if (!candidate)
                return true;
        }
        else
        {
            int dialogIndex = m_pResourceManager->m_dialogs.GetSize() - 1;
            if (dialogIndex < 0)
                return true;
            CDXUTDialog* dialog = 0;
            while (true)
            {
                dialog = m_pResourceManager->m_dialogs.GetAt(dialogIndex);
                currentDialog = dialog;
                if (dialog && dialog->m_controls.GetSize() > 0)
                {
                    candidate = dialog->m_controls.GetAt(dialog->m_controls.GetSize() - 1);
                    break;
                }
                --dialogIndex;
                if (dialogIndex < 0)
                    break;
            }
            if (!dialog)
                return true;
            if (!candidate)
                return true;
        }
    }
    else
    {
        if (s_pControlFocus->m_pDialog != this)
            return false;
        currentDialog = s_pControlFocus->m_pDialog;
        candidate = forward ? GetNextControl(s_pControlFocus) : GetPrevControl(s_pControlFocus);
    }
    for (;;)
    {
        CDXUTDialogResourceManager* rm = m_pResourceManager;
        CDXUTDialog* candidateDialog = candidate->m_pDialog;
        int currentIndex = rm->m_dialogs.IndexOf(currentDialog);
        int candidateIndex = rm->m_dialogs.IndexOf(candidateDialog);
        if (forward ? candidateIndex < currentIndex : currentIndex < candidateIndex)
            break;
        CDXUTControl* focus = candidate;
        if (focus == initialFocus)
            return true;
        if (focus->m_pDialog->m_bKeyboardInputEnabled)
        {
            if (focus->CanHaveFocus())
            {
                if (s_pControlFocus)
                    s_pControlFocus->OnFocusOut();
                s_pControlFocus = focus;
                focus->OnFocusIn();
                return true;
            }
        }
        currentDialog = candidateDialog;
        candidate = forward ? GetNextControl(focus) : GetPrevControl(focus);
        if (++iterations >= 0xFFFF)
            return false;
    }
    if (initialFocus)
        initialFocus->OnFocusOut();
    s_pControlFocus = 0;
    return true;
}

// FUNCTION: CHESS 0x010453b9
void CDXUTDialog::RemoveAllControls()
{
    if (s_pControlFocus && s_pControlFocus->m_pDialog == this)
        s_pControlFocus = 0;
    if (s_pControlPressed && s_pControlPressed->m_pDialog == this)
        s_pControlPressed = 0;
    m_pControlMouseOver = 0;
    for (int i = 0; i < m_controls.GetSize(); ++i)
    {
        CDXUTControl* control = m_controls.GetAt(i);
        if (control)
            delete control;
    }
    m_controls.SetSize(0);
}

// FUNCTION: CHESS 0x01045bfb
long CDXUTDialog::SetDefaultElement(unsigned int type, unsigned int state, CDXUTElement* element)
{
    for (int i = 0; i < m_defaultElements.GetSize(); ++i)
    {
        CDXUTElementHolder* holder = m_defaultElements.GetAt(i);
        if (holder->m_dwType == type && holder->m_dwState == state)
        {
            memcpy(&holder->m_Element, element, sizeof(CDXUTElement));
            return 0;
        }
    }
    CDXUTElementHolder* holder = new CDXUTElementHolder;
    if (!holder)
        return E_OUTOFMEMORY;
    holder->m_dwType = type;
    holder->m_dwState = state;
    memcpy(&holder->m_Element, element, sizeof(CDXUTElement));
    m_defaultElements.Add(holder);
    return 0;
}

// FUNCTION: CHESS 0x01045c81
long CDXUTDialog::InitControl(CDXUTControl* control)
{
    if (!control)
        return E_INVALIDARG;
    control->m_index = m_controls.GetSize();
    for (int i = 0; i < m_defaultElements.GetSize(); ++i)
    {
        CDXUTElementHolder* holder = m_defaultElements.GetAt(i);
        if (holder->m_dwType == static_cast<unsigned int>(control->m_Type))
            control->SetElement(holder->m_dwState, &holder->m_Element);
    }
    long result = control->OnInit();
    if (result >= 0)
        return 0;
    return result;
}

// FUNCTION: CHESS 0x01045ce7
long CDXUTDialog::AddControl(CDXUTControl* control)
{
    long result = InitControl(control);
    if (result >= 0)
    {
        result = m_controls.Add(control);
        if (result >= 0)
            return 0;
    }
    return result;
}
