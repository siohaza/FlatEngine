#pragma once

#include <windows.h>
#include <imm.h>
#include <usp10.h>
#include "move.h"

class CUniBuffer
{
  public:
    CUniBuffer();
    CUniBuffer(int bufferSize);
    ~CUniBuffer();
    static void __stdcall Initialize();
    static void __stdcall Uninitialize();
    bool SetBufferSize(int bufferSize);
    bool SetText(const wchar_t* text);

  private:
    static HMODULE s_hDll;
    static long(__stdcall* _ScriptApplyDigitSubstitution)(const SCRIPT_DIGITSUBSTITUTE*, SCRIPT_CONTROL*,
                                                          SCRIPT_STATE*);
    static long(__stdcall* _ScriptStringAnalyse)(HDC, const void*, int, int, int, unsigned long, int, SCRIPT_CONTROL*,
                                                 SCRIPT_STATE*, const int*, SCRIPT_TABDEF*, const unsigned char*,
                                                 void**);
    static long(__stdcall* _ScriptStringCPtoX)(void*, int, int, int*);
    static long(__stdcall* _ScriptStringXtoCP)(void*, int, int*, int*);
    static long(__stdcall* _ScriptStringFree)(void**);
    static const SCRIPT_LOGATTR*(__stdcall* _ScriptString_pLogAttr)(void*);
    static const int*(__stdcall* _ScriptString_pcOutChars)(void*);

    static long __stdcall Dummy_ScriptApplyDigitSubstitution(const SCRIPT_DIGITSUBSTITUTE*, SCRIPT_CONTROL*,
                                                             SCRIPT_STATE*);
    static long __stdcall Dummy_ScriptStringAnalyse(HDC, const void*, int, int, int, unsigned long, int,
                                                    SCRIPT_CONTROL*, SCRIPT_STATE*, const int*, SCRIPT_TABDEF*,
                                                    const unsigned char*, void**);
    static long __stdcall Dummy_ScriptStringCPtoX(void*, int, int, int*);
    static long __stdcall Dummy_ScriptStringXtoCP(void*, int, int*, int*);
    static long __stdcall Dummy_ScriptStringFree(void**);
    static const SCRIPT_LOGATTR* __stdcall Dummy_ScriptString_pLogAttr(void*);
    static const int* __stdcall Dummy_ScriptString_pcOutChars(void*);

    wchar_t* m_pwszBuffer;
    int m_nBufferSize;
    int m_nTextLength;
    bool m_bDirty;
    SCRIPT_STRING_ANALYSIS m_ssa;
};

class CDXUTIMEEditBox
{
  public:
    struct CInputLocale
    {
        unsigned char m_data[140];
    };
    enum IMESTATE
    {
        IME_DISABLED = 0,
        IME_ENABLED = 1,
        IME_CHINESE = 2
    };
    class CCandList
    {
      public:
        CCandList();
        CUniBuffer m_buffer;
    };
    static long __stdcall StaticOnCreateDevice();
    static bool __stdcall StaticMsgProc(unsigned int message, WPARAM wParam, LPARAM lParam);
    static void __stdcall Uninitialize();
    static void __stdcall SetupImeApi();
    static long __stdcall GetImeId(unsigned int index);
    static void __stdcall CheckInputLocale();
    static void __stdcall CheckToggleState();
    static void __stdcall ResetCompositionString();

  protected:
    static HIMC(__stdcall* _ImmGetContext)(HWND);
    static int(__stdcall* _ImmReleaseContext)(HWND, HIMC);
    static int(__stdcall* _ImmGetIMEFileNameA)(HKL, char*, unsigned int);
    static int(__stdcall* _ImmIsIME)(HKL);
    static int(__stdcall* _ImmGetOpenStatus)(HIMC);
    static int(__stdcall* _ImmGetConversionStatus)(HIMC, unsigned long*, unsigned long*);
    static unsigned long(__stdcall* _GetFileVersionInfoSizeA)(char*, unsigned long*);
    static int(__stdcall* _GetFileVersionInfoA)(char*, unsigned long, unsigned long, void*);
    static int(__stdcall* _VerQueryValueA)(void*, char*, void**, unsigned int*);
    static unsigned int(__stdcall* _GetReadingString)(HIMC, unsigned int, unsigned short*, int*, int*, unsigned int*);
    static int(__stdcall* _ShowReadingWindow)(HIMC, int);
    static HIMC s_hImcDef;
    static HKL s_hklCurrent;
    static HMODULE s_hDllIme;
    static CUniBuffer s_CompString;
    static int s_nCompCaret;
    static unsigned char s_abCompStringAttr[256];
    static WCHAR* s_wszCurrIndicator;
    static WCHAR s_aszIndicator[5][3];
    static bool s_bVerticalCand;
    static bool s_bChineseIME;
    static IMESTATE s_ImeState;
    static CGrowableArray<CInputLocale> s_Locale;
    static int __stdcall Dummy_ImmGetCompositionStringW(HIMC, unsigned long, void*, unsigned long);
    static int __stdcall Dummy_ImmGetConversionStatus(HIMC, unsigned long*, unsigned long*);
    static unsigned int __stdcall Dummy_GetReadingString(HIMC, unsigned int, unsigned short*, int*, int*,
                                                         unsigned int*);
    static int __stdcall Dummy_GetFileVersionInfoA(char*, unsigned long, unsigned long, void*);
};
