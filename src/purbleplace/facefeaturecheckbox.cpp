#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x0105c18f
void FaceFeatureCheckBox::Cleanup()
{
    owner = 0;
    if (checkmark)
    {
        checkmark->DeleteSelf();
        checkmark = 0;
    }
    if (cross)
    {
        cross->DeleteSelf();
        cross = 0;
    }
    if (highlight)
    {
        highlight->DeleteSelf();
        highlight = 0;
    }
    if (control)
    {
        control->DeleteSelf();
        control = 0;
    }
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}

__declspec(noinline) int FaceFeatureCheckBox::GetState()
{
    return state;
}

static __forceinline void SetMarkName(FaceFeatureCheckBox& box, const wchar_t* mark)
{
    wchar_t* label = LocalizeMessage(box.name);
    wchar_t* suffix = LocalizeMessage(mark);
    unsigned int length = wcslen(label) + wcslen(suffix) + 1;
    if (length)
    {
        wchar_t* text = new wchar_t[length];
        if (text)
            swprintf_s(text, length, L"%s%s", label, suffix);
        box.control->SetAccessName(text);
        delete[] text;
    }
    LocalFree(suffix);
    LocalFree(label);
}

// FUNCTION: PURBLEPLACE 0x0105c1e8
void FaceFeatureCheckBox::SetState(int newState)
{
    if (state < 0 || state > 3)
    {
        Log(0x40001u, L"FaceFeatureCheckBox::SetState() - Invalid state: %d", newState);
        return;
    }
    state = newState;
    highlight->SetVisible(false);
    switch (state)
    {
    case 0:
        container->SetVisible(false);
        control->SetAccessName(name);
        break;
    case 1:
        container->SetVisible(true);
        checkmark->SetVisible(false);
        cross->SetVisible(false);
        control->SetAccessName(name);
        break;
    case 2:
        container->SetVisible(true);
        checkmark->SetVisible(true);
        cross->SetVisible(false);
        SetMarkName(*this, L"|44046|FeatureCheckBox| - Green Checkmark// The state of this feature check box button.");
        break;
    case 3:
        container->SetVisible(true);
        checkmark->SetVisible(false);
        cross->SetVisible(true);
        SetMarkName(*this, L"|62635|FeatureCheckBox| - Red X// The state of the feature check box.");
        break;
    }
    if (owner->GetEnabled() && state != 0)
        control->SetAccessible(true, 0x2b);
    else
        control->SetAccessible(false, 0x2b);
}

__declspec(noinline) unsigned int ResourceWav::GetDeviceSize()
{
    return 0;
}

// FUNCTION: PURBLEPLACE 0x0105c3bf
void FaceFeatureCheckBox::SetHilight(bool hilight)
{
    if (hilight == true)
    {
        highlight->SetVisible(true);
        highlight->SetAnimationTime(highlightAnimation, 0.0f);
        highlight->ResumeAnimation(highlightAnimation);
    }
    else
    {
        highlight->StopAnimation(highlightAnimation);
        highlight->SetVisible(false);
    }
}

// FUNCTION: PURBLEPLACE 0x0105c40c
void FaceFeatureCheckBox::OnLeftClicked()
{
    if (owner->GetIsLocked() != true && g_pBuildAPurbleGame->gameSettings->gameDifficulty)
    {
        g_pBuildAPurbleGame->SetHasGameStarted(true);
        highlight->SetVisible(false);
        int state = this->state;
        switch (state)
        {
        case 1:
            SetState(3);
            break;
        case 2:
            SetState(1);
            break;
        case 3:
            SetState(2);
            break;
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0105c45c
void FaceFeatureCheckBox::OnRightClicked()
{
    if (owner->GetIsLocked() != true && g_pBuildAPurbleGame->gameSettings->gameDifficulty)
    {
        g_pBuildAPurbleGame->SetHasGameStarted(true);
        highlight->SetVisible(false);
        int state = this->state;
        switch (state)
        {
        case 1:
            SetState(2);
            break;
        case 2:
            SetState(3);
            break;
        case 3:
            SetState(1);
            break;
        }
    }
}
// FUNCTION: PURBLEPLACE 0x0105c4ac
void FaceFeatureCheckBox::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case Event::ButtonClick:
        OnLeftClicked();
        break;
    case Event::MouseRelease:
        if (static_cast<Event_Mouse*>(event)->button == 1)
            OnRightClicked();

    case Event::FocusGot:
        highlight->SetVisible(false);
        break;
    case Event::FocusGetNextTabNode:
    {
        Event_FocusGetNextTabNode* tab = static_cast<Event_FocusGetNextTabNode*>(event);
        NodeBase* guess = g_pBuildAPurbleGame->guessButton->button;
        NodeBase* exitButton = g_pBuildAPurbleGame->exitGameButton;
        NodeBase* lockButton = g_pBuildAPurbleGame->lockNode;
        NodeBase* target = tab->shiftHeld == true ? (exitButton ? exitButton : lockButton) : guess;
        tab->tabIndex = target->GetTabIndex();
        break;
    }
    case Event::FocusGetNodeAtDir:
    {
        Event_FocusGetNodeAtDir* move = static_cast<Event_FocusGetNodeAtDir*>(event);
        int feature = owner->feature->featureType;
        int color = owner->feature->color;
        unsigned int index = static_cast<unsigned int>(-1);
        FaceFeatureButton* candidate = 0;
        NodeBase* target = 0;
        if (move->direction == Event_FocusGetNodeAtDir::Down)
        {
            do
            {
                if (feature >= 5)
                    break;
                candidate = g_pBuildAPurbleGame->featureSet->GetFeatureButton(++feature, color);
                if (candidate)
                    target = candidate->button;
            } while (!target);
        }
        else if (move->direction == Event_FocusGetNodeAtDir::Up)
        {
            candidate = g_pBuildAPurbleGame->featureSet->GetFeatureButton(feature, color);
            if (candidate)
            {
                target = candidate->button;
            }
            else
            {
                do
                {
                    if (feature < 0)
                        break;
                    candidate = g_pBuildAPurbleGame->featureSet->GetFeatureButton(--feature, color);
                    if (candidate)
                        target = candidate->button;
                } while (!target);
            }
        }
        else if (move->direction == Event_FocusGetNodeAtDir::Left)
        {
            do
            {
                if (color < 0)
                    break;
                candidate = g_pBuildAPurbleGame->featureSet->GetFeatureButton(feature, --color);
                if (candidate && candidate->GetCheckBoxState())
                    target = candidate->checkBox->control;
            } while (!target);
        }
        else if (move->direction == Event_FocusGetNodeAtDir::Right)
        {
            do
            {
                if (color >= 5)
                    break;
                candidate = g_pBuildAPurbleGame->featureSet->GetFeatureButton(feature, ++color);
                if (candidate && candidate->GetCheckBoxState())
                    target = candidate->checkBox->control;
            } while (!target);
        }

        if (color < 0)
        {
            g_pBuildAPurbleGame->featureSet->returnFocus = owner;
            index = g_pBuildAPurbleGame->guessButton->button->GetTabIndex();
        }
        else if (color >= static_cast<int>(g_pBuildAPurbleGame->featureSet->counts[1]))
        {
            for (color = 0; !candidate && color < 5; ++color)
            {
                candidate = g_pBuildAPurbleGame->featureSet->GetFeatureButton(feature, color);
                if (candidate && candidate->GetEnabled() == true)
                {
                    candidate = g_pBuildAPurbleGame->featureSet->GetFeatureButton(feature, color);
                    if (candidate)
                        target = candidate->checkBox->control;
                }
            }
        }
        else if (feature >= 5)
        {
            NodeButton* next = g_pBuildAPurbleGame->guessHistory->nextButton;
            if (next->interactive == true)
                index = next->GetTabIndex();
        }
        if (target)
            index = target->GetTabIndex();
        move->tabIndex = index;
        break;
    }
    }
}
// FUNCTION: PURBLEPLACE 0x0105c77c
bool FaceFeatureCheckBox::Init(const XmlNode* node, FaceFeatureButton* button)
{
    wchar_t description[128] = L"";
    owner = button;
    NodeBase* parent = button->node;
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!container)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureCheckBox::Init", L"Unable to create the main container");
        Cleanup();
        return false;
    }
    container->SetSize(0, container->height);
    container->SetSize(container->width, 0);
    container->interactive = false;
    int x = node->GetXmlInt(L"/CheckBoxX", 0);
    container->SetPosition(x, container->y);
    int y = node->GetXmlInt(L"/CheckBoxY", 20);
    container->SetPosition(container->x, y);
    control = NodeBase::Create(L"UI/BuildAPurble/Cabinet/Checkbox.xml", container);
    if (!control)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init()", L"Failed to load the check box button");
        Cleanup();
        return false;
    }
    highlight = NodeBase::Create(L"UI/BuildAPurble/Cabinet/CheckBoxHilight.xml", container);
    if (!highlight)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init()", L"Failed to load the highlight sprite");
        Cleanup();
        return false;
    }
    highlight->SetVisible(false);
    highlight->interactive = false;
    unsigned int state = ResourceAnimation::Create(L"UI/BuildAPurble/Cabinet/CheckBoxFlash.xml", 0x2Au);
    if (!state)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureCheckBox::Init",
            L"Unable to load the flash animation animation");
        Cleanup();
        return false;
    }
    unsigned int anim = highlight->AddAnimation(state, false);
    highlightAnimation = anim;
    highlight->StopAnimation(anim);
    control->AddListener(this);
    control->handlesDirectionalFocus = true;
    control->tabStop = true;
    checkmark = NodeBase::Create(L"UI/BuildAPurble/Cabinet/GreenCheck.xml", container);
    if (!checkmark)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init()", L"Failed to load the green check sprite");
        Cleanup();
        return false;
    }
    checkmark->interactive = false;
    cross = NodeBase::Create(L"UI/BuildAPurble/Cabinet/RedX.xml", container);
    if (!cross)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureButton::Init()", L"Failed to load the red X sprite");
        Cleanup();
        return false;
    }
    cross->interactive = false;
    if (!node->GetXmlString(name, 0x80u, L"/CheckBoxAccessName"))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureCheckBox::Init",
            L"Missing the check box accessibility name");
        Cleanup();
        return false;
    }
    control->SetAccessName(name);
    if (!node->GetXmlString(description, 0x80u, L"/CheckBoxAccessDesc"))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"FaceFeatureCheckBox::Init",
            L"Missing the check box accessibility description");
        Cleanup();
        return false;
    }
    control->SetAccessDescription(description);
    control->SetAccessDefaultAction(L"|48319|Accessibility|Tag Feature");
    control->SetAccessible(false, 0x2Bu);
    SetState(0);
    return true;
}
