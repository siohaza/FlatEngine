#include "concentrationui.h"
#include "stringconstants.h"
#include "../runtime/oberlib/logging.h"
#include "engine.h"
#include "widgets.h"
#include "concentration.h"
#include "handlers.h"
#include "board.h"
#include "tips.h"
#include "conrounddata.h"
#include "comfycakes.h"
#include <stdlib.h>
#include "audio.h"

// FUNCTION: PURBLEPLACE 0x01053e60
void PurbleChef::StopAnimations()
{
    PurblePlaceMovie* all[] = {enterMovie, leaveMovie, idleMovie, talkMovie, winMovie, loseMovie};
    for (int i = 0; i < 6; ++i)
        if (all[i])
            all[i]->ResetAndHide();
    for (int i = 0; i < 6; ++i)
        if (all[i])
            all[i]->SetPlaying(false);
}

// FUNCTION: PURBLEPLACE 0x01053ed1
void PurbleChef::Update(float deltaTime)
{
    lastUpdate = deltaTime;
    RunStateMachine();
    PurblePlaceMovie* all[] = {enterMovie, leaveMovie, idleMovie, talkMovie, winMovie, loseMovie};
    for (int i = 0; i < 6; ++i)
    {
        if (all[i])
            all[i]->Update(deltaTime);
    }
}

PurblePlaceMovie* PurbleChef::MovieForState(int current) const
{
    switch (current)
    {
    case Idle:
        return idleMovie;
    case Entering:
        return enterMovie;
    case Leaving:
        return leaveMovie;
    case Talking:
        return talkMovie;
    case Won:
        return winMovie;
    case Lost:
        return loseMovie;
    default:
        return 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01053f43
void PurbleChef::OnLeaveState(int previous)
{
    Log(0x4000000u, L"PurbleChef::OnLeaveState() - iOldState == %d", previous);
    PurblePlaceMovie* movie = MovieForState(previous);
    if (movie)
        movie->CompleteMovie(true);
}

// FUNCTION: PURBLEPLACE 0x01054057
void PurbleChef::PopPendingShow()
{
    if (pendingShows.count)
    {
        unsigned int count = pendingShows.count;
        PendingShow* entry = pendingShows.data[count - 1];
        pendingShows.count = count - 1;
        g_pComfyCakesGame->tipManager->OnChefTip(overlayNode, entry->tip);
        pendingState = entry->state;
        pendingTime = entry->duration;
        pendingStop = entry->stopAfterShow;
        delete entry;
    }
    else
    {
        Log(0x400001u, L"PurbleChef::OnLeaveState() - Should be a pending show param struct.");
    }
}

// FUNCTION: PURBLEPLACE 0x010540b9
void PurbleChef::Show(int targetState, bool stopAfterShow, const wchar_t* tip, bool extraEffect, int value)
{
    Log(0x4000000u, L"PurbleChef::Show() - iTargetState == %d", targetState);
    Log(0x4000000u, L"PurbleChef::Show() - wszTip == %s", tip);
    if (g_pPurblePlaceManager->settings->showTips)
    {
        PendingShow* entry = new PendingShow();
        if (entry)
        {
            entry->state = targetState;
            entry->duration = 0.0f;
            entry->stopAfterShow = stopAfterShow;
            entry->tip = const_cast<wchar_t*>(tip);
            entry->extraEffect = extraEffect;
            entry->value = value;
        }
        pendingShows.Insert(0, entry);
        if (!state)
            SetState(Entering);
    }
}

// FUNCTION: PURBLEPLACE 0x0105414c
void PurbleChef::StopEverything()
{
    Log(0x4000000u, L"PurbleChef::StopEverything()");
    for (unsigned int i = 0; i < pendingShows.count; ++i)
    {
        delete pendingShows.data[i];
        pendingShows.data[i] = 0;
    }
    pendingShows.count = 0;
    StopAnimations();
}

// FUNCTION: PURBLEPLACE 0x01054190
void PurbleChef::Reset()
{
    Log(0x4000000u, L"PurbleChef::Reset()");
    StopEverything();
    lastUpdate = 0.0f;
    idleTimeLimit = 0.0f;
    state = 0;
    pendingTime = 0.0f;
    pendingState = 0;
    pendingStop = false;
}

// FUNCTION: PURBLEPLACE 0x010541c5
void PurbleChef::OnEnterState(int next)
{
    Log(0x4000000u, L"PurbleChef::OnEnterState() - iNewState == %d", next);
    if (next == Hidden)
    {
        Reset();
        return;
    }
    if (next == Entering)
        GameAudio::PlaySoundProto(0x1A, false, 0);
    if (next == Leaving)
        GameAudio::PlaySoundProto(0x19, false, 0);
    StopAnimations();
    PurblePlaceMovie* movie = MovieForState(next);
    if (movie)
    {
        movie->Show();
        movie->SetFrame(0);
        movie->SetPlaying(true);
        if (next != Idle && !g_pPurblePlaceManager->settings->GetPlayAnimations())
            movie->CompleteMovie(false);
    }
    if (next == Leaving)
    {
        g_pComfyCakesGame->tipManager->HideTip();
        g_pComfyCakesGame->tipManager->OnChefLeft();
    }
}

// FUNCTION: PURBLEPLACE 0x010543b9
int PurbleChef::OnRunState(int current)
{
    int next = current;
    switch (current)
    {
    case Idle:
    case Talking:
    case Won:
    case Lost:
        if (!g_pComfyCakesGame->tipManager->GetIsTipActive())
        {
            StopEverything();
            next = Leaving;
        }
        break;
    }
    return next;
}

// FUNCTION: PURBLEPLACE 0x010543fc
void PurbleChef::OnMovieComplete(void* event)
{
    PurblePlaceMovie* value = static_cast<Event_MovieComplete*>(event)->movie;
    if (value == enterMovie)
    {
        PopPendingShow();
        SetState(pendingState);
        return;
    }
    if (value == leaveMovie)
    {
        if (pendingShows.count)
            SetState(Entering);
        else
            SetState(Hidden);
        return;
    }
    if (value == winMovie || value == loseMovie)
    {
        StopEverything();
        SetState(Leaving);
        return;
    }
    if (value == talkMovie && pendingTime > static_cast<double>(idleTimeLimit))
    {
        if (idleMovie)
        {
            idleMovie->SetFrame(0);
            idleMovie->SetPlaying(true);
        }
        return;
    }
    if (pendingShows.count)
    {
        PopPendingShow();
        SetState(pendingState);
        return;
    }
    if (pendingStop)
    {
        SetState(Leaving);
    }
    else
    {
        if (state != Idle)
            idleTimeLimit = 0.0f;
        SetState(Idle);
    }
}

// FUNCTION: PURBLEPLACE 0x01054494
void PurbleChef::Cleanup()
{
    if (g_pUserInterface)
        g_pUserInterface->RemoveGlobalMouseHandler(static_cast<IEventListener*>(this));
    StopEverything();
    if (overlayNode)
    {
        overlayNode->DeleteSelf();
        overlayNode = 0;
    }
    delete enterMovie;
    enterMovie = 0;
    delete leaveMovie;
    leaveMovie = 0;
    delete idleMovie;
    idleMovie = 0;
    delete talkMovie;
    talkMovie = 0;
    delete winMovie;
    winMovie = 0;
    delete loseMovie;
    loseMovie = 0;
}

// FUNCTION: PURBLEPLACE 0x01054531
void PurbleChef::HandleEvent(Event* event)
{
    if (event && event->type == Event::MovieComplete)
        OnMovieComplete(event);
}

// FUNCTION: PURBLEPLACE 0x0105454c
PurbleChef::~PurbleChef()
{
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x01054591
bool PurbleChef::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x4000000u, L"PurbleChef::Init()");
    overlayNode = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!overlayNode)
    {
        Log(0x400001u, L"%s - %s", L"PurbleChef::Init()", L"Failed to create the tip node for the chef.");
        Cleanup();
        return false;
    }
    overlayNode->SetPosition(320, overlayNode->y);
    overlayNode->SetPosition(overlayNode->x, 400);
    static const wchar_t* moviePaths[6] = {L"/IdleMoviePath", L"/EnterMoviePath", L"/LeaveMoviePath",
                                           L"/TalkMoviePath", L"/WinMoviePath",   L"/LoseMoviePath"};
    for (unsigned int i = 0; i < 6; ++i)
    {
        wchar_t destination[128];
        if (!node->GetXmlString(destination, 0x80u, moviePaths[i]))
        {
            Log(0x400001u, L"PurbleChef::Init() - Failed to get the movie filename.");
            Cleanup();
            return false;
        }
        const XmlNode* movieXml = g_pXmlManager->GetXml(destination);
        if (!movieXml)
        {
            Log(0x400001u, L"PurbleChef::Init() - Couldn't load the movie xml");
            Cleanup();
            return false;
        }
        PurblePlaceMovie* movie = new PurblePlaceMovie();
        switch (i)
        {
        case 0:
            idleMovie = movie;
            break;
        case 1:
            enterMovie = movie;
            break;
        case 2:
            leaveMovie = movie;
            break;
        case 3:
            talkMovie = movie;
            break;
        case 4:
            winMovie = movie;
            break;
        default:
            loseMovie = movie;
            break;
        }
        movie->InitFromXml(movieXml, parent, true);
        movie->SetPlaying(false);
        movie->SetLooping(false);
        movie->ResetAndHide();
        movie->SetListener(static_cast<IEventListener*>(this));
    }
    g_pUserInterface->AddGlobalMouseHandler(static_cast<IEventListener*>(this));
    return true;
}
