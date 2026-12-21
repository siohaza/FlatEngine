#pragma once
#include <new>
#include "game.h"

#define EngineHandler PurblePlaceEngineHandler
#include "../purbleplace/handlers.h"
#undef EngineHandler

// VTABLE: MINESWEEPER 0x0100757c
class EngineHandler : public IEngineInterface
{
    virtual const wchar_t* GetResourceDllFileName() const;
    virtual const wchar_t* GetHelpGUID() const;
    virtual const GUID GetRichGameMediaGameID() const;
    virtual const wchar_t* GetProjectName();
    virtual void GetInitialLayout(unsigned int* width, unsigned int* height);
    virtual const wchar_t* GetWindowTitle();
    virtual const wchar_t* GetWindowIcon();
    virtual const wchar_t* GetWindowMenu();
    virtual const wchar_t* GetContextMenu();
    virtual const wchar_t* GetKeyAcceleratorResId();
    virtual LRESULT HandleWindowsMessage(HWND, UINT, WPARAM, LPARAM, bool&);
    virtual bool InitializeGameCode();
    virtual bool OnClose();
    virtual void ReportOutOfMemory();
    virtual void ShutdownGameCode();
    virtual void UpdateGameCode();
    virtual const wchar_t* GetGdfPath();
    virtual wchar_t* GetSplashText();
    virtual wchar_t* GetSplashTextFont();
    virtual int GetSplashTextFontSize();
};

namespace MsLog
{
const wchar_t* __stdcall MsLogResolver(unsigned int logType);
}

bool __stdcall IsGamePlayable(const wchar_t* policy);
bool __stdcall InitializeEngine(IEngineInterface* engine, class IControllerInterface* controller);
void __stdcall Engine_ResetTimer();
void __stdcall Engine_ShowHelp();
