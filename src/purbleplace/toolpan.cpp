#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x0105aa38
void ToolPan::Cleanup()
{
    unsigned int event = timerEvent;
    if (event)
        g_pPurblePlaceManager->DeleteTimedEvent(event);
    timerEvent = 0;
}

// FUNCTION: PURBLEPLACE 0x0105aa56
void ToolPan::ResetToolAnimation()
{
    pan->StopAnimation(panAnimation);
    pan->SetAnimationTime(panAnimation, 0.0f);
    pan->SetAnimation(0, true, true);
    pan->SetVisible(false);
    if (pan->parent != machine)
        machine->ImportNode(pan);
    dispenser->StopAnimation(dispenseAnimation);
    dispenser->SetAnimationTime(dispenseAnimation, 0.0f);
    dispenser->SetAnimation(0, true, true);
    Cleanup();
}

// FUNCTION: PURBLEPLACE 0x0105aae8
void ToolPan::PlayAddToolAnimation(int value)
{
    pendingType = value;
    phase = phase == Removing ? Replacing : Adding;
    dispenser->SetAnimationReverse(dispenseAnimation, false);
    dispenser->ResumeAnimation(dispenseAnimation);
    GameAudio::PlaySoundProto(0x1e, false, 0);
}

// FUNCTION: PURBLEPLACE 0x0105ab2e
void ToolPan::PlayRemoveToolAnimation(int value)
{
    pendingType = value;
    phase = Removing;
    dispenser->SetCurrentFrame(dispenser->GetCurrentMaxFrames() - 1);
    dispenser->SetAnimationTimeToEnd(dispenseAnimation);
    dispenser->SetAnimationReverse(dispenseAnimation, true);
    dispenser->ResumeAnimation(dispenseAnimation);
}

// FUNCTION: PURBLEPLACE 0x0105ab7d
void ToolPan::FinishRemoveTool()
{
    GetCakeUnderTool()->DeleteTopLayer();
}

// FUNCTION: PURBLEPLACE 0x0105ab89
void ToolPan::OnAnimationComplete(Event_AnimationComplete* event)
{
    if (event->animationId == panAnimation)
    {
        pan->SetVisible(false);
        machine->ImportNode(pan);
        if (phase == Adding || phase == Replacing)
        {
            FinishAddTool();
            phase = Idle;
        }
        else if (phase == Removing)
        {
            FinishRemoveTool();
            PlayAddToolAnimation(pendingType);
        }
    }
    if (event->animationId == dispenseAnimation)
        dispenser->SetCurrentFrame(0);
}

// FUNCTION: PURBLEPLACE 0x0105abfd
void ToolPan::OnAnimationInt(Event_AnimationInt* event)
{
    if (event->animationId != dispenseAnimation)
        return;
    pan->SetVisible(true);
    Cake* cake = GetCakeUnderTool();
    if (!cake)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
        return;
    }

    const int releaseY = -220;
    const int surfaceY = cake->layerHeight + 29 - 94;
    if (phase == Removing)
    {
        Layer* top = cake->GetTopLayer();
        pan->SetAnimation(top->type - 3, true, true);
        top->node->SetVisible(false);
        startY = surfaceY + top->heightDelta;
        endY = releaseY;
        velocity = -4.0f;
    }
    else
    {
        pan->SetAnimation(selectedType - 3, true, true);
        startY = releaseY;
        endY = surfaceY;
        velocity = 4.0f;
    }
    pan->SetPosition(releaseX, startY);
    pan->Update(0.0f);
    if (phase != Removing)
    {
        pan->SetAlpha(0);
        pan->SetScale(0);
    }

    int cakeX, cakeY, machineX, machineY;
    NodeBase* container = cake->GetContainer();
    container->GetLayoutLocation(&cakeX, &cakeY);
    machine->GetLayoutLocation(&machineX, &machineY);
    container->ImportNode(pan);
    pan->SetPosition(machineX + pan->x - cakeX, machineY + pan->y - cakeY);
    startY += machineY - cakeY;
    endY += machineY - cakeY;
    Cleanup();
    timerEvent = g_pPurblePlaceManager->CreateTimerEvent(this, 0.01666666f);
}

// FUNCTION: PURBLEPLACE 0x0105aded
void ToolPan::OnTimer(Event_Timer* event)
{
    if (event->eventId != timerEvent)
        return;
    const bool removing = phase == Removing;
    float progress = static_cast<float>(pan->y - startY) / (endY - startY) + 0.1f;
    if (progress < 0.0f)
        progress = 0.0f;
    if (progress > 1.0f)
        progress = 1.0f;
    const float opacity = removing ? 1.0f - progress : progress;
    pan->SetScale(static_cast<unsigned int>(opacity * percentScale));
    velocity += removing ? -1.0f : 1.0f;
    pan->SetPosition(pan->x, pan->y + static_cast<int>(velocity));
    pan->SetAlpha(static_cast<int>(opacity * 255.0f));
    if (removing ? pan->y > endY : pan->y < endY)
        return;
    pan->SetPosition(pan->x, endY);
    Cleanup();
    pan->ResumeAnimation(panAnimation);
}

// FUNCTION: PURBLEPLACE 0x0105aff4
bool ToolPan::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x2000000u, L"ToolPan::Init()::pXML == %p", node);
    Log(0x2000000u, L"ToolPan::Init()::pParent == %p", parent);
    if (!Tool::Init(node, parent))
    {
        Log(0x2000000u, L"ToolPan::Init() - Failed on base init.");
        Cleanup();
        return false;
    }
    const XmlNode* fallingNode = node->XPathElementSearchSingle(L"/FallingSprite");
    if (!fallingNode)
    {
        Log(0x400001u, L"ToolPan::Init() - Failed to load the falling sprite.");
        Cleanup();
        return false;
    }
    NodeSprite* falling = PurblePlaceUILoader::LoadGraphic(fallingNode, machine, 0);
    pan = falling;
    if (!falling)
    {
        Log(0x400001u, L"ToolPan::Init() - Failed to load the falling sprite.");
        Cleanup();
        return false;
    }
    falling->AddListener(this);
    falling->SetVisible(false);
    releaseX = falling->x;
    wchar_t animationName[128];
    if (!node->GetXmlString(animationName, 0x80u, L"/FallingAnim"))
    {
        Log(0x400001u, L"ToolPan::Init() - Failed to get the falling animation name.");
        Cleanup();
        return false;
    }
    unsigned int state = ResourceAnimation::Create(animationName, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolPan::Init() - Failed to create the falling animation.");
        Cleanup();
        return false;
    }
    unsigned int anim = falling->AddAnimation(state, false);
    panAnimation = anim;
    falling->StopAnimation(anim);
    const XmlNode* actionNode = node->XPathElementSearchSingle(L"/ActionSprite");
    if (!actionNode)
    {
        Log(0x400001u, L"ToolPan::Init() - Failed to load the action sprite xml.");
        Cleanup();
        return false;
    }
    NodeSprite* action = PurblePlaceUILoader::LoadGraphic(actionNode, machine, 0);
    dispenser = action;
    if (!action)
    {
        Log(0x400001u, L"ToolPan::Init() - Failed to load the action sprite graphic.");
        Cleanup();
        return false;
    }
    action->AddListener(this);
    if (!node->GetXmlString(animationName, 0x80u, L"/ActionAnim"))
    {
        Log(0x400001u, L"ToolPan::Init() - Failed to get the action animation name.");
        Cleanup();
        return false;
    }
    state = ResourceAnimation::Create(animationName, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolPan::Init() - Failed to create the action animation.");
        Cleanup();
        return false;
    }
    anim = action->AddAnimation(state, false);
    dispenseAnimation = anim;
    action->StopAnimation(anim);
    NodeBase* toolNode = machine;
    highlight->SetPosition(toolNode->x, highlight->y);
    highlight->SetPosition(highlight->x, toolNode->y);
    return true;
}
