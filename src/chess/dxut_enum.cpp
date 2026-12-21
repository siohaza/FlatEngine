#include "dxut_enum.h"

// FUNCTION: CHESS 0x01040e5c
CGrowableArray<CD3DEnumAdapterInfo*>* CD3DEnumeration::GetAdapterInfoList()
{
    return &m_adapterInfoList;
}

// FUNCTION: CHESS 0x01040fcc
void CD3DEnumeration::GetPossibleVertexProcessingList(bool* software, bool* hardware, bool* mixed, bool* pureHardware)
{
    *software = m_bPossibleSoftwareVertexProcessing;
    *hardware = m_bPossibleHardwareVertexProcessing;
    *mixed = m_bPossibleMixedVertexProcessing;
    *pureHardware = m_bPossiblePureHardwareVertexProcessing;
}

// FUNCTION: CHESS 0x010410fb
CD3DEnumAdapterInfo* CD3DEnumeration::GetAdapterInfo(UINT adapterOrdinal)
{
    for (int i = 0; i < m_adapterInfoList.GetSize(); ++i)
    {
        CD3DEnumAdapterInfo* info = m_adapterInfoList.GetAt(i);
        if (info->AdapterOrdinal == adapterOrdinal)
            return info;
    }
    return 0;
}

// FUNCTION: CHESS 0x01041127
CD3DEnumDeviceInfo* CD3DEnumeration::GetDeviceInfo(UINT adapterOrdinal, D3DDEVTYPE deviceType)
{
    CD3DEnumAdapterInfo* adapterInfo = GetAdapterInfo(adapterOrdinal);
    if (!adapterInfo)
        return 0;
    for (int i = 0; i < adapterInfo->m_deviceInfoList.GetSize(); ++i)
    {
        CD3DEnumDeviceInfo* info = adapterInfo->m_deviceInfoList.GetAt(i);
        if (info->DeviceType == deviceType)
            return info;
    }
    return 0;
}

// FUNCTION: CHESS 0x01041166
CD3DEnumDeviceSettingsCombo* CD3DEnumeration::GetDeviceSettingsCombo(UINT adapterOrdinal, D3DDEVTYPE deviceType,
                                                                     D3DFORMAT adapterFormat,
                                                                     D3DFORMAT backBufferFormat, BOOL windowed)
{
    CD3DEnumDeviceInfo* deviceInfo = GetDeviceInfo(adapterOrdinal, deviceType);
    if (!deviceInfo)
        return 0;
    for (int i = 0; i < deviceInfo->m_deviceSettingsList.GetSize(); ++i)
    {
        CD3DEnumDeviceSettingsCombo* combo = deviceInfo->m_deviceSettingsList.GetAt(i);
        if (combo->AdapterFormat == adapterFormat && combo->BackBufferFormat == backBufferFormat &&
            combo->Windowed == windowed)
            return combo;
    }
    return 0;
}

// FUNCTION: CHESS 0x0104140d
void CD3DEnumeration::ResetPossibleDepthStencilFormats()
{
    m_possibleDepthStencilFormats.SetSize(0);
    m_possibleDepthStencilFormats.Add(D3DFMT_D16);
    m_possibleDepthStencilFormats.Add(D3DFMT_D15S1);
    m_possibleDepthStencilFormats.Add(D3DFMT_D24X8);
    m_possibleDepthStencilFormats.Add(D3DFMT_D24S8);
    m_possibleDepthStencilFormats.Add(D3DFMT_D24X4S4);
    m_possibleDepthStencilFormats.Add(D3DFMT_D32);
}

// FUNCTION: CHESS 0x0104148f
void CD3DEnumeration::ResetPossibleMultisampleTypeList()
{
    m_possibleMultisampleTypes.SetSize(0);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_NONE);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_NONMASKABLE);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_2_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_3_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_4_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_5_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_6_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_7_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_8_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_9_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_10_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_11_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_12_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_13_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_14_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_15_SAMPLES);
    m_possibleMultisampleTypes.Add(D3DMULTISAMPLE_16_SAMPLES);
}

// FUNCTION: CHESS 0x010415d4
void CD3DEnumeration::ResetPossiblePresentIntervalList()
{
    m_possiblePresentIntervals.SetSize(0);
    m_possiblePresentIntervals.Add(D3DPRESENT_INTERVAL_IMMEDIATE);
    m_possiblePresentIntervals.Add(D3DPRESENT_INTERVAL_DEFAULT);
    m_possiblePresentIntervals.Add(D3DPRESENT_INTERVAL_ONE);
    m_possiblePresentIntervals.Add(D3DPRESENT_INTERVAL_TWO);
    m_possiblePresentIntervals.Add(D3DPRESENT_INTERVAL_THREE);
    m_possiblePresentIntervals.Add(D3DPRESENT_INTERVAL_FOUR);
}

// FUNCTION: CHESS 0x0104165b
CD3DEnumeration::CD3DEnumeration()
{
    m_pD3D = 0;
    m_IsDeviceAcceptableFunc = 0;
    m_IsDeviceAcceptableFuncUserContext = 0;
    m_bNeedsEnumerate = true;
    m_minWidth = 0;
    m_maxWidth = -1;
    m_minHeight = 0;
    m_maxHeight = -1;
    m_minRefreshRate = 0;
    m_maxRefreshRate = -1;
    m_dwMaxMultiSampleQuality = 0xFFFF;
    ResetPossibleDepthStencilFormats();
    ResetPossibleMultisampleTypeList();
    ResetPossiblePresentIntervalList();
    m_bPossibleSoftwareVertexProcessing = true;
    m_bPossibleHardwareVertexProcessing = true;
    m_bPossibleMixedVertexProcessing = true;
    m_bPossiblePureHardwareVertexProcessing = false;
}

// FUNCTION: CHESS 0x01041b05
void CD3DEnumeration::ClearAdapterInfoList()
{
    for (int i = 0; i < m_adapterInfoList.GetSize(); ++i)
    {
        CD3DEnumAdapterInfo* info = m_adapterInfoList.GetAt(i);
        if (info)
            delete info;
    }
    m_adapterInfoList.SetSize(0);
}

// FUNCTION: CHESS 0x01041b36
CD3DEnumeration::~CD3DEnumeration()
{
    ClearAdapterInfoList();
}

// FUNCTION: CHESS 0x01041f2c
CD3DEnumeration* __stdcall DXUTGetEnumeration()
{
#ifdef __MINGW32__
    static CD3DEnumeration* enumeration = new CD3DEnumeration();
    return enumeration;
#else
    static CD3DEnumeration enumeration;
    return &enumeration;
#endif
}
