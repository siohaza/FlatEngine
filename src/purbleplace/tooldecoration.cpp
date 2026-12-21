#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x0105943b
void ToolDecoration::Cleanup()
{
    if (timerEvent)
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
    timerEvent = 0;
}

// FUNCTION: PURBLEPLACE 0x01059459
void ToolDecoration::OnTimer(Event_Timer* event)
{
    if (event->eventId != timerEvent)
        return;

    float step = fallStep + 0.4f;
    fallStep = step;
    fallingSprite->SetPosition(fallingSprite->x, fallingSprite->y + static_cast<int>(step));
    if (fallingSprite->y < maxY)
        return;

    g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
    timerEvent = 0;
    fallingSprite->SetVisible(false);
    fallingSprite->StopAnimation(fallingAnimation);
    FinishAddTool();
    phase = Idle;
}

static wchar_t g_toolDecorationBuffer[128];

// FUNCTION: PURBLEPLACE 0x01059560
bool ToolDecoration::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x2000000u, L"ToolDecoration::Init()::pXML == %p", node);
    Log(0x2000000u, L"ToolDecoration::Init()::pParent == %p", parent);
    if (!Tool::Init(node, parent))
    {
        Log(0x2000000u, L"ToolDecoration::Init() - Failed on base init.");
        Cleanup();
        return false;
    }
    const XmlNode* fallingNode = node->XPathElementSearchSingle(L"/FallingSprite");
    if (!fallingNode)
    {
        Log(0x400001u, L"ToolDecoration::Init() - Failed to load the falling sprite.");
        Cleanup();
        return false;
    }
    fallingSprite = PurblePlaceUILoader::LoadGraphic(fallingNode, machine, 0);
    if (!fallingSprite)
    {
        Log(0x400001u, L"ToolDecoration::Init() - Failed to load the falling sprite.");
        Cleanup();
        return false;
    }
    fallingSprite->AddListener(this);
    fallingSprite->SetVisible(false);
    if (!node->GetXmlString(g_toolDecorationBuffer, 0x80u, L"/FallingAnim"))
    {
        Log(0x400001u, L"ToolDecoration::Init() - Failed to get the falling animation name.");
        Cleanup();
        return false;
    }
    unsigned int state = ResourceAnimation::Create(g_toolDecorationBuffer, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolDecoration::Init() - Failed to create the falling animation.");
        Cleanup();
        return false;
    }
    unsigned int anim = fallingSprite->AddAnimation(state, false);
    fallingAnimation = anim;
    fallingSprite->StopAnimation(anim);
    const XmlNode* actionNode = node->XPathElementSearchSingle(L"/ActionSprite");
    if (!actionNode)
    {
        Log(0x400001u, L"ToolDecoration::Init() - Failed to load the action sprite xml.");
        Cleanup();
        return false;
    }
    actionSprite = PurblePlaceUILoader::LoadGraphic(actionNode, machine, 0);
    if (!actionSprite)
    {
        Log(0x400001u, L"ToolDecoration::Init() - Failed to load the action sprite graphic.");
        Cleanup();
        return false;
    }
    actionSprite->AddListener(this);
    const XmlNode* actionAnims = node->XPathElementSearchSingle(L"/ActionAnims");
    if (!actionAnims)
    {
        Log(0x400001u, L"ToolDecoration::Init() - Failed to load the action sprite animations.");
        Cleanup();
        return false;
    }
    unsigned int count = 0;
    const XmlNode** animNodes = actionAnims->XPathElementSearch(L"/Anim", &count);
    if (!animNodes)
    {
        Log(0x400001u, L"ToolDecoration::Init() - Failed to get the action anims.");
        Cleanup();
        return false;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!animNodes[i]->GetNodeValue(g_toolDecorationBuffer, 0x80u))
        {
            Log(0x400001u, L"ToolDecoration::Init() - Failed to get the action node value.");
            delete[] animNodes;
            Cleanup();
            return false;
        }
        state = ResourceAnimation::Create(g_toolDecorationBuffer, 0x80u);
        if (!state)
        {
            Log(0x400001u, L"ToolDecoration::Init() - Failed to create the animation.");
            delete[] animNodes;
            Cleanup();
            return false;
        }
        anim = actionSprite->AddAnimation(state, false);
        actionSprite->StopAnimation(anim);
        frames.Add(anim);
    }
    delete[] animNodes;
    return true;
}

// FUNCTION: PURBLEPLACE 0x01059775
void ToolDecoration::PlayAddToolAnimation(int value)
{
    GameAudio::PlaySoundProto(0x13, false, 0);
    phase = Adding;
    unsigned int index = static_cast<unsigned int>(value) - 6;
    GameAudio::PlaySoundProto(0x1d, false, 0);
    actionSprite->SetAnimation(index, true, true);
    actionSprite->ResumeAnimation(frames.data[index]);
}

// FUNCTION: PURBLEPLACE 0x010597c2
void ToolDecoration::ResetToolAnimation()
{
    for (unsigned int i = 0; i < frames.count; ++i)
        actionSprite->StopAnimation(frames.data[i]);
    actionSprite->SetAnimation(0, true, true);
    fallingSprite->StopAnimation(fallingAnimation);
    fallingSprite->SetVisible(false);
    if (timerEvent)
    {
        g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01059823
void ToolDecoration::OnAnimationComplete(Event_AnimationComplete* event)
{
    for (unsigned int i = 0; i < frames.count; ++i)
    {
        if (event->animationId == frames.data[i])
        {
            actionSprite->SetCurrentFrame(0);
            return;
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0105985a
void ToolDecoration::OnAnimationInt(Event_AnimationInt* event)
{
    for (unsigned int i = 0; i < frames.count; ++i)
    {
        if (event->animationId != frames.data[i])
            continue;
        fallingSprite->SetAnimation(static_cast<unsigned int>(selectedType) - 6, true, true);
        fallingSprite->SetVisible(true);
        fallingSprite->ResumeAnimation(fallingAnimation);
        fallingSprite->SetPosition(fallingSprite->x, -170);
        fallingSprite->Update(0.0f);
        fallStep = 1.0f;
        Cake* cake = GetCakeUnderTool();
        if (!cake)
        {
            SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
            return;
        }
        maxY = cake->layerHeight + ConveyorBelt::TOOL_START_SLOT - 94;
        if (timerEvent)
            g_pPurblePlaceManager->DeleteTimedEvent(timerEvent);
        timerEvent = g_pPurblePlaceManager->CreateTimerEvent(this, 0.01666666f);
        return;
    }
}
