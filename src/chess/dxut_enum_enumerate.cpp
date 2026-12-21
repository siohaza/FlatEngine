#include "dxut_enum.h"
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

IDirect3D9* __stdcall DXUTGetD3DObject();

int __cdecl CompareFunction(const void* p1, const void* p2)
{
    const D3DDISPLAYMODE* a = static_cast<const D3DDISPLAYMODE*>(p1);
    const D3DDISPLAYMODE* b = static_cast<const D3DDISPLAYMODE*>(p2);
    if (a->Width != b->Width)
        return a->Width > b->Width ? 1 : -1;
    if (a->Height != b->Height)
        return a->Height > b->Height ? 1 : -1;
    if (a->Format != b->Format)
        return a->Format > b->Format ? 1 : -1;
    if (a->RefreshRate != b->RefreshRate)
        return a->RefreshRate > b->RefreshRate ? 1 : -1;
    return 0;
}

// FUNCTION: CHESS 0x010417fd
long CD3DEnumeration::EnumerateDeviceCombos(CD3DEnumAdapterInfo* adapterInfo, CD3DEnumDeviceInfo* deviceInfo,
                                            CGrowableArray<D3DFORMAT>* adapterFormats)
{
    static const D3DFORMAT backBufferFormats[6] = {D3DFMT_A8R8G8B8, D3DFMT_X8R8G8B8, D3DFMT_A2R10G10B10,
                                                   D3DFMT_R5G6B5,   D3DFMT_A1R5G5B5, D3DFMT_X1R5G5B5};
    if (adapterFormats->GetSize() <= 0)
        return 0;
    for (int formatIndex = 0; formatIndex < adapterFormats->GetSize(); ++formatIndex)
    {
        D3DFORMAT adapterFormat = adapterFormats->GetAt(formatIndex);
        for (int backIndex = 0; backIndex < 6; ++backIndex)
        {
            for (int windowed = 0; windowed < 2; ++windowed)
            {
                D3DFORMAT backBufferFormat = backBufferFormats[backIndex];
                if ((windowed || adapterInfo->m_displayModeList.GetSize() > 0) &&
                    m_pD3D->CheckDeviceType(adapterInfo->AdapterOrdinal, deviceInfo->DeviceType, adapterFormat,
                                            backBufferFormat, windowed) >= 0 &&
                    (!m_bNeedsEnumerate ||
                     m_pD3D->CheckDeviceFormat(adapterInfo->AdapterOrdinal, deviceInfo->DeviceType, adapterFormat,
                                               0x80000, D3DRTYPE_TEXTURE, backBufferFormat) >= 0))
                {
                    if (!m_IsDeviceAcceptableFunc ||
                        m_IsDeviceAcceptableFunc(&deviceInfo->m_caps, adapterFormat, backBufferFormat,
                                                 m_IsDeviceAcceptableFuncUserContext))
                    {
                        CD3DEnumDeviceSettingsCombo* combo = new CD3DEnumDeviceSettingsCombo;
                        if (!combo)
                            return E_OUTOFMEMORY;
                        combo->AdapterOrdinal = adapterInfo->AdapterOrdinal;
                        combo->DeviceType = deviceInfo->DeviceType;
                        combo->AdapterFormat = adapterFormat;
                        combo->BackBufferFormat = backBufferFormat;
                        combo->Windowed = windowed != 0;
                        BuildDepthStencilFormatList(combo);
                        BuildMultiSampleTypeList(combo);
                        if (combo->m_multiSampleTypeList.GetSize() > 0)
                        {
                            BuildDSMSConflictList(combo);
                            BuildPresentIntervalList(deviceInfo, combo);
                            combo->m_pAdapterInfo = adapterInfo;
                            combo->m_pDeviceInfo = deviceInfo;
                            deviceInfo->m_deviceSettingsList.Add(combo);
                        }
                        else
                        {
                            delete combo;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// FUNCTION: CHESS 0x01041a3e
long CD3DEnumeration::EnumerateDevices(CD3DEnumAdapterInfo* adapterInfo, CGrowableArray<D3DFORMAT>* adapterFormats)
{
    static const D3DDEVTYPE deviceTypes[3] = {D3DDEVTYPE_HAL, D3DDEVTYPE_SW, D3DDEVTYPE_REF};
    for (int i = 0; i < 3; ++i)
    {
        CD3DEnumDeviceInfo* deviceInfo = new CD3DEnumDeviceInfo;
        if (!deviceInfo)
            return E_OUTOFMEMORY;
        deviceInfo->DeviceType = deviceTypes[i];
        if (m_pD3D->GetDeviceCaps(adapterInfo->AdapterOrdinal, deviceInfo->DeviceType, &deviceInfo->m_caps) < 0 ||
            EnumerateDeviceCombos(adapterInfo, deviceInfo, adapterFormats) < 0 ||
            deviceInfo->m_deviceSettingsList.GetSize() <= 0)
        {
            delete deviceInfo;
        }
        else
        {
            adapterInfo->m_deviceInfoList.Add(deviceInfo);
        }
    }
    return 0;
}

// FUNCTION: CHESS 0x01041b81
long CD3DEnumeration::Enumerate(IDirect3D9* pD3D,
                                bool(__stdcall* isDeviceAcceptable)(D3DCAPS9*, D3DFORMAT, D3DFORMAT, void*),
                                void* userContext)
{
    if (!pD3D)
    {
        pD3D = DXUTGetD3DObject();
        if (!pD3D)
            return static_cast<long>(0x80040901u);
    }
    m_IsDeviceAcceptableFunc = isDeviceAcceptable;
    m_pD3D = pD3D;
    m_IsDeviceAcceptableFuncUserContext = userContext;
    ClearAdapterInfoList();
    static const D3DFORMAT adapterFormats[4] = {D3DFMT_X8R8G8B8, D3DFMT_X1R5G5B5, D3DFMT_R5G6B5, D3DFMT_A2R10G10B10};
    CGrowableArray<D3DFORMAT> formatList;
    UINT adapterCount = pD3D->GetAdapterCount();
    long result = 0;
    for (UINT adapter = 0; adapter < adapterCount; ++adapter)
    {
        CD3DEnumAdapterInfo* info = new CD3DEnumAdapterInfo;
        if (!info)
        {
            result = E_OUTOFMEMORY;
            break;
        }
        info->AdapterOrdinal = adapter;
        pD3D->GetAdapterIdentifier(adapter, 0, &info->m_adapterIdentifier);
        info->m_displayModeList.SetSize(0);
        for (int i = 0; i < 4; ++i)
        {
            D3DFORMAT format = adapterFormats[i];
            UINT modeCount = pD3D->GetAdapterModeCount(adapter, format);
            for (UINT k = 0; k < modeCount; ++k)
            {
                D3DDISPLAYMODE displayMode;
                pD3D->EnumAdapterModes(adapter, format, k, &displayMode);
                if (displayMode.Width >= static_cast<UINT>(m_minWidth) &&
                    displayMode.Height >= static_cast<UINT>(m_minHeight) &&
                    displayMode.Width <= static_cast<UINT>(m_maxWidth) &&
                    displayMode.Height <= static_cast<UINT>(m_maxHeight) &&
                    displayMode.RefreshRate >= static_cast<UINT>(m_minRefreshRate) &&
                    displayMode.RefreshRate <= static_cast<UINT>(m_maxRefreshRate))
                {
                    info->m_displayModeList.Add(displayMode);
                    if (formatList.IndexOf(format) == -1)
                        formatList.Add(format);
                }
            }
        }
        D3DDISPLAYMODE currentMode;
        pD3D->GetAdapterDisplayMode(adapter, &currentMode);
        if (formatList.IndexOf(currentMode.Format) == -1)
            formatList.Add(currentMode.Format);
        qsort(info->m_displayModeList.GetData(), info->m_displayModeList.GetSize(), sizeof(D3DDISPLAYMODE),
              CompareFunction);
        if (EnumerateDevices(info, &formatList) < 0 || info->m_deviceInfoList.GetSize() <= 0)
        {
            delete info;
        }
        else
        {
            long hr = m_adapterInfoList.Add(info);
            if (hr < 0)
            {
                result = hr;
                break;
            }
        }
    }
    bool uniqueDescriptions = true;
    int adapterCountResult = m_adapterInfoList.GetSize();
    if (adapterCountResult > 0)
    {
        for (int i = 0; i < adapterCountResult; ++i)
        {
            if (i + 1 < adapterCountResult)
            {
                const char* name = m_adapterInfoList.GetAt(i)->m_adapterIdentifier.Description;
                for (int j = i + 1; j < adapterCountResult; ++j)
                {
                    if (_stricmp(name, m_adapterInfoList.GetAt(j)->m_adapterIdentifier.Description) == 0)
                    {
                        uniqueDescriptions = false;
                        break;
                    }
                }
                if (!uniqueDescriptions)
                    break;
            }
        }
    }
    for (int k = 0; k < m_adapterInfoList.GetSize(); ++k)
    {
        CD3DEnumAdapterInfo* info = m_adapterInfoList.GetAt(k);
        MultiByteToWideChar(0, 0, info->m_adapterIdentifier.Description, -1, info->m_szAdapterName, 100);
        info->m_szAdapterName[100] = 0;
        if (!uniqueDescriptions)
        {
            wchar_t buffer[100];
            swprintf_s(buffer, 0x64, L" (#%d)", info->AdapterOrdinal);
            wcscat_s(info->m_szAdapterName, 0x100, buffer);
        }
    }
    return result;
}
