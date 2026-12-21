#define DIRECTINPUT_VERSION 0x0800
#include "dxut.h"
#include "dxutstate.h"
#include "dxut_enum.h"
#include <d3d9.h>
#include <dinput.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

IDirect3D9* __stdcall DXUTGetD3DObject();
CD3DEnumeration* __stdcall DXUTPrepareEnumerationObject(bool bEnumerate);
long __stdcall DXUTFindValidResolution(CD3DEnumDeviceSettingsCombo* combo, D3DDISPLAYMODE displayMode,
                                       D3DDISPLAYMODE* outMode);
unsigned int __stdcall DXUTColorChannelBits(D3DFORMAT format);
unsigned int __stdcall DXUTDepthBits(D3DFORMAT format);
unsigned int __stdcall DXUTStencilBits(D3DFORMAT format);
const wchar_t* __stdcall DXUTD3DFormatToString(D3DFORMAT format, bool bWithPrefix);

// FUNCTION: CHESS 0x0103bef9
void __stdcall DXUTBuildOptimalDeviceSettings(DXUTDeviceSettings* pOptimal, DXUTDeviceSettings* pSettings,
                                              DXUTMatchOptions* pMatchOptions)
{
    IDirect3D9* d3d = DXUTGetD3DObject();
    D3DDISPLAYMODE displayMode;
    memset(pOptimal, 0, sizeof(*pOptimal));
    d3d->GetAdapterDisplayMode(0, &displayMode);
    if (pMatchOptions->eAdapterOrdinal)
        pOptimal->AdapterOrdinal = pSettings->AdapterOrdinal;
    else
        pOptimal->AdapterOrdinal = 0;
    if (pMatchOptions->eDeviceType)
        pOptimal->DeviceType = pSettings->DeviceType;
    else
        pOptimal->DeviceType = D3DDEVTYPE_HAL;
    pOptimal->Windowed = TRUE;
    if (pMatchOptions->eAdapterFormat)
        pOptimal->AdapterFormat = pSettings->AdapterFormat;
    else
        pOptimal->AdapterFormat = displayMode.Format;
    if (pMatchOptions->eVertexProcessing)
        pOptimal->VertexProcessing = pSettings->VertexProcessing;
    else
        pOptimal->VertexProcessing = D3DCREATE_HARDWARE_VERTEXPROCESSING;
    if (pMatchOptions->eResolution)
    {
        pOptimal->BackBufferWidth = pSettings->BackBufferWidth;
        pOptimal->BackBufferHeight = pSettings->BackBufferHeight;
    }
    else
    {
        pOptimal->BackBufferWidth = 0;
        pOptimal->BackBufferHeight = 0;
    }
    pOptimal->BackBufferFormat = D3DFMT_UNKNOWN;
    if (pMatchOptions->eBackBufferCount)
        pOptimal->BackBufferCount = pSettings->BackBufferCount;
    else
        pOptimal->BackBufferCount = 2;
    if (pMatchOptions->eMultiSample)
    {
        pOptimal->MultiSampleType = pSettings->MultiSampleType;
        pOptimal->MultiSampleQuality = pSettings->MultiSampleQuality;
    }
    else
    {
        pOptimal->MultiSampleType = D3DMULTISAMPLE_NONE;
        pOptimal->MultiSampleQuality = 0;
    }
    if (pMatchOptions->eSwapEffect)
        pOptimal->SwapEffect = pSettings->SwapEffect;
    else
        pOptimal->SwapEffect = D3DSWAPEFFECT_DISCARD;
    if (pMatchOptions->eDepthFormat || pMatchOptions->eStencilFormat)
        pOptimal->DepthStencilFormat = pSettings->DepthStencilFormat;
    else
        pOptimal->DepthStencilFormat = DXUTColorChannelBits(D3DFMT_UNKNOWN) < 8 ? D3DFMT_D16 : D3DFMT_D32;
    if (pMatchOptions->eFlags)
        pOptimal->Flags = pSettings->Flags;
    else
        pOptimal->Flags = D3DCREATE_FPU_PRESERVE;
    pOptimal->FullScreen_RefreshRateInHz = 0;
    if (pMatchOptions->ePresentInterval)
        pOptimal->PresentInterval = pSettings->PresentInterval;
    else
        pOptimal->PresentInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
}

// FUNCTION: CHESS 0x0103c6bb
bool __stdcall DXUTDoesDeviceComboMatchPreserveOptions(CD3DEnumDeviceSettingsCombo* pCombo,
                                                       DXUTDeviceSettings* pSettings, DXUTMatchOptions* pMatchOptions)
{
    if ((pMatchOptions->eAdapterOrdinal == 1 && pCombo->AdapterOrdinal != pSettings->AdapterOrdinal) ||
        (pMatchOptions->eDeviceType == 1 && pCombo->DeviceType != pSettings->DeviceType) ||
        (pMatchOptions->eAdapterFormat == 1 && pCombo->AdapterFormat != pSettings->AdapterFormat) ||
        (pMatchOptions->eVertexProcessing == 1 && (pSettings->VertexProcessing & D3DCREATE_HARDWARE_VERTEXPROCESSING) &&
         !(pCombo->m_pDeviceInfo->m_caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)))
        return false;

    if (pMatchOptions->eResolution == 1)
    {
        bool found = false;
        CD3DEnumAdapterInfo* adapterInfo = pCombo->m_pAdapterInfo;
        for (int i = 0; i < adapterInfo->m_displayModeList.GetSize(); ++i)
        {
            const D3DDISPLAYMODE& mode = adapterInfo->m_displayModeList.GetAt(i);
            if (mode.Format == pCombo->AdapterFormat &&
                static_cast<int>(mode.Width) == static_cast<int>(pSettings->BackBufferWidth) &&
                static_cast<int>(mode.Height) == static_cast<int>(pSettings->BackBufferHeight))
            {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }

    if (pMatchOptions->eMultiSample == 1)
    {
        bool found = false;
        for (int i = 0; i < pCombo->m_multiSampleTypeList.GetSize(); ++i)
        {
            if (pCombo->m_multiSampleTypeList.GetAt(i) == pSettings->MultiSampleType &&
                pCombo->m_multiSampleQualityList.GetAt(i) >= pSettings->MultiSampleQuality)
            {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }

    if (pMatchOptions->eDepthFormat == 1)
    {
        if (pMatchOptions->eStencilFormat == 1 && pSettings->DepthStencilFormat)
        {
            if (pCombo->m_depthStencilFormatList.IndexOf(pSettings->DepthStencilFormat) == -1)
                return false;
        }
        if (pSettings->DepthStencilFormat)
        {
            unsigned int depthBits = DXUTDepthBits(pSettings->DepthStencilFormat);
            bool found = false;
            for (int i = 0; i < pCombo->m_depthStencilFormatList.GetSize(); ++i)
            {
                if (DXUTDepthBits(pCombo->m_depthStencilFormatList.GetAt(i)) == depthBits)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                return false;
        }
    }

    if (pMatchOptions->eStencilFormat == 1 && pSettings->DepthStencilFormat)
    {
        unsigned int stencilBits = DXUTStencilBits(pSettings->DepthStencilFormat);
        bool found = false;
        for (int i = 0; i < pCombo->m_depthStencilFormatList.GetSize(); ++i)
        {
            if (DXUTStencilBits(pCombo->m_depthStencilFormatList.GetAt(i)) == stencilBits)
            {
                found = true;
                break;
            }
        }
        if (!found)
            return false;
    }

    return pMatchOptions->ePresentInterval != 1 ||
           pCombo->m_presentIntervalList.IndexOf(pSettings->PresentInterval) != -1;
}

// FUNCTION: CHESS 0x0103c88c
float __stdcall DXUTRankDeviceCombo(CD3DEnumDeviceSettingsCombo* pCombo, DXUTDeviceSettings* pSettings,
                                    D3DDISPLAYMODE* pDisplayMode)
{
    float rank = 0.0f;
    if (pCombo->AdapterOrdinal == pSettings->AdapterOrdinal)
        rank += 1000.0f;
    if (pCombo->DeviceType == pSettings->DeviceType)
        rank += 100.0f;
    if (pCombo->DeviceType == D3DDEVTYPE_HAL)
        rank += 200.0f;
    if (pCombo->DeviceType == D3DDEVTYPE_SW)
        rank += 100.0f;
    if (pCombo->Windowed == pSettings->Windowed)
        rank += 10.0f;
    if (pCombo->AdapterFormat == pSettings->AdapterFormat)
    {
        rank += 1.0f;
    }
    else
    {
        float score = 0.9f - static_cast<float>(abs(static_cast<int>(DXUTColorChannelBits(pCombo->AdapterFormat)) -
                                                    static_cast<int>(DXUTColorChannelBits(pSettings->AdapterFormat)))) *
                                 0.2f;
        if (score <= 0.0f)
            score = 0.0f;
        rank += score;
    }
    if (!pCombo->Windowed &&
        (DXUTColorChannelBits(pDisplayMode->Format) < 8 ? pCombo->AdapterFormat == D3DFMT_X8R8G8B8
                                                        : pCombo->AdapterFormat == pDisplayMode->Format))
        rank += 0.1f;
    if ((pSettings->VertexProcessing & (D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MIXED_VERTEXPROCESSING)) &&
        (pCombo->m_pDeviceInfo->m_caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT))
        rank += 1.0f;
    if (pCombo->m_pDeviceInfo->m_caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
        rank += 0.1f;

    bool foundMode = false;
    CD3DEnumAdapterInfo* adapterInfo = pCombo->m_pAdapterInfo;
    for (int i = 0; i < adapterInfo->m_displayModeList.GetSize(); ++i)
    {
        const D3DDISPLAYMODE& mode = adapterInfo->m_displayModeList.GetAt(i);
        if (mode.Format == pCombo->AdapterFormat && mode.RefreshRate == pSettings->FullScreen_RefreshRateInHz)
        {
            foundMode = true;
            break;
        }
    }
    if (foundMode)
        rank += 1.0f;
    if (pCombo->BackBufferFormat == pSettings->BackBufferFormat)
    {
        rank += 1.0f;
    }
    else
    {
        float score =
            0.9f - static_cast<float>(abs(static_cast<int>(DXUTColorChannelBits(pCombo->BackBufferFormat)) -
                                          static_cast<int>(DXUTColorChannelBits(pSettings->BackBufferFormat)))) *
                       0.2f;
        if (score <= 0.0f)
            score = 0.0f;
        rank += score;
    }
    if (pCombo->BackBufferFormat == pCombo->AdapterFormat)
        rank += 0.1f;

    bool foundMultiSample = false;
    for (int i = 0; i < pCombo->m_multiSampleTypeList.GetSize(); ++i)
    {
        if (pCombo->m_multiSampleTypeList.GetAt(i) == pSettings->MultiSampleType &&
            pCombo->m_multiSampleQualityList.GetAt(i) >= pSettings->MultiSampleQuality)
        {
            foundMultiSample = true;
            break;
        }
    }
    if (foundMultiSample)
        rank += 1.0f;
    if (pCombo->m_depthStencilFormatList.IndexOf(pSettings->DepthStencilFormat) != -1)
        rank += 1.0f;
    if (pCombo->m_presentIntervalList.IndexOf(pSettings->PresentInterval) != -1)
        rank += 1.0f;
    return rank;
}

// FUNCTION: CHESS 0x0103cbd6
void __stdcall DXUTBuildValidDeviceSettings(DXUTDeviceSettings* pSettings, CD3DEnumDeviceSettingsCombo* pCombo,
                                            DXUTDeviceSettings* pInputSettings, DXUTMatchOptions* pMatchOptions)
{
    IDirect3D9* d3d = DXUTGetD3DObject();
    D3DDISPLAYMODE displayMode;
    d3d->GetAdapterDisplayMode(pCombo->AdapterOrdinal, &displayMode);

    DWORD vertexProcessing;
    if (pMatchOptions->eVertexProcessing == 1)
    {
        vertexProcessing = pInputSettings->VertexProcessing;
    }
    else if (pMatchOptions->eVertexProcessing == 0)
    {
        vertexProcessing = (pCombo->m_pDeviceInfo->m_caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
                               ? D3DCREATE_HARDWARE_VERTEXPROCESSING
                               : D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    }
    else
    {
        DWORD caps = pCombo->m_pDeviceInfo->m_caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT;
        vertexProcessing = pInputSettings->VertexProcessing;
        if (!caps && (vertexProcessing & (D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MIXED_VERTEXPROCESSING)))
            vertexProcessing = (vertexProcessing & ~0xE0u) | D3DCREATE_SOFTWARE_VERTEXPROCESSING;
        if (!(vertexProcessing & 0xE0u))
        {
            if (caps)
                vertexProcessing |= D3DCREATE_HARDWARE_VERTEXPROCESSING;
            else
                vertexProcessing |= D3DCREATE_SOFTWARE_VERTEXPROCESSING;
        }
    }

    D3DDISPLAYMODE resolution;
    if (pMatchOptions->eResolution == 1)
    {
        resolution.Width = pInputSettings->BackBufferWidth;
        resolution.Height = pInputSettings->BackBufferHeight;
    }
    else
    {
        D3DDISPLAYMODE requested = {0, 0, 0, D3DFMT_UNKNOWN};
        if (pMatchOptions->eResolution == 2 && pInputSettings)
        {
            requested.Width = pInputSettings->BackBufferWidth;
            requested.Height = pInputSettings->BackBufferHeight;
        }
        else if (pCombo->Windowed)
        {
            requested.Width = 640;
            requested.Height = 480;
        }
        else
        {
            requested.Width = displayMode.Width;
            requested.Height = displayMode.Height;
        }
        DXUTFindValidResolution(pCombo, requested, &resolution);
    }

    UINT backBufferCount;
    if (pMatchOptions->eBackBufferCount == 1)
    {
        backBufferCount = pInputSettings->BackBufferCount;
    }
    else if (pMatchOptions->eBackBufferCount == 0)
    {
        backBufferCount = 2;
    }
    else
    {
        backBufferCount = pInputSettings->BackBufferCount;
        if (backBufferCount > 3)
            backBufferCount = 3;
        if (!backBufferCount)
            backBufferCount = 1;
    }

    D3DMULTISAMPLE_TYPE multiSampleType;
    DWORD multiSampleQuality;
    if (pInputSettings && pInputSettings->SwapEffect != D3DSWAPEFFECT_DISCARD)
    {
        multiSampleType = D3DMULTISAMPLE_NONE;
        multiSampleQuality = 0;
    }
    else if (pMatchOptions->eMultiSample == 1)
    {
        multiSampleType = pInputSettings->MultiSampleType;
        multiSampleQuality = pInputSettings->MultiSampleQuality;
    }
    else if (pMatchOptions->eMultiSample == 2)
    {
        multiSampleType = D3DMULTISAMPLE_NONE;
        multiSampleQuality = 0;
        int count = pCombo->m_multiSampleTypeList.GetSize();
        for (int i = 0; i < count; ++i)
        {
            D3DMULTISAMPLE_TYPE type = pCombo->m_multiSampleTypeList.GetAt(i);
            int bestDiff =
                pInputSettings
                    ? abs(static_cast<int>(multiSampleType) - static_cast<int>(pInputSettings->MultiSampleType))
                    : 0;
            int diff =
                pInputSettings ? abs(static_cast<int>(type) - static_cast<int>(pInputSettings->MultiSampleType)) : 0;
            if (diff < bestDiff)
            {
                multiSampleType = type;
                DWORD quality = pCombo->m_multiSampleQualityList.GetAt(i) - 1;
                if (pInputSettings && quality >= pInputSettings->MultiSampleQuality)
                    quality = pInputSettings->MultiSampleQuality;
                multiSampleQuality = quality;
            }
        }
    }
    else
    {
        multiSampleType = D3DMULTISAMPLE_NONE;
        multiSampleQuality = 0;
    }

    D3DSWAPEFFECT swapEffect;
    if (pMatchOptions->eSwapEffect == 1)
    {
        swapEffect = pInputSettings->SwapEffect;
    }
    else if (pMatchOptions->eSwapEffect == 0)
    {
        swapEffect = D3DSWAPEFFECT_DISCARD;
    }
    else
    {
        swapEffect = pInputSettings->SwapEffect;
        if (swapEffect != D3DSWAPEFFECT_DISCARD && swapEffect != D3DSWAPEFFECT_FLIP && swapEffect != D3DSWAPEFFECT_COPY)
            swapEffect = D3DSWAPEFFECT_DISCARD;
    }

    int depthCount = pCombo->m_depthStencilFormatList.GetSize();
    CGrowableArray<int> depthScores;
    for (int i = 0; i < depthCount; ++i)
        depthScores.Add(0);
    int adapterColorBits = static_cast<int>(DXUTColorChannelBits(pCombo->BackBufferFormat));
    unsigned int desiredDepthBits = 0;
    if (pInputSettings)
        desiredDepthBits = DXUTDepthBits(pInputSettings->DepthStencilFormat);
    for (int i = 0; i < depthCount; ++i)
    {
        unsigned int depthBits = DXUTDepthBits(pCombo->m_depthStencilFormatList.GetAt(i));
        int score;
        if (pMatchOptions->eDepthFormat == 1)
            score = depthBits == desiredDepthBits ? 0 : 10000;
        else if (pMatchOptions->eDepthFormat == 0)
            score = abs(static_cast<int>(depthBits) - adapterColorBits * 4);
        else
            score = abs(static_cast<int>(depthBits) - static_cast<int>(desiredDepthBits));
        depthScores.SetAt(i, score);
    }

    unsigned int desiredStencilBits = 0;
    if (pInputSettings)
        desiredStencilBits = DXUTStencilBits(pInputSettings->DepthStencilFormat);
    for (int i = 0; i < depthCount; ++i)
    {
        unsigned int stencilBits = DXUTStencilBits(pCombo->m_depthStencilFormatList.GetAt(i));
        int score = depthScores.GetAt(i);
        if (pMatchOptions->eStencilFormat == 1)
        {
            if (stencilBits != desiredStencilBits)
                score += 10000;
        }
        else if (pMatchOptions->eStencilFormat != 0)
        {
            score += abs(static_cast<int>(stencilBits) - static_cast<int>(desiredStencilBits));
        }
        depthScores.SetAt(i, score);
    }

    int bestDepthIndex = -1;
    int bestDepthScore = 100000;
    for (int i = 0; i < depthCount; ++i)
    {
        int score = depthScores.GetAt(i);
        if (score < bestDepthScore)
        {
            bestDepthScore = score;
            bestDepthIndex = i;
        }
    }
    D3DFORMAT depthStencilFormat = D3DFMT_UNKNOWN;
    BOOL hasDepthStencil = FALSE;
    if (bestDepthIndex >= 0)
    {
        depthStencilFormat = pCombo->m_depthStencilFormatList.GetAt(bestDepthIndex);
        hasDepthStencil = TRUE;
    }

    DWORD flags;
    if (pMatchOptions->eFlags == 1)
    {
        flags = pInputSettings->Flags;
    }
    else if (pMatchOptions->eFlags == 0)
    {
        flags = hasDepthStencil ? D3DCREATE_FPU_PRESERVE : 0;
    }
    else
    {
        flags = pInputSettings->Flags;
        if (hasDepthStencil)
            flags |= D3DCREATE_FPU_PRESERVE;
    }

    UINT presentInterval;
    if (pMatchOptions->ePresentInterval == 1)
    {
        presentInterval = pInputSettings->PresentInterval;
    }
    else if (pMatchOptions->ePresentInterval != 0 &&
             pCombo->m_presentIntervalList.IndexOf(pInputSettings->PresentInterval) != -1)
    {
        presentInterval = pInputSettings->PresentInterval;
    }
    else
    {
        presentInterval = pCombo->Windowed ? D3DPRESENT_INTERVAL_IMMEDIATE : 0;
    }

    memset(pSettings, 0, sizeof(*pSettings));
    pSettings->AdapterOrdinal = pCombo->AdapterOrdinal;
    pSettings->DeviceType = pCombo->DeviceType;
    pSettings->AdapterFormat = pCombo->AdapterFormat;
    pSettings->VertexProcessing = vertexProcessing;
    pSettings->BackBufferWidth = resolution.Width;
    pSettings->BackBufferHeight = resolution.Height;
    pSettings->BackBufferFormat = pCombo->BackBufferFormat;
    pSettings->BackBufferCount = backBufferCount;
    pSettings->MultiSampleType = multiSampleType;
    pSettings->MultiSampleQuality = multiSampleQuality;
    pSettings->SwapEffect = swapEffect;
    pSettings->hDeviceWindow = DXUTGetHWND();
    pSettings->Windowed = pCombo->Windowed;
    pSettings->DepthStencil = hasDepthStencil;
    pSettings->DepthStencilFormat = depthStencilFormat;
    pSettings->Flags = flags;
    pSettings->FullScreen_RefreshRateInHz = 0;
    pSettings->PresentInterval = presentInterval;
    depthScores.SetSize(0);
}

// FUNCTION: CHESS 0x0103d215
void __stdcall DXUTCheckIsPointingDeviceAbsolute()
{
    IDirectInput8* dinput = 0;
    IDirectInputDevice8* device = 0;
    bool absolute = false;
    HINSTANCE instance = GetDXUTState().GetHInstance();
    GetDXUTState().SetPointingDeviceIsAbsolute(false);
    if (DirectInput8Create(instance, DIRECTINPUT_VERSION, IID_IDirectInput8W, reinterpret_cast<void**>(&dinput), 0) !=
        S_OK)
        return;
    if (dinput->CreateDevice(GUID_SysMouse, &device, 0) != S_OK)
    {
        dinput->Release();
        return;
    }
    if (device->SetDataFormat(&c_dfDIMouse) != S_OK)
    {
        device->Release();
        dinput->Release();
        return;
    }
    if (device->SetCooperativeLevel(GetDXUTState().GetHWND(), DISCL_FOREGROUND | DISCL_NONEXCLUSIVE) != S_OK)
    {
        device->Release();
        dinput->Release();
        return;
    }
    DIPROPDWORD axisMode;
    memset(&axisMode, 0, sizeof(axisMode));
    axisMode.diph.dwSize = sizeof(DIPROPDWORD);
    axisMode.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    axisMode.diph.dwObj = 0;
    axisMode.diph.dwHow = DIPH_DEVICE;
    if (device->GetProperty(DIPROP_AXISMODE, &axisMode.diph) == S_OK && axisMode.dwData == DIPROPAXISMODE_ABS)
        absolute = true;
    device->Release();
    dinput->Release();
    GetDXUTState().SetPointingDeviceIsAbsolute(absolute);
}

// FUNCTION: CHESS 0x0103d38d
long __stdcall DXUTFindValidDeviceSettings(DXUTDeviceSettings* pOut, DXUTDeviceSettings* pIn,
                                           DXUTMatchOptions* pMatchOptions)
{
    if (!pOut)
        return E_INVALIDARG;
    CD3DEnumeration* enumeration = DXUTPrepareEnumerationObject(false);
    IDirect3D9* d3d = DXUTGetD3DObject();
    DXUTMatchOptions defaultOptions;
    if (!pMatchOptions)
    {
        memset(&defaultOptions, 0, sizeof(defaultOptions));
        pMatchOptions = &defaultOptions;
    }
    DXUTDeviceSettings optimalSettings;
    DXUTBuildOptimalDeviceSettings(&optimalSettings, pIn, pMatchOptions);
    float bestRank = -1.0f;
    CD3DEnumDeviceSettingsCombo* bestCombo = 0;
    CGrowableArray<CD3DEnumAdapterInfo*>* adapterList = enumeration->GetAdapterInfoList();
    for (int i = 0; i < adapterList->GetSize(); ++i)
    {
        CD3DEnumAdapterInfo* adapterInfo = adapterList->GetAt(i);
        D3DDISPLAYMODE displayMode;
        d3d->GetAdapterDisplayMode(adapterInfo->AdapterOrdinal, &displayMode);
        for (int j = 0; j < adapterInfo->m_deviceInfoList.GetSize(); ++j)
        {
            CD3DEnumDeviceInfo* deviceInfo = adapterInfo->m_deviceInfoList.GetAt(j);
            for (int k = 0; k < deviceInfo->m_deviceSettingsList.GetSize(); ++k)
            {
                CD3DEnumDeviceSettingsCombo* combo = deviceInfo->m_deviceSettingsList.GetAt(k);
                if (combo->Windowed && combo->AdapterFormat != displayMode.Format)
                    continue;
                if (!DXUTDoesDeviceComboMatchPreserveOptions(combo, pIn, pMatchOptions))
                    continue;
                float rank = DXUTRankDeviceCombo(combo, &optimalSettings, &displayMode);
                if (rank > bestRank)
                {
                    bestRank = rank;
                    bestCombo = combo;
                }
            }
        }
    }
    if (!bestCombo)
        return static_cast<long>(0x80040902u);
    DXUTBuildValidDeviceSettings(pOut, bestCombo, pIn, pMatchOptions);
    return 0;
}

// FUNCTION: CHESS 0x0103d507
void __stdcall DXUTUpdateDeviceSettingsWithOverrides(DXUTDeviceSettings* pSettings)
{
    if (GetDXUTState().GetOverrideAdapterOrdinal() != -1)
        pSettings->AdapterOrdinal = GetDXUTState().GetOverrideAdapterOrdinal();
    if (GetDXUTState().GetOverrideForceREF())
    {
        pSettings->DeviceType = D3DDEVTYPE_REF;
    }
    else if (GetDXUTState().GetOverrideForceHAL())
    {
        pSettings->DeviceType = D3DDEVTYPE_HAL;
    }
    if (GetDXUTState().GetOverrideWidth())
        pSettings->BackBufferWidth = GetDXUTState().GetOverrideWidth();
    if (GetDXUTState().GetOverrideHeight())
        pSettings->BackBufferHeight = GetDXUTState().GetOverrideHeight();
    if (GetDXUTState().GetOverrideForcePureHWVP())
    {
        pSettings->VertexProcessing = (pSettings->VertexProcessing & ~0x70u) | 0x50u;
    }
    else if (GetDXUTState().GetOverrideForceHWVP())
    {
        pSettings->VertexProcessing = (pSettings->VertexProcessing & ~0x70u) | 0x40u;
    }
    else if (GetDXUTState().GetOverrideForceSWVP())
    {
        pSettings->VertexProcessing = (pSettings->VertexProcessing & ~0x70u) | 0x20u;
    }
}

// FUNCTION: CHESS 0x0103d696
void __stdcall DXUTUpdateDeviceStats(D3DDEVTYPE deviceType, DWORD flags, D3DADAPTER_IDENTIFIER9* adapterIdentifier)
{
    wchar_t* stats = GetDXUTState().GetDeviceStats();
    switch (deviceType)
    {
    case D3DDEVTYPE_REF:
        wcscpy_s(stats, 256, L"REF");
        break;
    case D3DDEVTYPE_HAL:
        wcscpy_s(stats, 256, L"HAL");
        break;
    case D3DDEVTYPE_SW:
        wcscpy_s(stats, 256, L"SW");
        break;
    }
    if ((flags & D3DCREATE_HARDWARE_VERTEXPROCESSING) && (flags & D3DCREATE_PUREDEVICE))
    {
        if (deviceType == D3DDEVTYPE_HAL)
        {
            wcscat_s(stats, 256, L" (pure hw vp)");
        }
        wcscat_s(stats, 256, L" (simulated pure hw vp)");
        if (deviceType != D3DDEVTYPE_HAL)
            return;
    }
    else if (flags & D3DCREATE_HARDWARE_VERTEXPROCESSING)
    {
        if (deviceType == D3DDEVTYPE_HAL)
        {
            wcscat_s(stats, 256, L" (hw vp)");
        }
        wcscat_s(stats, 256, L" (simulated hw vp)");
        if (deviceType != D3DDEVTYPE_HAL)
            return;
    }
    else if (static_cast<signed char>(flags) < 0)
    {
        if (deviceType == D3DDEVTYPE_HAL)
        {
            wcscat_s(stats, 256, L" (mixed vp)");
        }
        wcscat_s(stats, 256, L" (simulated mixed vp)");
        if (deviceType != D3DDEVTYPE_HAL)
            return;
    }
    else if (flags & D3DCREATE_SOFTWARE_VERTEXPROCESSING)
    {
        wcscat_s(stats, 256, L" (sw vp)");
        if (deviceType != D3DDEVTYPE_HAL)
            return;
    }
    wcscat_s(stats, 256, L": ");
    DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
    CD3DEnumeration* enumeration = DXUTPrepareEnumerationObject(false);
    CD3DEnumDeviceSettingsCombo* combo =
        enumeration->GetDeviceSettingsCombo(settings->AdapterOrdinal, settings->DeviceType, settings->AdapterFormat,
                                            settings->BackBufferFormat, settings->Windowed);
    const wchar_t* adapterName;
    wchar_t wideName[512];
    if (combo)
    {
        adapterName = combo->m_pAdapterInfo->m_szAdapterName;
    }
    else
    {
        MultiByteToWideChar(0, 0, adapterIdentifier->Description, -1, wideName, 512);
        wideName[511] = 0;
        adapterName = wideName;
    }
    wcscat_s(stats, 256, adapterName);
}

// FUNCTION: CHESS 0x0103d801
void __stdcall DXUTUpdateFrameStats()
{
    double lastUpdate = GetDXUTState().GetLastStatsUpdateTime();
    unsigned long frames = GetDXUTState().GetLastStatsUpdateFrames();
    CDXUTTimer* timer = DXUTGetGlobalTimer();
    double absoluteTime = timer->GetAbsoluteTime();
    frames += 1;
    GetDXUTState().SetLastStatsUpdateFrames(frames);
    if (absoluteTime - lastUpdate > 1.0)
    {
        float fps = static_cast<float>(static_cast<double>(frames) / (absoluteTime - lastUpdate));
        GetDXUTState().SetFPS(fps);
        GetDXUTState().SetLastStatsUpdateTime(absoluteTime);
        GetDXUTState().SetLastStatsUpdateFrames(0);
        wchar_t* frameStats = GetDXUTState().GetFrameStats();
        const wchar_t* staticStats = GetDXUTState().GetStaticFrameStats();
        swprintf_s(frameStats, 256, staticStats, fps);
        frameStats[255] = 0;
    }
}

// FUNCTION: CHESS 0x0103d8e3
void __stdcall DXUTUpdateStaticFrameStats()
{
    DXUTDeviceSettings* settings = GetDXUTState().GetCurrentDeviceSettings();
    if (!settings)
        return;
    CD3DEnumeration* enumeration = DXUTPrepareEnumerationObject(false);
    if (!enumeration)
        return;
    CD3DEnumDeviceSettingsCombo* combo =
        enumeration->GetDeviceSettingsCombo(settings->AdapterOrdinal, settings->DeviceType, settings->AdapterFormat,
                                            settings->BackBufferFormat, settings->Windowed);
    if (!combo)
        return;
    wchar_t destination[100];
    if (combo->AdapterFormat == combo->BackBufferFormat)
    {
        wcscpy_s(destination, 100, DXUTD3DFormatToString(combo->AdapterFormat, false));
    }
    else
    {
        const wchar_t* adapter = DXUTD3DFormatToString(combo->AdapterFormat, false);
        const wchar_t* backBuffer = DXUTD3DFormatToString(combo->BackBufferFormat, false);
        swprintf_s(destination, 100, L"backbuf %s, adapter %s", backBuffer, adapter);
    }
    wchar_t buffer[100];
    if (settings->DepthStencil)
    {
        const wchar_t* depth = DXUTD3DFormatToString(settings->DepthStencilFormat, false);
        swprintf_s(buffer, 100, L" (%s)", depth);
    }
    else
    {
        buffer[0] = 0;
    }
    wchar_t multiSample[100];
    if (settings->MultiSampleType)
    {
        if (settings->MultiSampleType == 1)
            wcscpy_s(multiSample, 100, L" (Nonmaskable Multisample)");
        else
            swprintf_s(multiSample, 100, L" (%dx Multisample)", settings->MultiSampleType);
    }
    else
    {
        wcscpy_s(multiSample, 100, L"");
    }
    wchar_t* stats = GetDXUTState().GetStaticFrameStats();
    swprintf_s(stats, 256, L"%%.02f fps (%dx%d), %s%s%s", settings->BackBufferWidth, settings->BackBufferHeight,
               destination, buffer, multiSample);
}

// FUNCTION: CHESS 0x0103ddc7
void __stdcall DXUTAdjustRectToMonitor(int& left, int& top, int& width, int& height)
{
    RECT rc = {0, 0, 0, 0};
    if (!DXUTGetOverrideMediaCenter())
        AdjustWindowRect(&rc, 0xCC0000u, TRUE);
    RECT rcSrc = {left, top, left + width, top + height};
    int adjustedWidth = rc.right - rc.left;
    rcSrc.right += adjustedWidth;
    int adjustedHeight = rc.bottom - rc.top;
    height += adjustedHeight;
    width += adjustedWidth;
    rcSrc.bottom += adjustedHeight;
    HMONITOR monitor = MonitorFromRect(&rcSrc, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi;
    memset(&mi, 0, sizeof(mi));
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(monitor, &mi);
    RECT rcDst;
    UnionRect(&rcDst, &rcSrc, &mi.rcWork);
    if (!EqualRect(&rcDst, &mi.rcWork))
    {
        if (left < mi.rcWork.left)
            left = mi.rcWork.left;
        int maxLeft = mi.rcWork.right - width;
        if (left > maxLeft)
            left = maxLeft;
        if (top < mi.rcWork.top)
            top = mi.rcWork.top;
        int maxTop = mi.rcWork.bottom - height;
        if (top > maxTop)
            top = maxTop;
    }
    height += rc.top - rc.bottom;
    width += rc.left - rc.right;
}
