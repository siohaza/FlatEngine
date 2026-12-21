#include "widgets_internal.h"

void Tool::OnAnimationFrame(Event_AnimationFrame* event) {}

void Tool::PlayRemoveToolAnimation(int value)
{
    (void)value;
}

void Tool::FinishRemoveTool() {}

void Tool::OnAnimationComplete(Event_AnimationComplete* event)
{
    (void)event;
}

void Tool::OnAnimationInt(Event_AnimationInt* event)
{
    (void)event;
}

void Tool::OnTimer(Event_Timer* event)
{
    (void)event;
}

// FUNCTION: PURBLEPLACE 0x01058176
void Tool::PlayHighlightAnimation()
{
    (static_cast<NodeBase*>(highlight))->ResumeAnimation(highlightAnimation);
}

// FUNCTION: PURBLEPLACE 0x01058182
void Tool::StopHighlightAnimation()
{
    if (highlight)
    {
        (highlight)->SetAlpha(0);
        (static_cast<NodeBase*>(highlight))->StopAnimation(highlightAnimation);
    }
}

// FUNCTION: PURBLEPLACE 0x010581a2
void Tool::CompleteTool()
{
    if (phase == Idle)
        return;
    ResetToolAnimation();
    if (phase == Removing)
    {
        FinishRemoveTool();
        phase = Replacing;
    }
    if (phase == Replacing || phase == Adding)
    {
        FinishAddTool();
        phase = Idle;
    }
}

// FUNCTION: PURBLEPLACE 0x010581e0
void Tool::ResetTool()
{
    ResetToolAnimation();
    if (phase != Idle)
        g_pComfyCakesGame->conveyor->RemoveBeltLock();
    phase = Idle;
    busy = false;
}

// FUNCTION: PURBLEPLACE 0x0105820a
void Tool::SetBeltPosition(int position)
{
    beltPosition = position;
}

// FUNCTION: PURBLEPLACE 0x01058219
void Tool::HandleEvent(Event* event)
{
    if (!event)
        return;
    int type = event->type;
    if (type == Event::AnimationFrame)
    {
        OnAnimationFrame(static_cast<Event_AnimationFrame*>(event));
    }
    else if (type == Event::AnimationComplete)
    {
        if (event->sender == highlight)
            PlayHighlightAnimation();
        else
            OnAnimationComplete(static_cast<Event_AnimationComplete*>(event));
    }
    else if (type == Event::AnimationInt)
    {
        OnAnimationInt(static_cast<Event_AnimationInt*>(event));
    }
    else if (type == Event::Timer)
    {
        OnTimer(static_cast<Event_Timer*>(event));
    }
}

// FUNCTION: PURBLEPLACE 0x0105827c
void Tool::SetXPos(int x)
{
    xPos = x;
    node->SetPosition(x, node->y);
}

// FUNCTION: PURBLEPLACE 0x01058297
void Tool::SetYPos(int y)
{
    yPos = y;
    node->SetPosition(node->x, y);
}

int Tool::GetXPos()
{
    return xPos;
}

int Tool::GetYPos()
{
    return yPos;
}

// FUNCTION: PURBLEPLACE 0x010582b2
Cake* Tool::GetCakeUnderTool()
{
    return g_pComfyCakesGame->GetCake(beltPosition);
}
// FUNCTION: PURBLEPLACE 0x0105832e
void Tool::UseTool(int type)
{
    if (busy)
        return;
    Log(0x2000000u, L"Tool::UseTool()::iType == %d", type);
    ++g_pComfyCakesGame->stats->movesMade;
    StopHighlightAnimation();
    Cake* cake = GetCakeUnderTool();
    if (!cake || (!cake->CanAddLayer(station, type) && !cake->CanRemoveAndAddLayer(station, type)))
    {
        GameAudio::PlaySoundProto(0x10, false, 0);
        GameAudio::PlaySoundProto(3, false, 0);
        machine->ResumeAnimation(shakeAnimation);
        if (!cake && station == 1 && g_pPurblePlaceManager->settings->showTips)
            g_pComfyCakesGame->tipManager->ShowSimpleTip(machine, L"NeedWaxPaper", 0, 0, false);
        return;
    }

    g_pComfyCakesGame->conveyor->AddBeltLock();
    busy = true;
    previousType = selectedType;
    selectedType = type;
    const bool replace = cake->CanRemoveAndAddLayer(station, type);
    if (replace)
        PlayRemoveToolAnimation(type);
    else
        PlayAddToolAnimation(type);
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
        CompleteTool();

    ComfyCakesRoundData* round = g_pComfyCakesGame->stats;
    if (!replace && round->startPending)
    {
        round->startPending = false;
        round->timeAttackNewCakeTimerLocked = false;
    }
}

// FUNCTION: PURBLEPLACE 0x0105848f
void Tool::FinishAddTool()
{
    GetCakeUnderTool()->AddLayer(station, selectedType);
    g_pComfyCakesGame->OnToolUsed(beltPosition, station, selectedType);
    busy = false;
    g_pComfyCakesGame->conveyor->RemoveBeltLock();
}

// FUNCTION: PURBLEPLACE 0x010584cf
__declspec(noinline) void Tool::SetAccessibility(bool accessible)
{
    for (unsigned int i = 0; i < buttons.count; ++i)
    {
        NodeBase* button = buttons.data[i]->button;
        button->SetAccessible(accessible, button->GetAccessRole());
    }
}

// FUNCTION: PURBLEPLACE 0x0105850e
void Tool::Cleanup()
{
    if (auxiliaryNode)
    {
        auxiliaryNode->DeleteSelf();
        auxiliaryNode = 0;
    }
    for (unsigned int i = 0; i < buttons.count; ++i)
        delete buttons.data[i];
    buttons.RemoveAll();
    buttons.FreeExtra();
    if (highlight)
    {
        highlight->DeleteSelf();
        highlight = 0;
    }
    if (node)
    {
        node->DeleteSelf();
        node = 0;
        machine = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x010585c2
bool Tool::Init(const XmlNode* description, NodeBase* parent)
{
    Log(0x2000000u, L"Tool::Init()::pXML == %p", description);
    Log(0x2000000u, L"Tool::Init()::pParent == %p", parent);
    node = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!node)
    {
        Log(0x400001u, L"Tool::Init() - Failed to create the tool container.");
        Cleanup();
        return false;
    }
    unsigned int buttonWidth = description->GetXmlUInt(L"/ButtonAreaWidth", 0);
    node->SetSize(buttonWidth, node->height);
    unsigned int buttonHeight = description->GetXmlUInt(L"/ButtonAreaHeight", 0);
    node->SetSize(node->width, buttonHeight);
    machine = NodeBase::CreateFromType(ConUI::baseNodeType, node, true);
    if (!machine)
    {
        Log(0x400001u, L"Tool::Init() - Failed to create the machine container.");
        Cleanup();
        return false;
    }
    unsigned int state = ResourceAnimation::Create(L"UI\\ComfyCakes\\Machines\\MachineUnusableShakeAnim.xml", 0x34u);
    if (!state)
    {
        Log(0x400001u, L"Tool::Init() - Failed to create the animation.");
        Cleanup();
        return false;
    }
    unsigned int machineAnim = machine->AddAnimation(state, false);
    shakeAnimation = machineAnim;
    machine->StopAnimation(machineAnim);
    station = description->GetXmlInt(L"/Station", -1);
    if (station == -1)
    {
        Log(0x400001u, L"Tool::Init() - Failed to get the station ID.");
        Cleanup();
        return false;
    }
    const XmlNode* highlightNode = description->XPathElementSearchSingle(L"/HighlightSprite");
    if (!highlightNode)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the highlight sprite xml.");
        Cleanup();
        return false;
    }
    highlight = PurblePlaceUILoader::LoadGraphic(highlightNode, node, 0);
    if (!highlight)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the highlight sprite graphic.");
        Cleanup();
        return false;
    }
    highlight->AddListener(this);
    highlight->SetAlpha(0);
    highlight->hitTestEnabled = false;
    highlight->SetAccessible(false, 0x28u);
    const XmlNode* highlightAnimNode = description->XPathElementSearchSingle(L"/HighlightAnim");
    if (!highlightAnimNode)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the highlight animaton xml.");
        Cleanup();
        return false;
    }
    wchar_t animationName[128];
    if (!highlightAnimNode->GetNodeValue(animationName, 0x80u))
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to get the highlight animation node value.");
        Cleanup();
        return false;
    }
    state = ResourceAnimation::Create(animationName, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to create the animation.");
        Cleanup();
        return false;
    }
    unsigned int highlightAnim = highlight->AddAnimation(state, false);
    highlightAnimation = highlightAnim;
    highlight->StopAnimation(highlightAnim);
    const XmlNode* arrayNode = description->XPathElementSearchSingle(L"/Array");
    if (!arrayNode)
    {
        Log(0x400001u, L"Tool::Init() - Failed to load the array of buttons.");
        Cleanup();
        return false;
    }
    wchar_t* arrayName = arrayNode->XPathAttributeSearchSingle(L"/@Name");
    if (!arrayName || wcscmp(arrayName, L"Buttons") != 0)
    {
        delete[] arrayName;
        node->SetVisible(false);
        return true;
    }
    delete[] arrayName;
    unsigned int childCount = arrayNode->GetChildCount();
    if (!childCount)
    {
        node->SetVisible(false);
        return true;
    }
    for (unsigned int i = 0; i < childCount; ++i)
    {
        const XmlNode* child = arrayNode->GetChild(i);
        if (!child->MatchName(L"ButtonTool"))
            continue;
        ButtonTool* buttonTool = ComfyCakesUILoader::LoadButtonTool(child, node);
        if (!buttonTool)
        {
            Log(0x400001u, L"Tool::Init() - Failed to load up the tool button.");
            Cleanup();
            return false;
        }
        buttonTool->tool = this;
        NodeBase* buttonNode = buttonTool->button;
        buttonNode->AddListener(g_pComfyCakesGame);
        buttonNode->handlesDirectionalFocus = true;
        buttonNode->tabStop = true;
        buttons.Add(buttonTool);
    }
    node->SetVisible(false);
    return true;
}
