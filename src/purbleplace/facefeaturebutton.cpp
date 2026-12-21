#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x0104fcb2
void FaceFeatureButton::Cleanup()
{
    delete feature;
    feature = 0;
    if (button)
    {
        button->DeleteSelf();
        button = 0;
    }
    delete checkBox;
    checkBox = 0;
    if (node)
    {
        node->DeleteSelf();
        node = 0;
    }
}
// FUNCTION: PURBLEPLACE 0x0104fcfc
bool FaceFeatureButton::SetFeature(FaceFeature* feature)
{
    Log(0x100000u, L"FaceFeatureButton::SetFeature()::take_pFeature == %u", feature);
    if (!feature)
    {
        Log(0x40001u, L"FaceFeatureButton::SetFeature(): Null FaceFeature assigned");
        Cleanup();
        return false;
    }
    if (this->feature)
        delete this->feature;
    this->feature = feature;
    return true;
}
// FUNCTION: PURBLEPLACE 0x0104fd53
__declspec(noinline) void FaceFeatureButton::ResetAnims()
{
    button->StopAnimation(fadeInAnimation);
    button->StopAnimation(fadeOutAnimation);
    button->SetAnimationTime(fadeInAnimation, 0.0f);
    button->SetAnimationTime(fadeOutAnimation, 0.0f);
    button->SetAlpha(255);
}

void D3DXTex::CCodecYUV::QuantizeColorKey() {}

// FUNCTION: PURBLEPLACE 0x0104fd9f
void FaceFeatureButton::SetGhost(bool ghost, bool animate)
{
    ghosted = ghost;
    if (animate == true)
    {
        button->StopAnimation(fadeInAnimation);
        button->StopAnimation(fadeOutAnimation);
        if (ghost != true)
            button->SetAnimationTime(fadeInAnimation, 1.0f);
        button->Update(0.0f);
    }
    else if (ghost == true)
    {
        button->StopAnimation(fadeInAnimation);
        button->SetAnimationTime(fadeOutAnimation, 0.0f);
        button->ResumeAnimation(fadeOutAnimation);
    }
    else
    {
        button->StopAnimation(fadeOutAnimation);
        button->SetAnimationTime(fadeInAnimation, 0.0f);
        button->ResumeAnimation(fadeInAnimation);
    }
}

// FUNCTION: PURBLEPLACE 0x0104fe3c
__declspec(noinline) bool FaceFeatureButton::GetIsGhosted()
{
    return ghosted;
}
// FUNCTION: PURBLEPLACE 0x0104fe40
void FaceFeatureButton::SetEnabled(bool value)
{
    enabled = value;
    node->SetVisible(value);
    if (!value)
        checkBox->SetState(0);
}

// FUNCTION: PURBLEPLACE 0x0104fe6c
__declspec(noinline) bool FaceFeatureButton::GetEnabled()
{
    return enabled;
}
// FUNCTION: PURBLEPLACE 0x0104fe70
void FaceFeatureButton::SetLocked(bool value)
{
    locked = value;
    button->interactive = !value;
    checkBox->control->interactive = !value;
    unsigned int role = button->GetAccessRole();
    button->SetAccessible(!value, role);
    NodeBase* control = checkBox->control;
    control->SetAccessible(!value, button->GetAccessRole());
}

// FUNCTION: PURBLEPLACE 0x0104fec4
__declspec(noinline) bool FaceFeatureButton::GetIsLocked()
{
    return locked;
}
// FUNCTION: PURBLEPLACE 0x0104fec8
__declspec(noinline) void FaceFeatureButton::SetCheckBoxState(int state)
{
    checkBox->SetState(state);
}

// FUNCTION: PURBLEPLACE 0x0104fed6
__declspec(noinline) int FaceFeatureButton::GetCheckBoxState()
{
    return checkBox->GetState();
}

// FUNCTION: PURBLEPLACE 0x0104fede
void FaceFeatureButton::OnClicked()
{
    Log(0x100000u, L"FaceFeatureButton::OnClicked()");
    g_pBuildAPurbleGame->SetHasGameStarted(true);
    g_pBuildAPurbleGame->OnSetFeature(feature);
}
// FUNCTION: PURBLEPLACE 0x0104ff11
void FaceFeatureButton::HandleEvent(Event* event)
{
    if (g_pBuildAPurbleGame->state != 2)
        return;
    switch (event->type)
    {
    case Event::ButtonClick:
    {
        FaceFeature* featurePtr = feature;
        bool isMarked = g_pBuildAPurbleGame->featureSet->IsFeatureMarked(featurePtr->featureType,
                                                                         static_cast<int>(featurePtr->color));
        if (isMarked)
        {
            int state = checkBox->GetState();
            if (state == 3)
                g_pBuildAPurbleGame->tipManager->OnWrongLockedFeatureClicked(featurePtr);
            else
                g_pBuildAPurbleGame->tipManager->OnRightLockedFeatureClicked(featurePtr);
        }
        else
        {
            bool isGhosted = ghosted;
            if (isGhosted || locked || isMarked)
            {
                if (isGhosted && !locked && !isMarked &&
                    static_cast<int>(featurePtr->color) ==
                        g_pBuildAPurbleGame->winFace->GetFeatureColor(featurePtr->featureType))
                {
                    g_pBuildAPurbleGame->tipManager->ShowAlreadySelectedTip();
                }
            }
            else
            {
                OnClicked();
            }
        }
        return;
    }
    case Event::MouseRelease:
    {
        if (!locked)
        {
            Event_Mouse* mouse = static_cast<Event_Mouse*>(event);
            int buttonId = mouse->button;
            bool rightClick = buttonId == 1 || (!buttonId && g_pBuildAPurbleGame->controlHeld == true);
            if (mouse->sender == button && rightClick)
                checkBox->OnRightClicked();
        }
        return;
    }
    case Event::FocusGetNextTabNode:
    {
        NodeBase* top = g_pBuildAPurbleGame->exitGameButton;
        NodeBase* target = g_pBuildAPurbleGame->guessButton->button;
        NodeBase* lock = g_pBuildAPurbleGame->lockNode;
        Event_FocusGetNextTabNode* tabEvent = static_cast<Event_FocusGetNextTabNode*>(event);
        if (tabEvent->shiftHeld == true)
        {
            target = top;
            if (!top)
                target = lock;
        }
        tabEvent->tabIndex = target->GetTabIndex();
        return;
    }
    case Event::FocusGetNodeAtDir:
    {
        FaceFeature* featurePtr = feature;
        int featureIndex = featurePtr->featureType;
        int colorIndex = static_cast<int>(featurePtr->color);
        unsigned int tabIndex = static_cast<unsigned int>(-1);
        FaceFeatureButton* featureButton = 0;
        NodeBase* focusNode = 0;
        unsigned int difficulty = g_pBuildAPurbleGame->GetGameDifficulty();
        Event_FocusGetNodeAtDir* focusEvent = static_cast<Event_FocusGetNodeAtDir*>(event);
        int direction = focusEvent->direction;
        bool overflowed = false;
        if (!direction)
        {
            if (checkBox->GetState() && difficulty)
            {
                focusNode = checkBox->control;
            }
            else
            {
                while (featureIndex < 5)
                {
                    featureButton = g_pBuildAPurbleGame->featureSet->GetFeatureButton(++featureIndex, colorIndex);
                    if (featureButton)
                    {
                        if (featureButton->locked)
                            break;
                        focusNode = featureButton->button;
                        break;
                    }
                }
            }
        }
        else if (direction == 1)
        {
            do
            {
                if (featureIndex < 0)
                    break;
                featureButton = g_pBuildAPurbleGame->featureSet->GetFeatureButton(--featureIndex, colorIndex);
                if (featureButton)
                {
                    if (featureButton->checkBox->GetState() && difficulty)
                        focusNode = featureButton->checkBox->control;
                    else
                        focusNode = featureButton->button;
                }
                else
                {
                    featureButton = 0;
                }
            } while (!featureButton);
            if (!featureButton && Engine_IsMediaCenter())
            {
                g_pBuildAPurbleGame->featureSet->returnFocus = this;
                tabIndex = g_pBuildAPurbleGame->exitGameButton->GetTabIndex();
                focusEvent->tabIndex = static_cast<int>(tabIndex);
                return;
            }
        }
        else if (direction == 2)
        {
            while (colorIndex >= 0)
            {
                featureButton = g_pBuildAPurbleGame->featureSet->GetFeatureButton(featureIndex, --colorIndex);
                if (featureButton)
                {
                    focusNode = featureButton->button;
                    break;
                }
            }
            if (colorIndex < 0)
            {
                overflowed = true;
                g_pBuildAPurbleGame->featureSet->returnFocus = this;
                NodeBase* guessNode = g_pBuildAPurbleGame->guessButton->button;
                tabIndex = guessNode->GetTabIndex();
            }
        }
        else if (direction == 3)
        {
            while (colorIndex < 5)
            {
                featureButton = g_pBuildAPurbleGame->featureSet->GetFeatureButton(featureIndex, ++colorIndex);
                if (featureButton)
                {
                    focusNode = featureButton->button;
                    break;
                }
            }
        }
        if (!overflowed)
        {
            if (featureIndex >= 0)
            {
                int numColors = static_cast<int>(g_pBuildAPurbleGame->featureSet->counts[1]);
                if (colorIndex >= numColors)
                {
                    int j = 0;
                    while ((!featureButton || featureButton->ghosted) && j < 5)
                    {
                        featureButton = g_pBuildAPurbleGame->featureSet->GetFeatureButton(featureIndex, j);
                        if (featureButton)
                        {
                            if (!featureButton->locked)
                            {
                                featureButton = g_pBuildAPurbleGame->featureSet->GetFeatureButton(featureIndex, j);
                                if (featureButton)
                                    focusNode = featureButton->button;
                            }
                        }
                        ++j;
                    }
                }
                else if (featureIndex < 5)
                {
                    NodeButton* historyNode = g_pBuildAPurbleGame->guessHistory->nextButton;
                    if (historyNode->interactive == true)
                        tabIndex = historyNode->GetTabIndex();
                }
            }
            else
            {
                g_pBuildAPurbleGame->featureSet->returnFocus = this;
                NodeBase* guessNode = g_pBuildAPurbleGame->guessButton->button;
                tabIndex = guessNode->GetTabIndex();
            }
        }
        if (static_cast<unsigned int>(colorIndex) <= 4 && static_cast<unsigned int>(featureIndex) <= 4 && focusNode)
            tabIndex = focusNode->GetTabIndex();
        focusEvent->tabIndex = static_cast<int>(tabIndex);
        return;
    }
    default:
        return;
    }
}
// FUNCTION: PURBLEPLACE 0x01050244
bool FaceFeatureButton::FromXml(const XmlNode* node)
{
    if (!node)
    {
        Log(0x100000u, L"FaceFeatureButton::ToXml() - Malformed parent node");
        return false;
    }
    bool isEnabled = node->GetXmlBool(L"/Enabled", false);
    unsigned int state = node->GetXmlUInt(L"/CheckBoxState", 0xffffffffu);
    if (state > 3)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::FromXml", L"Invalid check box state.");
        return false;
    }
    bool isGhosted = node->GetXmlBool(L"/Ghosted", false);
    SetEnabled(isEnabled);
    SetGhost(isGhosted, true);
    checkBox->SetState(static_cast<int>(state));
    return true;
}

// FUNCTION: PURBLEPLACE 0x010502ed
bool FaceFeatureButton::ToXml(XmlNode* node)
{
    if (!node)
    {
        Log(0x100000u, L"FaceFeatureButton::ToXml() - Malformed parent node");
        return false;
    }
    XmlNode* featureNode = SerializableData::AppendEmptyNode(node, L"Feature");
    if (!featureNode)
    {
        Log(0x40001u, L"FaceFeatureButton::ToXml() - Failed to create the root for the <Feature> node.");
        return false;
    }
    if (!SerializableData::AppendUInt(featureNode, SettingsXml::versionKey,
                                      static_cast<unsigned int>(feature->version)))
    {
        Log(0x40001u, L"FaceFeatureButton::ToXml() - Failed to create the version node.");
        return false;
    }
    if (!SerializableData::AppendBool(featureNode, L"Enabled", enabled))
    {
        Log(0x40001u, L"FaceFeatureButton::ToXml() - Failed to create the enabled flag node.");
        return false;
    }
    int state = checkBox->GetState();
    if (!SerializableData::AppendInt(featureNode, L"CheckBoxState", state))
    {
        Log(0x40001u, L"FaceFeatureButton::ToXml() - Failed to create the check box state node.");
        return false;
    }
    if (!SerializableData::AppendBool(featureNode, L"Ghosted", ghosted))
    {
        Log(0x40001u, L"FaceFeatureButton::ToXml() - Failed to create the ghosted flag node.");
        return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01050422
bool FaceFeatureButton::Init(const XmlNode* node, NodeBase* parent)
{
    if (!node || !parent)
        return false;
    hasWinAnimation = node->GetXmlBool(L"/HasWinAnim", false);
    this->node = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!this->node)
    {
        Log(0x40001u, L"FaceFeatureButton::Init(): Failed to create the container");
        Cleanup();
        return false;
    }
    button = PurblePlaceUILoader::LoadButton(node, this->node);
    if (!button)
    {
        Log(0x40001u, L"FaceFeatureButton::Init(): Failed to load the NodeButton");
        Cleanup();
        return false;
    }
    button->SetAccessDefaultAction(L"|55380|Accessibility|Apply Feature");
    button->handlesDirectionalFocus = true;
    button->tabStop = true;
    button->AddListener(static_cast<IEventListener*>(this));
    checkBox = new FaceFeatureCheckBox();
    if (!checkBox)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init", L"Unable to create face feature check box");
        Cleanup();
        return false;
    }
    if (!checkBox->Init(node, this))
    {
        Log(0x40001u, L"FaceFeatureButton::Init() - Failed to initialize the check box");
        Cleanup();
        return false;
    }
    wchar_t destination[128] = {0};
    if (node->GetXmlString(destination, 0x80u, L"/FadeInAnimation") == true)
    {
        unsigned int state = ResourceAnimation::Create(destination, static_cast<unsigned int>(wcslen(destination)) + 1);
        if (!state)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init",
                L"Unable to load the fade in animation");
            Cleanup();
            return false;
        }
        fadeInAnimation = button->AddAnimation(state, false);
        if (!fadeInAnimation)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init",
                L"Unable to attach fade in animation to feature");
            Cleanup();
            return false;
        }
        button->StopAnimation(fadeInAnimation);
    }
    if (node->GetXmlString(destination, 0x80u, L"/FadeOutAnimation") == true)
    {
        unsigned int state = ResourceAnimation::Create(destination, static_cast<unsigned int>(wcslen(destination)) + 1);
        if (!state)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init",
                L"Unable to load the fade out animation");
            Cleanup();
            return false;
        }
        fadeOutAnimation = button->AddAnimation(state, false);
        if (!fadeOutAnimation)
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init",
                L"Unable to attach fade out animation to feature");
            Cleanup();
            return false;
        }
        button->StopAnimation(fadeOutAnimation);
    }
    SetEnabled(false);
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105255a
void GuessButton::Cleanup()
{
    Log(0x40000u, L"FaceFeatureButton::Cleanup()");
    if (graphic)
    {
        graphic->DeleteSelf();
        graphic = 0;
    }
    if (button)
    {
        button->DeleteSelf();
        button = 0;
    }
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x010525a9
void GuessButton::SetTimerEnabled(bool enabled)
{
    Log(0x40000u, L"FaceFeatureButton::SetTimerEnabled()::bFlag == %d", enabled);
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
    if (enabled == true)
    {
        timerEvent = g_pPurblePlaceManager->CreateTimerEvent(static_cast<IEventListener*>(this), idleDelay);
    }
    else
    {
        NodeBase* node = graphic;
        node->SetAnimationTime(animation, 0.0f);
        node->StopAnimation(animation);
        node->SetVisible(false);
        button->SetAlpha(255);
    }
}

// FUNCTION: PURBLEPLACE 0x01052634
void GuessButton::OnClicked()
{
    Log(0x100000u, L"FaceFeatureButton::OnClicked()");
    GameAudio::PlaySoundProto(0, false, 0);
    g_pBuildAPurbleGame->MakeGuess();
    SetTimerEnabled(false);
    SetTimerEnabled(true);
}

// FUNCTION: PURBLEPLACE 0x01052674
void GuessButton::OnIdleTimerFired()
{
    Log(0x40000u, L"FaceFeatureButton::OnIdleTimerFired()");
    if (g_pBuildAPurbleGame->featureSet->AreAllFeaturesSelected())
    {
        if (g_pPurblePlaceManager->settings->GetPlayAnimations())
        {
            button->SetAlpha(0);
            (graphic)->SetVisible(true);
            (graphic)->ResumeAnimation(animation);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x010526cd
void GuessButton::OnIdleAnimationDone()
{
    Log(0x40000u, L"FaceFeatureButton::OnIdleAnimationDone()");
    button->SetAlpha(255);
    (graphic)->SetVisible(false);
}
