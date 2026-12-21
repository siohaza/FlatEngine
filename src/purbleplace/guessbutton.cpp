#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x010523da
bool GuessButton::Init(const XmlNode* node, NodeBase* parent)
{
    if (!node || !parent)
        return false;
    idleDelay = node->GetXmlFloat(L"/IdleDelay", idleDelay);
    button = PurblePlaceUILoader::LoadButton(node, parent);
    if (!button)
    {
        Cleanup();
        Log(0x40001u, L"GuessButton::Init(): Failed to load the NodeButton");
        return false;
    }
    button->handlesDirectionalFocus = true;
    button->tabStop = true;
    graphic = PurblePlaceUILoader::LoadGraphic(node, parent, 0);
    if (!graphic)
    {
        Cleanup();
        Log(0x40001u, L"GuessButton::Init(): Failed to load the NodeSprite");
        return false;
    }
    graphic->SetVisible(false);
    graphic->interactive = false;
    graphic->AddListener(static_cast<IEventListener*>(this));
    button->AddListener(static_cast<IEventListener*>(this));
    button->SetAccessDefaultAction(L"|41828|Accessibility|Make Guess");
    wchar_t destination[128] = {0};
    if (node->GetXmlString(destination, 0x80u, L"/IdleAnimation") == true)
    {
        unsigned int state = ResourceAnimation::Create(destination, static_cast<unsigned int>(wcslen(destination)) + 1);
        if (!state)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"GuessButton::Init", L"Unable to load the idle animation");
            Cleanup();
            return false;
        }
        animation = graphic->AddAnimation(state, false);
        if (!animation)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"GuessButton::Init",
                L"Unable to attach idle animation to feature");
            Cleanup();
            return false;
        }
        graphic->StopAnimation(animation);
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x010526fc
void GuessButton::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case Event::ButtonClick:
        OnClicked();
        break;
    case Event::AnimationComplete:
        OnIdleAnimationDone();
        break;
    case Event::Timer:
        OnIdleTimerFired();
        break;
    case Event::FocusGot:
        graphic->CompleteAnimation(animation, false);
        graphic->SetVisible(false);
        SetTimerEnabled(false);
        break;
    case Event::FocusLost:
        SetTimerEnabled(true);
        break;
    case Event::FocusGetNodeAtDir:
    {
        Event_FocusGetNodeAtDir* move = static_cast<Event_FocusGetNodeAtDir*>(event);
        NodeButton* previous = g_pBuildAPurbleGame->guessHistory->previousButton;
        unsigned int index = static_cast<unsigned int>(-1);
        if (move->direction != Event_FocusGetNodeAtDir::Right)
            g_pBuildAPurbleGame->featureSet->returnFocus = 0;
        if (move->direction == Event_FocusGetNodeAtDir::Down)
        {
            g_pBuildAPurbleGame->featureSet->returnFocus = 0;
            if (previous->interactive == true)
                index = previous->GetTabIndex();
        }
        else if (move->direction == Event_FocusGetNodeAtDir::Up)
        {
            index = g_pBuildAPurbleGame->lockNode->GetTabIndex();
        }
        else if (move->direction == Event_FocusGetNodeAtDir::Left)
        {
            if (previous->interactive == true)
                index = previous->GetTabIndex();
        }
        else if (move->direction == Event_FocusGetNodeAtDir::Right)
        {
            FeatureSet* features = g_pBuildAPurbleGame->featureSet;
            if (features->returnFocus)
                index = features->returnFocus->button->GetTabIndex();
            else
                index = features->GetLeftMostTabIndex();
        }
        move->tabIndex = index;
        break;
    }
    case Event::FocusGetNextTabNode:
    {
        Event_FocusGetNextTabNode* tab = static_cast<Event_FocusGetNextTabNode*>(event);
        NodeButton* previous = g_pBuildAPurbleGame->guessHistory->previousButton;
        NodeButton* next = g_pBuildAPurbleGame->guessHistory->nextButton;
        NodeBase* lock = g_pBuildAPurbleGame->lockNode;
        unsigned int index;
        if (tab->shiftHeld == true)
        {
            index = g_pBuildAPurbleGame->featureSet->GetLeftMostTabIndex();
        }
        else
        {
            if (previous->alpha == 255)
                index = previous->GetTabIndex();
            else if (next->alpha == 255)
                index = next->GetTabIndex();
            else
                index = lock->GetTabIndex();
        }
        tab->tabIndex = index;
        break;
    }
    }
}
