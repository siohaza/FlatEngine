#include "dxut_shared.h"
#include <d3dx9tex.h>
#include <fdi.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

namespace
{
bool ReadLooseFile(const wchar_t* path, FileMgrBuffer& buffer)
{
    if (!path || !path[0])
        return false;
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    DWORD size = GetFileSize(file, 0);
    if (size == INVALID_FILE_SIZE)
    {
        CloseHandle(file);
        return false;
    }
    void* data = operator new(size ? size : 1);
    if (!data)
    {
        CloseHandle(file);
        return false;
    }
    DWORD read = 0;
    BOOL ok = ReadFile(file, data, size, &read, 0);
    CloseHandle(file);
    if (!ok || read != size)
    {
        operator delete(data);
        return false;
    }
    buffer.m_pData = data;
    buffer.m_nSize = size;
    return true;
}

struct CabinetExtraction
{
    const unsigned char* input;
    unsigned int inputSize;
    unsigned int inputPosition;
    unsigned char* output;
    unsigned int outputSize;
    unsigned int outputCapacity;
    unsigned int outputPosition;
};

static CabinetExtraction* g_cabinetExtraction;

void* DIAMONDAPI CabinetAlloc(ULONG size)
{
    return malloc(size ? size : 1);
}

void DIAMONDAPI CabinetFree(void* memory)
{
    free(memory);
}

INT_PTR DIAMONDAPI CabinetOpen(char*, int oflag, int)
{
    if (oflag & (_O_WRONLY | _O_RDWR | _O_CREAT))
        return 2;
    return 1;
}

UINT DIAMONDAPI CabinetRead(INT_PTR, void* data, UINT count)
{
    CabinetExtraction* context = g_cabinetExtraction;
    if (!context || !data)
        return 0;
    unsigned int available = context->inputSize - context->inputPosition;
    if (count > available)
        count = available;
    memcpy(data, context->input + context->inputPosition, count);
    context->inputPosition += count;
    return count;
}

UINT DIAMONDAPI CabinetWrite(INT_PTR, void* data, UINT count)
{
    CabinetExtraction* context = g_cabinetExtraction;
    if (!context || !data)
        return 0;
    unsigned int needed = context->outputPosition + count;
    if (needed > context->outputCapacity)
    {
        unsigned int capacity = context->outputCapacity ? context->outputCapacity : 4096;
        while (capacity < needed)
            capacity *= 2;
        unsigned char* grown = static_cast<unsigned char*>(realloc(context->output, capacity));
        if (!grown)
            return 0;
        context->output = grown;
        context->outputCapacity = capacity;
    }
    memcpy(context->output + context->outputPosition, data, count);
    context->outputPosition += count;
    if (context->outputPosition > context->outputSize)
        context->outputSize = context->outputPosition;
    return count;
}

long DIAMONDAPI CabinetSeek(INT_PTR handle, long distance, int origin)
{
    CabinetExtraction* context = g_cabinetExtraction;
    if (!context)
        return -1;
    long base = origin == 0
                    ? 0
                    : (origin == 1 ? static_cast<long>(context->inputPosition) : static_cast<long>(context->inputSize));
    long position = base + distance;
    if (position < 0 || static_cast<unsigned long>(position) > context->inputSize)
        return -1;
    if (handle == 1)
        context->inputPosition = static_cast<unsigned int>(position);
    return position;
}

int DIAMONDAPI CabinetClose(INT_PTR)
{
    return 0;
}

INT_PTR DIAMONDAPI CabinetNotify(FDINOTIFICATIONTYPE notification, PFDINOTIFICATION info)
{
    (void)info;
    CabinetExtraction* context = g_cabinetExtraction;
    if (!context)
        return 0;
    switch (notification)
    {
    case fdintCABINET_INFO:
        return 0;
    case fdintPARTIAL_FILE:
        return 0;
    case fdintCOPY_FILE:
        context->outputPosition = 0;
        context->outputSize = 0;
        return 2;
    case fdintCLOSE_FILE_INFO:
        return TRUE;
    case fdintNEXT_CABINET:
        return -1;
    default:
        return 0;
    }
}

bool ExtractCabinet(const void* data, unsigned int size, FileMgrBuffer& buffer)
{
    CabinetExtraction context = {};
    context.input = static_cast<const unsigned char*>(data);
    context.inputSize = size;
    g_cabinetExtraction = &context;
    HFDI cabinet = FDICreate(CabinetAlloc, CabinetFree, CabinetOpen, CabinetRead, CabinetWrite, CabinetClose,
                             CabinetSeek, cpu80386, 0);
    bool extracted = false;
    if (cabinet)
    {
        static char cabinetName[] = "resource.cab";
        static char cabinetPath[] = "";
        extracted = FDICopy(cabinet, cabinetName, cabinetPath, 0, CabinetNotify, 0, 0) != FALSE;
        FDIDestroy(cabinet);
    }
    g_cabinetExtraction = 0;
    if (!extracted || !context.output || !context.outputSize)
    {
        free(context.output);
        return false;
    }
    void* result = operator new(context.outputSize);
    if (!result)
    {
        free(context.output);
        return false;
    }
    memcpy(result, context.output, context.outputSize);
    free(context.output);
    buffer.m_pData = result;
    buffer.m_nSize = context.outputSize;
    return true;
}
}

DllFileMgr::DllFileMgr(bool fallbackToLooseFiles) : m_module(0), m_fallbackToLooseFiles(fallbackToLooseFiles)
{
    m_extraPath[0] = 0;
    Singleton<DllFileMgr>::s_Singleton = this;
}

DllFileMgr::~DllFileMgr()
{
    Close();
    Singleton<DllFileMgr>::s_Singleton = 0;
}

bool DllFileMgr::Open(const Str& dllName, bool fallbackToLooseFiles, const wchar_t* extraPath)
{
    Close();
    m_fallbackToLooseFiles = m_fallbackToLooseFiles || fallbackToLooseFiles;
    if (extraPath && extraPath[0])
    {
        wcsncpy_s(m_extraPath, 260, extraPath, _TRUNCATE);
    }
    else
    {
        m_extraPath[0] = 0;
    }
    if (dllName.text && dllName.text[0])
    {
        wchar_t path[520];
        if (m_extraPath[0])
            swprintf_s(path, 520, L"%s\\%s", m_extraPath, dllName.text);
        else
            wcsncpy_s(path, 520, dllName.text, _TRUNCATE);
        m_module = LoadLibraryExW(path, 0, LOAD_LIBRARY_AS_DATAFILE);
        if (!m_module && !m_extraPath[0])
        {

            wchar_t modulePath[520];
            if (GetModuleFileNameW(0, modulePath, 520))
            {
                wchar_t* slash = wcsrchr(modulePath, L'\\');
                if (slash)
                {
                    *slash = 0;
                    swprintf_s(path, 520, L"%s\\%s", modulePath, dllName.text);
                    m_module = LoadLibraryExW(path, 0, LOAD_LIBRARY_AS_DATAFILE);
                }
            }
        }
    }
    return m_module != 0 || m_fallbackToLooseFiles;
}

bool DllFileMgr::IsOpen() const
{
    return m_module != 0 || m_fallbackToLooseFiles;
}

void DllFileMgr::Close()
{
    if (m_module)
    {
        FreeLibrary(m_module);
        m_module = 0;
    }
}

void DllFileMgr::DisableCache() {}

void DllFileMgr::StartPreloadingResources() {}

bool DllFileMgr::IsPreloadFinished(int wait)
{
    (void)wait;
    return true;
}

void DllFileMgr::KillPreload() {}

bool DllFileMgr::GetResourceBuffer(const Str& name, FileMgrBuffer& buffer)
{
    buffer.m_pData = 0;
    buffer.m_nSize = 0;
    if (!name.text || !name.text[0])
        return false;
    if (m_module)
    {
        wchar_t resourceName[512];
        wcsncpy_s(resourceName, 512, name.text, _TRUNCATE);
        for (wchar_t* p = resourceName; *p; ++p)
        {
            if (*p == L'/')
                *p = L'\\';
            else
                *p = static_cast<wchar_t>(towupper(*p));
        }
        HRSRC resource = FindResourceW(m_module, resourceName, L"DATA");
        if (resource)
        {
            DWORD size = SizeofResource(m_module, resource);
            HGLOBAL handle = LoadResource(m_module, resource);
            const void* data = handle ? LockResource(handle) : 0;
            if (data && size)
            {
                void* copy = operator new(size);
                if (!copy)
                    return false;
                memcpy(copy, data, size);
                buffer.m_pData = copy;
                buffer.m_nSize = size;
                return true;
            }
        }
        wchar_t cabinetName[520];
        if (swprintf_s(cabinetName, 520, L"%s.CAB", resourceName) >= 0)
        {
            resource = FindResourceW(m_module, cabinetName, L"DATA");
            if (resource)
            {
                DWORD size = SizeofResource(m_module, resource);
                HGLOBAL handle = LoadResource(m_module, resource);
                const void* data = handle ? LockResource(handle) : 0;
                if (data && size && ExtractCabinet(data, size, buffer))
                    return true;
            }
        }
    }
    if (m_fallbackToLooseFiles)
    {
        wchar_t path[520];
        if (m_extraPath[0])
            swprintf_s(path, 520, L"%s\\%s", m_extraPath, name.text);
        else
            wcsncpy_s(path, 520, name.text, _TRUNCATE);
        for (wchar_t* p = path; *p; ++p)
            if (*p == L'/')
                *p = L'\\';
        if (ReadLooseFile(path, buffer))
            return true;
    }
    return false;
}

long __stdcall TextureLoader::CreateTextureFromFileInMemory(IDirect3DDevice9* device, const void* data,
                                                            unsigned int size, IDirect3DTexture9** texture,
                                                            unsigned int* width, unsigned int* height)
{
    if (!device || !data || !texture)
        return E_INVALIDARG;
    *texture = 0;
    HRESULT result = D3DXCreateTextureFromFileInMemory(device, data, size, texture);
    if (SUCCEEDED(result) && *texture)
    {
        D3DSURFACE_DESC desc;
        if (SUCCEEDED((*texture)->GetLevelDesc(0, &desc)))
        {
            if (width)
                *width = desc.Width;
            if (height)
                *height = desc.Height;
        }
    }
    return result;
}

long __stdcall TextureLoader::CreateCubeTextureFromFileInMemory(IDirect3DDevice9* device, const void* data,
                                                                unsigned int size, IDirect3DCubeTexture9** texture,
                                                                unsigned int* width)
{
    if (!device || !data || !texture)
        return E_INVALIDARG;
    *texture = 0;
    HRESULT result = D3DXCreateCubeTextureFromFileInMemory(device, data, size, texture);
    if (SUCCEEDED(result) && *texture && width)
    {
        D3DSURFACE_DESC desc;
        if (SUCCEEDED((*texture)->GetLevelDesc(0, &desc)))
            *width = desc.Width;
    }
    return result;
}

#include "dxut.h"
DXUTDeviceSettings g_DeviceSettings;

// FUNCTION: CHESS 0x01040afb
long __stdcall DXUTCreateDeviceFromSettings(DXUTDeviceSettings* settings, bool preserveWindow, bool clipWindow)
{
    (void)settings;
    (void)preserveWindow;
    (void)clipWindow;
    return 0;
}

// FUNCTION: CHESS 0x01047431
const wchar_t* __stdcall DXUTD3DFormatToString(D3DFORMAT format, bool bWithPrefix)
{
    (void)format;
    (void)bWithPrefix;
    return L"";
}
