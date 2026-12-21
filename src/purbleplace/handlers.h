#pragma once
#include <windows.h>
#include "state.h"
#include "containers.h"
class XmlNode;

class NodeBase;
class PurblePlaceMovie;

// VTABLE: PURBLEPLACE 0x0101bca0
class IEngineInterface
{
  public:
    ~IEngineInterface() {}
    virtual const wchar_t* GetResourceDllFileName() const;
    virtual const wchar_t* GetHelpGUID() const
    {
        return 0;
    }
    virtual const GUID GetRichGameMediaGameID() const;
    virtual void GetInitialLayout(unsigned int* width, unsigned int* height);
    virtual const wchar_t* GetProjectName() = 0;
    virtual void GetStatusBarParts(unsigned int width, unsigned int height, unsigned int* parts);
    virtual const wchar_t* GetWindowTitle() = 0;
    virtual const wchar_t* GetWindowIcon() = 0;
    virtual const wchar_t* GetWindowMenu() = 0;
    virtual const wchar_t* GetContextMenu();
    virtual const wchar_t* GetKeyAcceleratorResId()
    {
        return 0;
    }
    virtual LRESULT HandleWindowsMessage(HWND, UINT, WPARAM, LPARAM, bool&) = 0;
    virtual bool InitializeGameCode() = 0;
    virtual bool OnClose() = 0;
    virtual void OnGainFocus();
    virtual void OnLostFocus() {}
    virtual void ReportOutOfMemory() = 0;
    virtual unsigned int ShouldCreateStatusBar() const
    {
        return 0;
    }
    virtual void ShutdownGameCode() = 0;
    virtual void UpdateGameCode() = 0;
    virtual bool UseDoubleClick();
    virtual const wchar_t* GetGdfPath();
    virtual wchar_t* GetSplashText()
    {
        return 0;
    }
    virtual wchar_t* GetSplashTextFont();
    virtual int GetSplashTextFontSize();
};

// VTABLE: PURBLEPLACE 0x0101bd30
class EngineHandler : public IEngineInterface
{
    virtual const wchar_t* GetResourceDllFileName() const;
    virtual const wchar_t* GetHelpGUID() const;
    virtual const GUID GetRichGameMediaGameID() const;
    virtual const wchar_t* GetProjectName();
    virtual void GetStatusBarParts(unsigned int width, unsigned int height, unsigned int* parts);
    virtual const wchar_t* GetWindowTitle();
    virtual const wchar_t* GetWindowIcon();
    virtual const wchar_t* GetWindowMenu();
    virtual const wchar_t* GetKeyAcceleratorResId();
    virtual LRESULT HandleWindowsMessage(HWND, UINT, WPARAM, LPARAM, bool&);
    virtual bool InitializeGameCode();
    virtual bool OnClose();
    virtual void OnLostFocus();
    virtual void ReportOutOfMemory();
    virtual unsigned int ShouldCreateStatusBar() const;
    virtual void ShutdownGameCode();
    virtual void UpdateGameCode();
    virtual const wchar_t* GetGdfPath();
    virtual wchar_t* GetSplashText();
    virtual wchar_t* GetSplashTextFont();
    virtual int GetSplashTextFontSize();
};

enum ControllerInput
{
    PageUpInput = 13,
    PageDownInput = 14
};

// VTABLE: PURBLEPLACE 0x0101bd24
class IControllerInterface
{
  public:
    virtual bool HandleEvent(int*, ControllerInput*, wchar_t*, bool*, bool*, bool*) = 0;
    virtual ~IControllerInterface() {}
};

// VTABLE: PURBLEPLACE 0x0101c06c
class ControllerHandler : public IControllerInterface
{
    virtual bool HandleEvent(int*, ControllerInput*, wchar_t*, bool*, bool*, bool*);
};

namespace PurblePlaceLogger
{
const wchar_t* __stdcall PurblePlaceLogResolver(unsigned int id);
}

extern IEngineInterface* g_pInterface;

class TipManager;
// VTABLE: PURBLEPLACE 0x0102285c IEventListener@@
// VTABLE: PURBLEPLACE 0x01022848 IStateMachine@@
class PurblePlaceManager : public IEventListener, public IStateMachine
{
  public:
    PurblePlaceManager();
    static const wchar_t PP_SETTINGS_FILENAME[];
    virtual ~PurblePlaceManager();
    // VTABLE: PURBLEPLACE 0x01022840
    struct PurblePlaceManagerSettings
    {
        PurblePlaceManagerSettings();
        bool GetPlayAnimations() const;
        void SetUserOptionPlaySound(bool value);
        void SetPlaySound(bool value);
        virtual bool FromXml(const XmlNode* node);
        virtual bool ToXml(XmlNode* node);
        int version;
        bool showTips;
        bool autoLoad;
        bool autoSaveGameOnExit;
        bool introTipShown;
        bool playAnimations;
        bool animationPreference;
        bool soundEnabled;
        bool playSound;
    };

    bool Update(float deltaTime);
    virtual void HandleEvent(Event* event);
    virtual void OnLeaveState(int previous);
    virtual void OnEnterState(int next);
    virtual int OnRunState(int current);
    void Cleanup();
    virtual void SetState(int newState);
    void OnGameHint();
    void OnButtonClick(const Event_ButtonClick* event);
    void DeleteTimedEvent(unsigned int event);
    unsigned int CreateTimerEvent(IEventListener* listener, float delay);
    void DestroyAllTimedEvents();
    bool LoadSettings();
    bool SaveSettings();
    bool OnGameClose();
    bool Init();
    void SetContextMenu();
    void ShowGameIntroTip();

    PurblePlaceManagerSettings* settings;
    bool running;
    float updateTime;
    int previousState;
    int nextState;
    NodeBase* loadingContainer;
    NodeBase* background;
    NodeBase* foreground;
    NodeBase* shopButton;
    NodeBase* cakesButton;
    NodeBase* pairsButton;
    NodeBase* exitButton;
    NodeBase* menuContainer;
    NodeBase* cakesContainer;
    NodeBase* shopContainer;
    NodeBase* pairsContainer;
    NodeBase* cloudsContainer;
    PurblePlaceMovie* cloudsMovie;
    TipManager* tips;
    NodeBase* tipsContainer;
    NodeBase* mainMenuTitle;
    Array<unsigned int> events;
};

extern PurblePlaceManager* g_pPurblePlaceManager;
bool __stdcall ChooseDifficulty(int game);
bool __stdcall ShowBAPDifficultyDialog();
bool __stdcall ShowCCDifficultyDialog();
bool __stdcall ShowCONDifficultyDialog();
extern HINSTANCE g_hInstance;
extern bool g_bRun;
extern const float g_oneThirtieth;
extern HWND g_bapOptionsWnd;
extern HWND g_bapIntermediateRadio;
extern HWND g_bapExpertRadio;
extern HWND g_ccSingleCakeCheck;
extern HWND g_ccBeginnerRadio;
extern HWND g_ccIntermediateRadio;
extern HWND g_ccExpertRadio;
extern HWND g_conBeginnerRadio;
extern HWND g_conIntermediateRadio;
extern HWND g_conExpertRadio;
extern HWND g_conDialog;
extern HWND g_conTipsCheck;
extern HWND g_conSoundCheck;
extern HWND g_conAutoLoadCheck;
extern HWND g_conTimedCheck;
extern int g_conDifficulty;
extern HWND g_bapDialog;
extern HWND g_bapTipsCheck;
extern HWND g_bapSoundCheck;
extern HWND g_bapAutoLoadCheck;
extern int g_bapDifficulty;
extern HWND g_ccDialog;
extern HWND g_ccTipsCheck;
extern HWND g_ccSoundCheck;
extern HWND g_ccAutoLoadCheck;
extern int g_ccDifficulty;
extern bool g_ccSingleCake;
extern HWND g_hWnd;
bool __stdcall IsGamePlayable(const wchar_t* policy);
INT_PTR CALLBACK DialogBAPLoseProc(HWND window, UINT message, WPARAM wParam, LPARAM param);
INT_PTR CALLBACK DialogBAPWonProc(HWND dialog, UINT message, WPARAM wParam, LPARAM param);
INT_PTR CALLBACK DialogCCLoseProc(HWND window, UINT message, WPARAM wParam, LPARAM param);
INT_PTR CALLBACK DialogCCWonProc(HWND dialog, UINT message, WPARAM wParam, LPARAM param);

namespace SharedDialogs
{
namespace ResetStatistics
{
bool __stdcall Show(HWND parent);
}
namespace ExitGame
{
int __stdcall Show(HWND parent, bool inProgress, bool* rememberChoice);
}
namespace OptionsChanged
{
bool __stdcall Show(HWND parent, bool mediaCenter);
}
namespace OverwriteSavedGame
{
int __stdcall Show();
}
namespace ChangeAppearance
{
struct SShowInfo
{
    HINSTANCE instance;
    HWND owner;
    void* streamFromFile;
    void* streamCallback;
    const wchar_t* gameStyleLabel;
    Array<wchar_t*>* gameStyleNames;
    Array<wchar_t*>* gameStyleThumbnails;
    int selectedGameStyle;
    const wchar_t* boardStyleLabel;
    Array<wchar_t*>* boardStyleNames;
    Array<wchar_t*>* boardStyleThumbnails;
    int selectedBoardStyle;
    const wchar_t* randomLabel;
    bool randomArt;
};
bool __stdcall Show(SShowInfo& info);
}
namespace LoadGame
{
bool __stdcall Show(HWND parent, bool mediaCenter, bool* useAutoload);
}
namespace CorruptSaveDialog
{
int __stdcall Show();
}
namespace FatalDialog
{
enum Reason
{
    Failure = 0
};
int __stdcall Show(Reason reason);
}
}

namespace BAPOptionsDialog
{
void __stdcall OnDialogInit(HWND window);
void __stdcall OnCommand(HWND window, int id, HWND control, unsigned int notification);
int __stdcall OnOkButton();
int __stdcall OnNewBAPDifficulty(int difficulty);
int __stdcall GetBAPDifficulty();
void __stdcall SetBAPDifficulty(int difficulty);
void __stdcall Show();
}

namespace CCOptionsDialog
{
void __stdcall OnDialogInit(HWND window);
void __stdcall OnCommand(HWND window, int id, HWND control, unsigned int notification);
int __stdcall OnOkButton();
int __stdcall OnNewCCDifficulty(int difficulty, bool singleCake);
int __stdcall GetCCDifficulty();
void __stdcall SetCCDifficulty(int difficulty);
bool __stdcall GetCCSingleCake();
void __stdcall Show();
}

namespace CONOptionsDialog
{
void __stdcall OnDialogInit(HWND window);
void __stdcall OnCommand(HWND window, int id, HWND control, unsigned int notification);
int __stdcall OnOkButton();
int __stdcall OnNewCONDifficulty(int difficulty);
int __stdcall GetCONDifficulty();
void __stdcall SetCONDifficulty(int difficulty);
void __stdcall Show();
int __stdcall ShowOverwriteDialog(HWND window);
}
bool __stdcall InitializeEngine(IEngineInterface* engine, IControllerInterface* controller);

// SYNTHETIC: PURBLEPLACE 0x0104ebaf
// ControllerHandler::`scalar deleting destructor'
