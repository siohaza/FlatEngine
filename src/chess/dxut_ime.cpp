#include "dxut_ime.h"
#include <winver.h>
HWND__* __stdcall DXUTGetHWND();

static HIMC __stdcall ImeGetContext(HWND hwnd)
{
    return ImmGetContext(hwnd);
}
static int __stdcall ImeReleaseContext(HWND hwnd, HIMC imc)
{
    return ImmReleaseContext(hwnd, imc);
}
static int __stdcall ImeGetIMEFileNameA(HKL hkl, char* name, unsigned int size)
{
    return static_cast<int>(ImmGetIMEFileNameA(hkl, name, size));
}
static int __stdcall ImeIsIME(HKL hkl)
{
    return ImmIsIME(hkl);
}
static int __stdcall ImeGetOpenStatus(HIMC imc)
{
    return ImmGetOpenStatus(imc);
}
static int __stdcall ImeGetConversionStatus(HIMC imc, unsigned long* conversion, unsigned long* sentence)
{
    return ImmGetConversionStatus(imc, conversion, sentence);
}
static unsigned long __stdcall ImeGetFileVersionInfoSizeA(char* file, unsigned long* handle)
{
    return GetFileVersionInfoSizeA(file, handle);
}
static int __stdcall ImeGetFileVersionInfoA(char* file, unsigned long handle, unsigned long length, void* data)
{
    return GetFileVersionInfoA(file, handle, length, data);
}
static int __stdcall ImeVerQueryValueA(void* block, char* subBlock, void** buffer, unsigned int* length)
{
    return VerQueryValueA(block, subBlock, buffer, length);
}

HIMC(__stdcall* CDXUTIMEEditBox::_ImmGetContext)(HWND) = ImeGetContext;
int(__stdcall* CDXUTIMEEditBox::_ImmReleaseContext)(HWND, HIMC) = ImeReleaseContext;
int(__stdcall* CDXUTIMEEditBox::_ImmGetIMEFileNameA)(HKL, char*, unsigned int) = ImeGetIMEFileNameA;
int(__stdcall* CDXUTIMEEditBox::_ImmIsIME)(HKL) = ImeIsIME;
int(__stdcall* CDXUTIMEEditBox::_ImmGetOpenStatus)(HIMC) = ImeGetOpenStatus;
int(__stdcall* CDXUTIMEEditBox::_ImmGetConversionStatus)(HIMC, unsigned long*, unsigned long*) = ImeGetConversionStatus;
unsigned long(__stdcall* CDXUTIMEEditBox::_GetFileVersionInfoSizeA)(char*, unsigned long*) = ImeGetFileVersionInfoSizeA;
int(__stdcall* CDXUTIMEEditBox::_GetFileVersionInfoA)(char*, unsigned long, unsigned long,
                                                      void*) = ImeGetFileVersionInfoA;
int(__stdcall* CDXUTIMEEditBox::_VerQueryValueA)(void*, char*, void**, unsigned int*) = ImeVerQueryValueA;
unsigned int(__stdcall* CDXUTIMEEditBox::_GetReadingString)(HIMC, unsigned int, unsigned short*, int*, int*,
                                                            unsigned int*);
int(__stdcall* CDXUTIMEEditBox::_ShowReadingWindow)(HIMC, int);
HIMC CDXUTIMEEditBox::s_hImcDef;
HKL CDXUTIMEEditBox::s_hklCurrent;
HMODULE CDXUTIMEEditBox::s_hDllIme;
CUniBuffer CDXUTIMEEditBox::s_CompString;
int CDXUTIMEEditBox::s_nCompCaret;
unsigned char CDXUTIMEEditBox::s_abCompStringAttr[256];
WCHAR* CDXUTIMEEditBox::s_wszCurrIndicator;
WCHAR CDXUTIMEEditBox::s_aszIndicator[5][3] = {
    {L'E', L'N', 0}, {L'C', L'N', 0}, {L'J', L'P', 0}, {L'K', L'R', 0}, {L'T', L'W', 0}};
bool CDXUTIMEEditBox::s_bVerticalCand;
bool CDXUTIMEEditBox::s_bChineseIME;
CDXUTIMEEditBox::IMESTATE CDXUTIMEEditBox::s_ImeState;
CGrowableArray<CDXUTIMEEditBox::CInputLocale> CDXUTIMEEditBox::s_Locale;
static unsigned int s_imeId[2];
static unsigned int s_imeVersion;
static HKL s_imeIdHkl;
static HKL s_lastInputLocale;

CUniBuffer::CUniBuffer()
{
    Initialize();
    m_nBufferSize = 0;
    m_pwszBuffer = 0;
    m_bDirty = true;
    m_ssa = 0;
    m_nTextLength = 0;
}

HMODULE CUniBuffer::s_hDll;
long(__stdcall* CUniBuffer::_ScriptApplyDigitSubstitution)(const SCRIPT_DIGITSUBSTITUTE*, SCRIPT_CONTROL*,
                                                           SCRIPT_STATE*);
long(__stdcall* CUniBuffer::_ScriptStringAnalyse)(HDC, const void*, int, int, int, unsigned long, int, SCRIPT_CONTROL*,
                                                  SCRIPT_STATE*, const int*, SCRIPT_TABDEF*, const unsigned char*,
                                                  void**);
long(__stdcall* CUniBuffer::_ScriptStringCPtoX)(void*, int, int, int*);
long(__stdcall* CUniBuffer::_ScriptStringXtoCP)(void*, int, int*, int*);
long(__stdcall* CUniBuffer::_ScriptStringFree)(void**);
const SCRIPT_LOGATTR*(__stdcall* CUniBuffer::_ScriptString_pLogAttr)(void*);
const int*(__stdcall* CUniBuffer::_ScriptString_pcOutChars)(void*);

// FUNCTION: CHESS 0x01042304
long __stdcall CDXUTIMEEditBox::StaticOnCreateDevice()
{
    HWND hwnd = DXUTGetHWND();
    HIMC context = _ImmGetContext(hwnd);
    s_hImcDef = context;
    HWND hwnd2 = DXUTGetHWND();
    _ImmReleaseContext(hwnd2, context);
    return 0;
}

// FUNCTION: CHESS 0x01042325
void __stdcall CDXUTIMEEditBox::SetupImeApi()
{
    _GetReadingString = 0;
    _ShowReadingWindow = 0;
    char fileName[264];
    if (_ImmGetIMEFileNameA(s_hklCurrent, fileName, 0x104))
    {
        if (s_hDllIme)
            FreeLibrary(s_hDllIme);
        s_hDllIme = LoadLibraryA(fileName);
        if (s_hDllIme)
        {
            _GetReadingString = reinterpret_cast<unsigned int(__stdcall*)(HIMC, unsigned int, unsigned short*, int*,
                                                                          int*, unsigned int*)>(
                GetProcAddress(s_hDllIme, "GetReadingString"));
            _ShowReadingWindow =
                reinterpret_cast<int(__stdcall*)(HIMC, int)>(GetProcAddress(s_hDllIme, "ShowReadingWindow"));
        }
    }
}

// FUNCTION: CHESS 0x010423bd
void __stdcall CUniBuffer::Initialize()
{
    wchar_t buffer[262];
    if (!s_hDll)
    {
        if (GetSystemDirectoryW(buffer, 0x105))
        {
            buffer[260] = 0;
            int len = lstrlenW(buffer);
            if (len + lstrlenW(L"\\usp10.dll") <= 260)
            {
                wcscat_s(buffer, 0x104, L"\\usp10.dll");
                HMODULE library = LoadLibraryW(buffer);
                s_hDll = library;
                if (library)
                {
                    long(__stdcall * applyDigit)(const SCRIPT_DIGITSUBSTITUTE*, SCRIPT_CONTROL*, SCRIPT_STATE*);
                    applyDigit = reinterpret_cast<long(__stdcall*)(const SCRIPT_DIGITSUBSTITUTE*, SCRIPT_CONTROL*,
                                                                   SCRIPT_STATE*)>(
                        GetProcAddress(library, "ScriptApplyDigitSubstitution"));
                    if (applyDigit)
                        _ScriptApplyDigitSubstitution = applyDigit;
                    long(__stdcall * analyse)(HDC, const void*, int, int, int, unsigned long, int, SCRIPT_CONTROL*,
                                              SCRIPT_STATE*, const int*, SCRIPT_TABDEF*, const unsigned char*, void**);
                    analyse = reinterpret_cast<long(__stdcall*)(
                        HDC, const void*, int, int, int, unsigned long, int, SCRIPT_CONTROL*, SCRIPT_STATE*, const int*,
                        SCRIPT_TABDEF*, const unsigned char*, void**)>(GetProcAddress(s_hDll, "ScriptStringAnalyse"));
                    if (analyse)
                        _ScriptStringAnalyse = analyse;
                    long(__stdcall * cpToX)(void*, int, int, int*);
                    cpToX = reinterpret_cast<long(__stdcall*)(void*, int, int, int*)>(
                        GetProcAddress(s_hDll, "ScriptStringCPtoX"));
                    if (cpToX)
                        _ScriptStringCPtoX = cpToX;
                    long(__stdcall * xToCP)(void*, int, int*, int*);
                    xToCP = reinterpret_cast<long(__stdcall*)(void*, int, int*, int*)>(
                        GetProcAddress(s_hDll, "ScriptStringXtoCP"));
                    if (xToCP)
                        _ScriptStringXtoCP = xToCP;
                    long(__stdcall * freeFn)(void**);
                    freeFn = reinterpret_cast<long(__stdcall*)(void**)>(GetProcAddress(s_hDll, "ScriptStringFree"));
                    if (freeFn)
                        _ScriptStringFree = freeFn;
                    const SCRIPT_LOGATTR*(__stdcall * pLogAttr)(void*);
                    pLogAttr = reinterpret_cast<const SCRIPT_LOGATTR*(__stdcall*)(void*)>(
                        GetProcAddress(s_hDll, "ScriptString_pLogAttr"));
                    if (pLogAttr)
                        _ScriptString_pLogAttr = pLogAttr;
                    const int*(__stdcall * pcOutChars)(void*);
                    pcOutChars = reinterpret_cast<const int*(__stdcall*)(void*)>(
                        GetProcAddress(s_hDll, "ScriptString_pcOutChars"));
                    if (pcOutChars)
                        _ScriptString_pcOutChars = pcOutChars;
                }
            }
        }
    }
}

// FUNCTION: CHESS 0x01042500
bool CUniBuffer::SetBufferSize(int bufferSize)
{
    int oldSize = m_nBufferSize;
    if (oldSize == 0xFFFF)
        return false;
    int newSize;
    if (bufferSize == -1 || bufferSize < 2 * oldSize)
        newSize = oldSize ? 2 * oldSize : 256;
    else
        newSize = 2 * bufferSize;
    if (newSize > 0xFFFF)
        newSize = 0xFFFF;
    wchar_t* newBuffer = static_cast<wchar_t*>(operator new[](2 * newSize));
    if (!newBuffer)
        return false;
    if (m_pwszBuffer)
    {
        memcpy(newBuffer, m_pwszBuffer, 2 * m_nBufferSize);
        operator delete(m_pwszBuffer);
        m_pwszBuffer = 0;
    }
    else
    {
        memset(newBuffer, 0, 2 * newSize);
    }
    m_pwszBuffer = newBuffer;
    m_nBufferSize = newSize;
    return true;
}

// FUNCTION: CHESS 0x010425a3
CUniBuffer::CUniBuffer(int bufferSize)
{
    Initialize();
    m_nBufferSize = 0;
    m_pwszBuffer = 0;
    m_bDirty = true;
    m_ssa = 0;
    m_nTextLength = 0;
    if (bufferSize > 0)
        SetBufferSize(bufferSize);
}

// FUNCTION: CHESS 0x010425d7
CUniBuffer::~CUniBuffer()
{
    operator delete(m_pwszBuffer);
    m_pwszBuffer = 0;
    if (m_ssa)
        _ScriptStringFree(static_cast<void**>(&m_ssa));
}

// FUNCTION: CHESS 0x0104275b
long __stdcall CUniBuffer::Dummy_ScriptStringAnalyse(HDC, const void*, int, int, int, unsigned long, int,
                                                     SCRIPT_CONTROL*, SCRIPT_STATE*, const int*, SCRIPT_TABDEF*,
                                                     const unsigned char*, void**)
{
    return E_NOTIMPL;
}

// FUNCTION: CHESS 0x01042763
long __stdcall CUniBuffer::Dummy_ScriptStringCPtoX(void*, int, int, int*)
{
    return E_NOTIMPL;
}

long __stdcall CUniBuffer::Dummy_ScriptStringXtoCP(void*, int, int*, int*)
{
    return E_NOTIMPL;
}

long __stdcall CUniBuffer::Dummy_ScriptApplyDigitSubstitution(const SCRIPT_DIGITSUBSTITUTE*, SCRIPT_CONTROL*,
                                                              SCRIPT_STATE*)
{
    return E_NOTIMPL;
}

long __stdcall CUniBuffer::Dummy_ScriptStringFree(void**)
{
    return E_NOTIMPL;
}

const SCRIPT_LOGATTR* __stdcall CUniBuffer::Dummy_ScriptString_pLogAttr(void*)
{
    return 0;
}

const int* __stdcall CUniBuffer::Dummy_ScriptString_pcOutChars(void*)
{
    return 0;
}

// FUNCTION: CHESS 0x01042770
int __stdcall CDXUTIMEEditBox::Dummy_ImmGetCompositionStringW(HIMC, unsigned long, void*, unsigned long)
{
    return -2;
}

// FUNCTION: CHESS 0x01042776
int __stdcall CDXUTIMEEditBox::Dummy_ImmGetConversionStatus(HIMC, unsigned long*, unsigned long*)
{
    return 0;
}

// FUNCTION: CHESS 0x0104277b
unsigned int __stdcall CDXUTIMEEditBox::Dummy_GetReadingString(HIMC, unsigned int, unsigned short*, int*, int*,
                                                               unsigned int*)
{
    return 0;
}

// FUNCTION: CHESS 0x01042780
int __stdcall CDXUTIMEEditBox::Dummy_GetFileVersionInfoA(char*, unsigned long, unsigned long, void*)
{
    return 0;
}

// FUNCTION: CHESS 0x0104311a
CDXUTIMEEditBox::CCandList::CCandList() : m_buffer(1) {}

// FUNCTION: CHESS 0x01043130
long __stdcall CDXUTIMEEditBox::GetImeId(unsigned int index)
{
    if (index >= 2)
        return 0;
    if (s_imeIdHkl == s_hklCurrent)
        return s_imeId[index];
    s_imeIdHkl = s_hklCurrent;
    char fileName[1024];
    UINT_PTR layout = reinterpret_cast<UINT_PTR>(s_hklCurrent);
    if ((layout != 0xe0080404 && layout != 0xe0090404 && layout != 0xe00e0804) ||
        !_ImmGetIMEFileNameA(s_hklCurrent, fileName, 0x3FF))
    {
        s_imeVersion = 0;
        s_imeId[0] = 0;
        return s_imeId[index];
    }
    if (!_GetReadingString)
    {
        if (CompareStringA(0x409, NORM_IGNORECASE, fileName, -1, "TINTLGNT.IME", -1) != CSTR_EQUAL &&
            CompareStringA(0x409, NORM_IGNORECASE, fileName, -1, "CINTLGNT.IME", -1) != CSTR_EQUAL &&
            CompareStringA(0x409, NORM_IGNORECASE, fileName, -1, "MSTCIPHA.IME", -1) != CSTR_EQUAL &&
            CompareStringA(0x409, NORM_IGNORECASE, fileName, -1, "PINTLGNT.IME", -1) != CSTR_EQUAL &&
            CompareStringA(0x409, NORM_IGNORECASE, fileName, -1, "MSSCIPYA.IME", -1) != CSTR_EQUAL)
        {
            s_imeVersion = 0;
            s_imeId[0] = 0;
            return s_imeId[index];
        }
    }
    unsigned long handle = 0;
    unsigned long size = _GetFileVersionInfoSizeA(fileName, &handle);
    if (size)
    {
        void* buffer = HeapAlloc(GetProcessHeap(), 0, size);
        if (buffer)
        {
            void* value = 0;
            unsigned int valueLen = 0;
            char versionRoot[] = "\\";
            if (_GetFileVersionInfoA(fileName, handle, size, buffer) &&
                _VerQueryValueA(buffer, versionRoot, &value, &valueLen))
            {
                VS_FIXEDFILEINFO* versionInfo = static_cast<VS_FIXEDFILEINFO*>(value);
                DWORD ms = versionInfo->dwFileVersionMS;
                unsigned int version = (((ms & 0xFFFF0000) | ((ms & 0xFF) << 8)) << 8);
                unsigned short language = static_cast<unsigned short>(reinterpret_cast<size_t>(s_hklCurrent));
                bool match =
                    _GetReadingString != 0 ||
                    (language == 0x404 && (version == 0x04020000 || version == 0x04030000 || version == 0x04040000 ||
                                           version == 0x05000000 || version == 0x05010000 || version == 0x05020000 ||
                                           version == 0x06000000)) ||
                    (language == 0x804 && (version == 0x04010000 || version == 0x04020000 || version == 0x05030000));
                if (match)
                {
                    s_imeId[0] = version | language;
                    s_imeVersion = versionInfo->dwFileVersionLS;
                }
            }
            HeapFree(GetProcessHeap(), 0, buffer);
        }
    }
    return s_imeId[index];
}

// FUNCTION: CHESS 0x01043392
void __stdcall CDXUTIMEEditBox::CheckInputLocale()
{
    HKL keyboardLayout = GetKeyboardLayout(0);
    s_hklCurrent = keyboardLayout;
    if (s_lastInputLocale == keyboardLayout)
        return;
    s_lastInputLocale = keyboardLayout;
    unsigned short lang = static_cast<unsigned short>(reinterpret_cast<size_t>(keyboardLayout)) & 0x3FF;
    if (lang == 4)
    {
        s_bVerticalCand = true;
        unsigned int primary = static_cast<unsigned short>(reinterpret_cast<size_t>(keyboardLayout)) >> 10;
        if (primary == 1)
        {
            s_wszCurrIndicator = s_aszIndicator[2];
        }
        else if (primary == 2)
        {
            s_wszCurrIndicator = s_aszIndicator[1];
            s_bVerticalCand = GetImeId(0) == 0;
        }
        else
        {
            s_wszCurrIndicator = s_aszIndicator[0];
        }
        if (s_wszCurrIndicator != s_aszIndicator[0])
            return;
    }
    else if (lang == 0x11)
    {
        s_wszCurrIndicator = s_aszIndicator[4];
        s_bVerticalCand = true;
        return;
    }
    else if (lang == 0x12)
    {
        s_wszCurrIndicator = s_aszIndicator[3];
        s_bVerticalCand = false;
        return;
    }
    else
    {
        s_wszCurrIndicator = s_aszIndicator[0];
    }
    WCHAR localeData[6];
    GetLocaleInfoW(static_cast<unsigned short>(reinterpret_cast<size_t>(keyboardLayout)), 3, localeData, 5);
    s_wszCurrIndicator[0] = localeData[0];
    s_wszCurrIndicator[1] = static_cast<WCHAR>(towlower(localeData[1]));
}

// FUNCTION: CHESS 0x01043495
void __stdcall CDXUTIMEEditBox::CheckToggleState()
{
    CheckInputLocale();
    bool isIme = _ImmIsIME(s_hklCurrent) != 0;
    if ((static_cast<unsigned short>(reinterpret_cast<size_t>(s_hklCurrent)) & 0x3FF) != 4 || !isIme)
    {
        s_bChineseIME = false;
    }
    else
    {
        s_bChineseIME = true;
    }
    HIMC context = _ImmGetContext(DXUTGetHWND());
    if (context)
    {
        if (s_bChineseIME)
        {
            unsigned long conversion = 0;
            unsigned long sentence = 0;
            _ImmGetConversionStatus(context, &conversion, &sentence);
            s_ImeState = static_cast<IMESTATE>((conversion & 1) == 0 ? 2 : 1);
        }
        else
        {
            s_ImeState = static_cast<IMESTATE>(isIme && _ImmGetOpenStatus(context));
        }
        _ImmReleaseContext(DXUTGetHWND(), context);
    }
    else
    {
        s_ImeState = IME_DISABLED;
    }
}

// FUNCTION: CHESS 0x0104354d
void __stdcall CUniBuffer::Uninitialize()
{
    if (s_hDll)
    {
        _ScriptApplyDigitSubstitution = Dummy_ScriptApplyDigitSubstitution;
        _ScriptStringAnalyse = Dummy_ScriptStringAnalyse;
        _ScriptStringCPtoX = Dummy_ScriptStringCPtoX;
        _ScriptStringXtoCP = Dummy_ScriptStringXtoCP;
        _ScriptStringFree = Dummy_ScriptStringFree;
        _ScriptString_pLogAttr = Dummy_ScriptString_pLogAttr;
        _ScriptString_pcOutChars = Dummy_ScriptString_pcOutChars;
        FreeLibrary(s_hDll);
        s_hDll = 0;
    }
}

// FUNCTION: CHESS 0x010435ab
bool CUniBuffer::SetText(const wchar_t* text)
{
    int length = wcslen(text) + 1;
    if (length >= 0xFFFF)
        return false;
    while (m_nBufferSize < length && SetBufferSize(-1))
        ;
    if (m_nBufferSize < length)
        return false;
    wcscpy_s(m_pwszBuffer, m_nBufferSize, text);
    m_bDirty = true;
    return true;
}

// FUNCTION: CHESS 0x0104360a
void __stdcall CDXUTIMEEditBox::Uninitialize() {}

// FUNCTION: CHESS 0x0104538e
void __stdcall CDXUTIMEEditBox::ResetCompositionString()
{
    s_nCompCaret = 0;
    s_CompString.SetText(L"");
    memset(s_abCompStringAttr, 0, 0x100);
}

// FUNCTION: CHESS 0x010466a7
bool __stdcall CDXUTIMEEditBox::StaticMsgProc(unsigned int message, WPARAM wParam, LPARAM lParam)
{
    (void)message;
    (void)wParam;
    (void)lParam;
    return false;
}

template class CGrowableArray<CDXUTIMEEditBox::CInputLocale>;
