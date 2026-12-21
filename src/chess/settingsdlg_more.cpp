#include "settingsdlg.h"
#include "dxut_enum.h"
#include "dxut.h"
#include <d3d9.h>

IDirect3DDevice9* __stdcall DXUTGetD3DDevice();
const D3DSURFACE_DESC* __stdcall DXUTGetBackBufferSurfaceDesc();

// FUNCTION: CHESS 0x010478a9
CD3DSettingsDlg::CD3DSettingsDlg()
{
    m_pStateBlock = 0;
    m_dialogVisible = false;
}

// FUNCTION: CHESS 0x010478c4
long CD3DSettingsDlg::OnRender(float elapsedTime)
{
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    device->Clear(0, 0, D3DCLEAR_TARGET, 0x3F3F, 1.0f, 0);
    if (device->BeginScene() >= 0)
    {
        m_pStateBlock->Capture();
        device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
        m_dialog.OnRender(elapsedTime);
        m_pStateBlock->Apply();
        device->EndScene();
    }
    return 0;
}

// FUNCTION: CHESS 0x01047959
CD3DEnumAdapterInfo* CD3DSettingsDlg::GetCurrentAdapterInfo()
{
    CD3DEnumeration* enumeration = DXUTGetEnumeration();
    if (!enumeration)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    }
    else
    {
        return enumeration->GetAdapterInfo(g_DeviceSettings.AdapterOrdinal);
    }
    return 0;
}

// FUNCTION: CHESS 0x0104797b
CD3DEnumDeviceInfo* CD3DSettingsDlg::GetCurrentDeviceInfo()
{
    CD3DEnumeration* enumeration = DXUTGetEnumeration();
    if (!enumeration)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    }
    else
    {
        return enumeration->GetDeviceInfo(g_DeviceSettings.AdapterOrdinal, g_DeviceSettings.DeviceType);
    }
    return 0;
}

// FUNCTION: CHESS 0x010479a3
CD3DEnumDeviceSettingsCombo* CD3DSettingsDlg::GetCurrentDeviceSettingsCombo()
{
    CD3DEnumeration* enumeration = DXUTGetEnumeration();
    if (!enumeration)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    }
    else
    {
        return enumeration->GetDeviceSettingsCombo(g_DeviceSettings.AdapterOrdinal, g_DeviceSettings.DeviceType,
                                                   g_DeviceSettings.AdapterFormat, g_DeviceSettings.BackBufferFormat,
                                                   g_DeviceSettings.Windowed == 1);
    }
    return 0;
}

// FUNCTION: CHESS 0x01047b86
CD3DSettingsDlg::~CD3DSettingsDlg()
{
    CDXUTDialog::ClearFocus();
}

// FUNCTION: CHESS 0x01047bb2
long CD3DSettingsDlg::OnResetDevice()
{
    const D3DSURFACE_DESC* surfaceDesc = DXUTGetBackBufferSurfaceDesc();
    m_dialog.m_rcClient.left = 0;
    m_dialog.m_rcClient.top = 0;
    m_dialog.m_rcClient.right = surfaceDesc->Width;
    m_dialog.m_rcClient.bottom = surfaceDesc->Height;
    m_dialog.SetBackgroundColors(0xFF628ACE, 0xFF3669C0, 0xFF3669C0, 0xFF0A49B3);
    IDirect3DDevice9* device = DXUTGetD3DDevice();
    device->BeginStateBlock();
    device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    device->EndStateBlock(&m_pStateBlock);
    return 0;
}

// FUNCTION: CHESS 0x01047ca1
void CD3DSettingsDlg::AddDepthStencilBufferFormat(D3DFORMAT format)
{
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(14, 4, true));
    const wchar_t* text = DXUTD3DFormatToString(format, true);
    if (!control->ContainsItem(text, 0))
        control->AddItem(DXUTD3DFormatToString(format, true), format);
}

// FUNCTION: CHESS 0x01047ea0
void CD3DSettingsDlg::CreateControls()
{
    m_dialog.m_bKeyboardInputEnabled = true;
    m_dialog.SetFont(0, L"Arial", 15, 400);
    m_dialog.SetFont(1, L"Arial", 28, 700);
    CDXUTElement* element = m_dialog.GetDefaultElement(1, 0);
    if (element)
    {
        element->m_dwFontColor = 6;
        CDXUTStatic* title = 0;
        m_dialog.AddStatic(-1, L"Direct3D Settings", 10, 5, 400, 50, 0, &title);
        CDXUTElement* titleElement = title->m_Elements.GetAt(0);
        titleElement->m_iFont = 1;
        titleElement->m_dwFontColor = 0;
    }
    m_dialog.AddStatic(-1, L"Display Adapter", 10, 50, 180, 23, 0, 0);
    m_dialog.AddComboBox(3, 200, 50, 300, 23, 0, 0, 0);
    m_dialog.AddStatic(-1, L"Render Device", 10, 75, 180, 23, 0, 0);
    m_dialog.AddComboBox(4, 200, 75, 300, 23, 0, 0, 0);
    m_dialog.AddCheckBox(19, L"Clip to device when window spans across multiple monitors", 250, 126, 400, 16, 0, 0, 0,
                         0);
    m_dialog.AddStatic(-1, L"Back Buffer Format", 10, 265, 180, 23, 0, 0);
    m_dialog.AddComboBox(13, 200, 265, 300, 23, 0, 0, 0);
    m_dialog.AddStatic(-1, L"Depth/Stencil Format", 10, 290, 180, 23, 0, 0);
    m_dialog.AddComboBox(14, 200, 290, 300, 23, 0, 0, 0);
    m_dialog.AddStatic(-1, L"Multisample Type", 10, 315, 180, 23, 0, 0);
    m_dialog.AddComboBox(15, 200, 315, 300, 23, 0, 0, 0);
    m_dialog.AddStatic(-1, L"Multisample Quality", 10, 340, 180, 23, 0, 0);
    m_dialog.AddComboBox(16, 200, 340, 300, 23, 0, 0, 0);
    m_dialog.AddStatic(-1, L"Vertex Processing", 10, 365, 180, 23, 0, 0);
    m_dialog.AddComboBox(17, 200, 365, 300, 23, 0, 0, 0);
    m_dialog.AddStatic(-1, L"Present Interval", 10, 390, 180, 23, 0, 0);
    m_dialog.AddComboBox(18, 200, 390, 300, 23, 0, 0, 0);
    m_dialog.AddButton(1, L"OK", 230, 435, 73, 31, 0, 0, 0);
    m_dialog.AddButton(2, L"Cancel", 315, 435, 73, 31, 0, 1, 0);
}

// FUNCTION: CHESS 0x01048128
long CD3DSettingsDlg::OnMultisampleQualityChanged()
{
    g_DeviceSettings.MultiSampleQuality = GetSelectedMultisampleQuality();
    return 0;
}

// FUNCTION: CHESS 0x01048135
long CD3DSettingsDlg::OnVertexProcessingChanged()
{
    DWORD vertexProcessing = g_DeviceSettings.VertexProcessing & 0xFFFFFF0F;
    DWORD selected = GetSelectedVertexProcessingType();
    if (selected & 0x10)
        selected |= 0x40;
    g_DeviceSettings.VertexProcessing = vertexProcessing | selected;
    return 0;
}

// FUNCTION: CHESS 0x0104815b
long CD3DSettingsDlg::OnPresentIntervalChanged()
{
    g_DeviceSettings.PresentInterval = GetSelectedPresentInterval();
    return 0;
}

// FUNCTION: CHESS 0x01048168
long CD3DSettingsDlg::OnDeviceClipChanged()
{
    if (IsDeviceClip())
        g_DeviceSettings.Flags |= 4;
    else
        g_DeviceSettings.Flags &= ~4u;
    return 0;
}

// FUNCTION: CHESS 0x01048184
void CD3DSettingsDlg::Init(CDXUTDialogResourceManager* resourceManager)
{
    m_dialog.Init(resourceManager, false);
    CreateControls();
}

// FUNCTION: CHESS 0x010481a5
long CD3DSettingsDlg::OnMultisampleTypeChanged()
{
    D3DMULTISAMPLE_TYPE selected = GetSelectedMultisampleType();
    g_DeviceSettings.MultiSampleType = selected;
    CD3DEnumDeviceSettingsCombo* combo = GetCurrentDeviceSettingsCombo();
    if (!combo)
        return E_FAIL;
    DWORD quality = 0;
    int index = 0;
    if (combo->m_multiSampleTypeList.GetSize() > 0)
    {
        for (; index < combo->m_multiSampleTypeList.GetSize(); ++index)
        {
            if (combo->m_multiSampleTypeList.GetAt(index) == selected)
            {
                quality = combo->m_multiSampleQualityList.GetAt(index);
                break;
            }
        }
    }
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(16, 4, true));
    control->RemoveAllItems();
    for (unsigned int i = 0; i < quality; ++i)
        AddMultisampleQuality(i);
    control->SetSelectedByData(g_DeviceSettings.MultiSampleQuality);
    long result = OnMultisampleQualityChanged();
    if (result >= 0)
        return 0;
    return result;
}

// FUNCTION: CHESS 0x01048240
long CD3DSettingsDlg::OnDepthStencilBufferFormatChanged()
{
    D3DFORMAT selected = GetSelectedDepthStencilBufferFormat();
    if (g_DeviceSettings.DepthStencil)
        g_DeviceSettings.DepthStencilFormat = selected;
    CD3DEnumDeviceSettingsCombo* combo = GetCurrentDeviceSettingsCombo();
    if (!combo)
        return E_FAIL;
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(15, 4, true));
    if (!control)
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    control->RemoveAllItems();
    for (int i = 0; i < combo->m_multiSampleTypeList.GetSize(); ++i)
    {
        D3DMULTISAMPLE_TYPE msType = combo->m_multiSampleTypeList.GetAt(i);
        bool conflict = false;
        for (int j = 0; j < combo->m_DSMSConflictList.GetSize(); ++j)
        {
            CD3DEnumDSMSConflict& c = combo->m_DSMSConflictList.GetAt(j);
            if (c.Format == selected && c.MultiSampleType == msType)
            {
                conflict = true;
                break;
            }
        }
        if (!conflict)
            AddMultisampleType(msType);
    }
    control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(15, 4, true));
    if (!control)
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    control->SetSelectedByData(g_DeviceSettings.MultiSampleType);
    long result = OnMultisampleTypeChanged();
    if (result >= 0)
        return 0;
    return result;
}

// FUNCTION: CHESS 0x01048323
long CD3DSettingsDlg::OnBackBufferFormatChanged()
{
    D3DFORMAT selected = GetSelectedBackBufferFormat();
    D3DFORMAT adapterFormat = g_DeviceSettings.AdapterFormat;
    g_DeviceSettings.BackBufferFormat = selected;
    CD3DEnumDeviceInfo* deviceInfo = GetCurrentDeviceInfo();
    if (!deviceInfo)
        return E_FAIL;
    CD3DEnumeration* enumeration = DXUTGetEnumeration();
    bool software = false, hardware = false, mixed = false, pureHardware = false;
    enumeration->GetPossibleVertexProcessingList(&software, &hardware, &mixed, &pureHardware);
    for (int i = 0; i < deviceInfo->m_deviceSettingsList.GetSize(); ++i)
    {
        CD3DEnumDeviceSettingsCombo* combo = deviceInfo->m_deviceSettingsList.GetAt(i);
        if (combo->Windowed == (g_DeviceSettings.Windowed == 1) && combo->AdapterFormat == adapterFormat &&
            combo->BackBufferFormat == selected)
        {
            CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(14, 4, true));
            control->RemoveAllItems();
            control->SetEnabled(g_DeviceSettings.DepthStencil == 1);
            if (g_DeviceSettings.DepthStencil)
            {
                for (int j = 0; j < combo->m_depthStencilFormatList.GetSize(); ++j)
                    AddDepthStencilBufferFormat(combo->m_depthStencilFormatList.GetAt(j));
                control->SetSelectedByData(g_DeviceSettings.DepthStencilFormat);
            }
            else if (!control->ContainsItem(L"(not used)", 0))
            {
                control->AddItem(L"(not used)", 0);
            }
            long result = OnDepthStencilBufferFormatChanged();
            if (result < 0)
                return result;
            CDXUTComboBox* vpControl = static_cast<CDXUTComboBox*>(m_dialog.GetControl(17, 4, true));
            vpControl->RemoveAllItems();
            if (software)
                AddVertexProcessingType(0x20);
            if (hardware && (deviceInfo->m_caps.DevCaps & 0x10000))
                AddVertexProcessingType(0x40);
            if (mixed && (deviceInfo->m_caps.DevCaps & 0x100000))
                AddVertexProcessingType(0x10);
            if (pureHardware && (deviceInfo->m_caps.DevCaps & 0x10000))
                AddVertexProcessingType(0x80);
            if (g_DeviceSettings.VertexProcessing & 0x10)
                vpControl->SetSelectedByData(0x10);
            else if (g_DeviceSettings.VertexProcessing & 0x20)
                vpControl->SetSelectedByData(0x20);
            else if (g_DeviceSettings.VertexProcessing & 0x40)
                vpControl->SetSelectedByData(0x40);
            else if (g_DeviceSettings.VertexProcessing & 0x80)
                vpControl->SetSelectedByData(0x80);
            result = OnVertexProcessingChanged();
            if (result < 0)
                return result;
            CDXUTComboBox* presentControl = static_cast<CDXUTComboBox*>(m_dialog.GetControl(18, 4, true));
            presentControl->RemoveAllItems();
            for (int j = 0; j < combo->m_presentIntervalList.GetSize(); ++j)
                AddPresentInterval(combo->m_presentIntervalList.GetAt(j));
            presentControl->SetSelectedByData(g_DeviceSettings.PresentInterval);
            result = OnPresentIntervalChanged();
            if (result < 0)
                return result;
        }
    }
    return 0;
}

// FUNCTION: CHESS 0x0104856c
long CD3DSettingsDlg::OnDeviceTypeChanged()
{
    g_DeviceSettings.DeviceType = GetSelectedDeviceType();
    if (!GetCurrentDeviceInfo())
        return E_FAIL;
    long result = OnBackBufferFormatChanged();
    if (result >= 0)
        return 0;
    return result;
}

// FUNCTION: CHESS 0x0104859c
long CD3DSettingsDlg::OnAdapterChanged()
{
    g_DeviceSettings.AdapterOrdinal = GetSelectedAdapter();
    CDXUTComboBox* control = static_cast<CDXUTComboBox*>(m_dialog.GetControl(4, 4, true));
    if (!control)
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    control->RemoveAllItems();
    CD3DEnumAdapterInfo* adapterInfo = GetCurrentAdapterInfo();
    if (!adapterInfo)
        return E_FAIL;
    for (int i = 0; i < adapterInfo->m_deviceInfoList.GetSize(); ++i)
    {
        CD3DEnumDeviceInfo* deviceInfo = adapterInfo->m_deviceInfoList.GetAt(i);
        AddDeviceType(deviceInfo->DeviceType);
    }
    control->SetSelectedByData(g_DeviceSettings.DeviceType);
    long result = OnDeviceTypeChanged();
    if (result >= 0)
        return 0;
    return result;
}

// FUNCTION: CHESS 0x01048636
long CD3DSettingsDlg::MsgProc(HWND hWnd, unsigned int message, WPARAM wParam, LPARAM lParam)
{
    m_dialog.CDXUTDialog::MsgProc(hWnd, message, wParam, lParam);
    if (message == 256 && wParam == 113)
        m_dialogVisible = false;
    return 0;
}

// FUNCTION: CHESS 0x0104866f
void CD3DSettingsDlg::OnEvent(unsigned int eventId, int controlId, CDXUTControl* control)
{
    (void)eventId;
    if (controlId > 14)
    {
        switch (controlId)
        {
        case 15:
            OnMultisampleTypeChanged();
            break;
        case 16:
            OnMultisampleQualityChanged();
            break;
        case 17:
            OnVertexProcessingChanged();
            break;
        case 18:
            OnPresentIntervalChanged();
            break;
        case 19:
            OnDeviceClipChanged();
            break;
        }
    }
    else
    {
        switch (controlId)
        {
        case 14:
            OnDepthStencilBufferFormatChanged();
            break;
        case 1:
        {
            g_DeviceSettings.FullScreen_RefreshRateInHz = 0;
            RECT rect;
            GetClientRect(DXUTGetHWND(), &rect);
            g_DeviceSettings.BackBufferWidth = rect.right - rect.left;
            g_DeviceSettings.BackBufferHeight = rect.bottom - rect.top;
            if (g_DeviceSettings.MultiSampleType)
                g_DeviceSettings.Flags &= ~1u;
            DXUTCreateDeviceFromSettings(&g_DeviceSettings, 0, 0);
            m_dialogVisible = false;
            break;
        }
        case 2:
            m_dialogVisible = false;
            break;
        case 3:
            OnAdapterChanged();
            break;
        case 4:
            OnDeviceTypeChanged();
            break;
        case 13:
            OnBackBufferFormatChanged();
            break;
        }
    }
    (void)control;
}

// FUNCTION: CHESS 0x0104875c
void __stdcall CD3DSettingsDlg::StaticOnEvent(unsigned int eventId, int controlId, CDXUTControl* control,
                                              void* userContext)
{
    if (userContext)
        static_cast<CD3DSettingsDlg*>(userContext)->OnEvent(eventId, controlId, control);
}

// FUNCTION: CHESS 0x0104877a
long CD3DSettingsDlg::OnCreateDevice(IDirect3DDevice9* device)
{
    if (!device)
        return E_INVALIDARG;
    m_dialog.SetCallback(StaticOnEvent, this);
    return 0;
}
