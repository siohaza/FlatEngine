#include "concentrationui.h"
#include "concentration.h"
#include "board.h"
#include "tips.h"
#include "widgets.h"
#include "conrounddata.h"
#include "handlers.h"
#include "../runtime/oberlib/logging.h"
#include "audio.h"
#include <stdlib.h>

#pragma intrinsic(wcscmp)

namespace ConUI
{
extern const wchar_t loaderErrorFormat[];
}

namespace ProfessorText
{
// GLOBAL: PURBLEPLACE 0x0103023c
extern const wchar_t loadEnter[] = L"LoadProfessorEnter()";

// GLOBAL: PURBLEPLACE 0x01030268
extern const char errorEnter[] = "ProfessorEnter Failed";

// GLOBAL: PURBLEPLACE 0x01030200
extern const wchar_t loadLose[] = L"LoadProfessorLose()";

// GLOBAL: PURBLEPLACE 0x01030228
extern const char errorLose[] = "m_pProLose Failed";

// GLOBAL: PURBLEPLACE 0x010301c4
extern const wchar_t loadWin[] = L"LoadProfessorWin()";

// GLOBAL: PURBLEPLACE 0x010301ec
extern const char errorWin[] = "m_pProWin Failed";

// GLOBAL: PURBLEPLACE 0x01030188
extern const wchar_t loadExit[] = L"LoadProfessorExit()";

// GLOBAL: PURBLEPLACE 0x010301b0
extern const char errorExit[] = "m_pProExit Failed";

// GLOBAL: PURBLEPLACE 0x0103014c
extern const wchar_t loadTalk[] = L"LoadProfessorTalk()";

// GLOBAL: PURBLEPLACE 0x01030174
extern const char errorTalk[] = "m_pProTalk Failed";

// GLOBAL: PURBLEPLACE 0x01030110
extern const wchar_t loadIdle[] = L"LoadProfessorIdle()";

// GLOBAL: PURBLEPLACE 0x01030138
extern const char errorIdle[] = "m_pProIdle Failed";

// GLOBAL: PURBLEPLACE 0x01030280
wchar_t proFlipMatchUntimed[] = L"ProFlipMatchUntimed";

// GLOBAL: PURBLEPLACE 0x010302a8
wchar_t proFlipNoMatchTimed[] = L"ProFlipNoMatchTimed";

// GLOBAL: PURBLEPLACE 0x010302d0
wchar_t proWelcome[] = L"ProWelcome";

// GLOBAL: PURBLEPLACE 0x010302e8
wchar_t proIntro[] = L"ProIntro";

// GLOBAL: PURBLEPLACE 0x010302fc
wchar_t proLose1[] = L"ProLose1";

// GLOBAL: PURBLEPLACE 0x01030310
wchar_t proLose2[] = L"ProLose2";

// GLOBAL: PURBLEPLACE 0x01030324
wchar_t proWin1[] = L"ProWin1";

// GLOBAL: PURBLEPLACE 0x01030334
wchar_t proWin2[] = L"ProWin2";

// GLOBAL: PURBLEPLACE 0x01030344
wchar_t proWin3[] = L"ProWin3";

// GLOBAL: PURBLEPLACE 0x01030354
wchar_t proAdvLevelChange[] = L"ProAdvLevelChange";

// GLOBAL: PURBLEPLACE 0x01030378
wchar_t proIntLevelChange[] = L"ProIntLevelChange";

// GLOBAL: PURBLEPLACE 0x0103039c
wchar_t proIntroNext[] = L"ProIntroNext";

}

using namespace ProfessorText;

// FUNCTION: PURBLEPLACE 0x010685d2
Professor::Professor()
{
    enter = 0;
    exit = 0;
    talk = 0;
    idle = 0;
    lose = 0;
    win = 0;
    active = 0;
    tips = 0;
    tipName = 0;
}

// FUNCTION: PURBLEPLACE 0x010685f2
void Professor::Init()
{
    state = Hidden;
    exitAfterTip = true;
    TipManager* tip = g_pConcentrationGame->tipManager->tipManager;
    result = NoResult;
    tips = tip;
    tipShown = false;
    tipFlag = true;
    firstIntro = true;
}
// FUNCTION: PURBLEPLACE 0x0106861c
bool Professor::InitUI(NodeBase* parent)
{
    if (g_pConcentrationGame->uiInitialized)
        return true;

    tips = g_pConcentrationGame->tipManager->tipManager;
    container = g_pConcentrationGame->uiLoader->LoadProfessorContainer(parent);

    enter = g_pConcentrationGame->uiLoader->LoadProfessorEnter(container);
    if (!enter)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, loadEnter, errorEnter);
        return false;
    }

    lose = g_pConcentrationGame->uiLoader->LoadProfessorLose(container);
    if (!lose)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, loadLose, errorLose);
        return false;
    }

    win = g_pConcentrationGame->uiLoader->LoadProfessorWin(container);
    if (!win)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, loadWin, errorWin);
        return false;
    }

    exit = g_pConcentrationGame->uiLoader->LoadProfessorExit(container);
    if (!exit)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, loadExit, errorExit);
        return false;
    }

    talk = g_pConcentrationGame->uiLoader->LoadProfessorTalk(container);
    if (!talk)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, loadTalk, errorTalk);
        return false;
    }
    talk->SetLooping(true);

    idle = g_pConcentrationGame->uiLoader->LoadProfessorIdle(container);
    if (!idle)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, loadIdle, errorIdle);
        return false;
    }
    idle->SetLooping(true);
    return true;
}

// FUNCTION: PURBLEPLACE 0x0106874f
void Professor::Hide()
{
    state = Hidden;
    enter->ResetAndHide();
    talk->ResetAndHide();
    exit->ResetAndHide();
    idle->ResetAndHide();
    win->ResetAndHide();
    lose->ResetAndHide();
}

// FUNCTION: PURBLEPLACE 0x0106878c
void Professor::StartIdle()
{
    Hide();
    PurblePlaceMovie* movie = idle;
    state = Idling;
    active = movie;
    movie->Show();
    active->SetPlaying(true);
}

// FUNCTION: PURBLEPLACE 0x010687b4
void Professor::StartTalk()
{
    Hide();
    PurblePlaceMovie* movie = talk;
    active = movie;
    movie->Show();
    active->SetPlaying(true);
    state = Talking;
}

// FUNCTION: PURBLEPLACE 0x010687dc
void Professor::MoveOut()
{
    Hide();
    PurblePlaceMovie* movie = exit;
    state = Leaving;
    active = movie;
    movie->Show();
    active->SetPlaying(true);
}
// FUNCTION: PURBLEPLACE 0x01068804
void Professor::FreeUI()
{
    delete talk;
    talk = 0;
    delete enter;
    enter = 0;
    delete exit;
    exit = 0;
    delete idle;
    idle = 0;
    delete win;
    win = 0;
    delete lose;
    lose = 0;
    result = NoResult;
    active = 0;
    tipName = 0;
    state = Hidden;
}
// FUNCTION: PURBLEPLACE 0x01068880
void Professor::Reset()
{
    result = NoResult;
    Hide();
}

// FUNCTION: PURBLEPLACE 0x01068889
void Professor::DisplayTip()
{
    Hide();
    Result value = result;
    if (value == Won)
    {
        PurblePlaceMovie* movie = win;
        state = Celebrating;
        active = movie;
        movie->Show();
        active->SetPlaying(true);
    }
    else if (value == Lost)
    {
        PurblePlaceMovie* movie = lose;
        state = Disappointed;
        active = movie;
        movie->Show();
        active->SetPlaying(true);
    }
    else
    {
        StartTalk();
    }
    bool disableAfterShow = tipFlag;
    int y = tipY;
    tipShown = true;
    g_pConcentrationGame->tipManager->ShowPurbleProfessorTip(tipName, y, disableAfterShow);
}

// FUNCTION: PURBLEPLACE 0x010688ef
void Professor::MoveIn()
{
    if (!tipName)
    {
        Hide();
        return;
    }
    if (state == Hidden)
    {
        Hide();
        PurblePlaceMovie* movie = enter;
        state = Entering;
        active = movie;
        movie->Show();
        active->SetPlaying(true);
    }
    else
    {
        DisplayTip();
    }
}

// FUNCTION: PURBLEPLACE 0x0106892f
void Professor::DisplayFlipMatched()
{
    exitAfterTip = true;
    tipFlag = true;

    if (g_pConcentrationGame->round->IsTimed() && g_pConcentrationGame->round->GetDifficulty())
        tipName = proFlipNoMatchTimed;
    else
        tipName = proFlipMatchUntimed;
    TipManager* manager = tips;
    tipY = 150;
    if (manager->IsTipEnabled(tipName))
    {
        if (state != Hidden)
            MoveIn();
    }
    else if (state != Hidden)
    {
        MoveOut();
    }
}

// FUNCTION: PURBLEPLACE 0x010689a2
void Professor::DisplayIntro()
{
    if (!g_pPurblePlaceManager->settings->showTips)
        return;
    if (tips->IsTipEnabled(proIntro) == true)
    {
        exitAfterTip = false;
        tipFlag = true;
        tipName = proIntro;
        tipY = 150;
    }
    else if (firstIntro)
    {
        tipFlag = false;
        exitAfterTip = true;
        tipName = proWelcome;
        tipY = 150;
    }
    if (tipName && tips->IsTipEnabled(tipName))
    {
        if (firstIntro)
        {
            firstIntro = false;
            MoveIn();
        }
    }
}
// FUNCTION: PURBLEPLACE 0x01068a16
void Professor::DisplayLose()
{
    if (!g_pPurblePlaceManager->settings->showTips || g_pConcentrationGame->board->introStopped)
    {
        Hide();
        g_pConcentrationGame->OnLoseAnimStop();
    }
    else
    {
        GameAudio::PlaySoundProto(0x6F, false, 0);
        int value = rand() % 2;
        switch (value)
        {
        case 0:
            tipName = proLose1;
            break;
        case 1:
            tipName = proLose2;
            break;
        }
        tipFlag = false;
        result = Lost;
        exitAfterTip = true;
        tipY = 150;
        MoveIn();
    }
}

// FUNCTION: PURBLEPLACE 0x01068a9b
void Professor::DisplayWin()
{
    tipFlag = false;
    exitAfterTip = true;
    result = Won;
    tipY = 150;
    if (!g_pPurblePlaceManager->settings->showTips || g_pConcentrationGame->board->introStopped)
    {
        Hide();
        g_pConcentrationGame->OnWinAnimStop();
    }
    else
    {
        GameAudio::PlaySoundProto(0x75, false, 0);
        int value = rand() % 3;
        switch (value)
        {
        case 0:
            tipName = proWin1;
            break;
        case 1:
            tipName = proWin2;
            break;
        case 2:
            tipName = proWin3;
            break;
        }
        MoveIn();
    }
}

// FUNCTION: PURBLEPLACE 0x01068b28
void Professor::DisplayLevel()
{

    if (g_pConcentrationGame->round->GetDifficulty() == 1)
    {
        tipName = proIntLevelChange;
        tipY = 125;
    }
    else if (g_pConcentrationGame->round->GetDifficulty() == 2)
    {
        tipName = proAdvLevelChange;
        tipY = 125;
    }
    if (tips->IsTipEnabled(tipName))
    {
        result = NoResult;
        tipFlag = true;
        exitAfterTip = true;
        MoveIn();
    }
}

// FUNCTION: PURBLEPLACE 0x01068b8b
Professor::~Professor()
{
    FreeUI();
}

// FUNCTION: PURBLEPLACE 0x01068b90
void Professor::Update(float deltaTime)
{
    if (g_pConcentrationGame->board->introStopped)
        state = Leaving;
    PurblePlaceMovie* movie = active;
    if (!movie)
        return;
    movie->Update(deltaTime);
    switch (state)
    {
    case Entering:
        if (!active->playing)
            DisplayTip();
        break;
    case Leaving:
        if (!active->playing || g_pConcentrationGame->board->introStopped)
        {
            Hide();
            Result value = result;
            if (value == Won)
            {
                tipShown = false;
                g_pConcentrationGame->OnWinAnimStop();
            }
            else if (value == Lost)
            {
                result = NoResult;
                g_pConcentrationGame->OnLoseAnimStop();
                tipShown = false;
            }
        }
        break;
    case Talking:
        if (!tips->tipActive && tipShown == true)
        {
            if (exitAfterTip)
            {
                Hide();
                MoveOut();
                return;
            }
            if (!wcscmp(tipName, proIntro))
            {
                Hide();
                StartTalk();
                tipName = proIntroNext;
                tipShown = true;
                tipY = 120;
                g_pConcentrationGame->tipManager->ShowPurbleProfessorTip(proIntroNext, 120, true);
            }
            else
            {
                Hide();
                StartIdle();
            }
        }
        break;
    default:
        if (static_cast<unsigned int>(state - Celebrating) <= Disappointed - Celebrating && !active->playing &&
            !tips->tipActive && tipShown)
        {
            Hide();
            MoveOut();
        }
        break;
    }
}
