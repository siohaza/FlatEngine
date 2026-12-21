#include "widgets_internal.h"

static wchar_t g_toolIcingBuffer[128];

// FUNCTION: PURBLEPLACE 0x0105a3a8
bool ToolIcing::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x2000000u, L"ToolIcing::Init()::pXML == %p", node);
    Log(0x2000000u, L"ToolIcing::Init()::pParent == %p", parent);
    if (!Tool::Init(node, parent))
    {
        Log(0x2000000u, L"ToolIcing::Init() - Failed on base init.");
        return false;
    }
    const XmlNode* streamNode = node->XPathElementSearchSingle(L"/StreamSprite");
    if (!streamNode)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to load the stream sprite.");
        return false;
    }
    streamSprite = PurblePlaceUILoader::LoadGraphic(streamNode, machine, 0);
    if (!streamSprite)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to load the stream sprite.");
        return false;
    }
    streamSprite->AddListener(this);
    streamSprite->SetVisible(false);
    if (!node->GetXmlString(g_toolIcingBuffer, 0x80u, L"/StreamAnim"))
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to get the stream animation name.");
        return false;
    }
    unsigned int state = ResourceAnimation::Create(g_toolIcingBuffer, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to create the stream animation.");
        return false;
    }
    unsigned int anim = streamSprite->AddAnimation(state, false);
    streamAnimation = anim;
    streamSprite->StopAnimation(anim);
    const XmlNode* actionNode = node->XPathElementSearchSingle(L"/ActionSprite");
    if (!actionNode)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to load the action sprite xml.");
        return false;
    }
    actionSprite = PurblePlaceUILoader::LoadGraphic(actionNode, machine, 0);
    if (!actionSprite)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to load the action sprite graphic.");
        return false;
    }
    actionSprite->AddListener(this);
    const XmlNode* actionAnims = node->XPathElementSearchSingle(L"/ActionAnims");
    if (!actionAnims)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to load the action sprite animations.");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** animNodes = actionAnims->XPathElementSearch(L"/Anim", &count);
    if (!animNodes)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to get the action anims.");
        return false;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!animNodes[i]->GetNodeValue(g_toolIcingBuffer, 0x80u))
        {
            Log(0x400001u, L"ToolIcing::Init() - Failed to get the action node value.");
            delete[] animNodes;
            return false;
        }
        state = ResourceAnimation::Create(g_toolIcingBuffer, 0x80u);
        if (!state)
        {
            Log(0x400001u, L"ToolIcing::Init() - Failed to create the animation.");
            delete[] animNodes;
            return false;
        }
        anim = actionSprite->AddAnimation(state, false);
        actionSprite->StopAnimation(anim);
        frames.Add(anim);
    }
    delete[] animNodes;
    const XmlNode* splatNode = node->XPathElementSearchSingle(L"/SplatSprite");
    if (!splatNode)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to load the splat sprite.");
        return false;
    }
    splatSprite = PurblePlaceUILoader::LoadGraphic(splatNode, machine, 0);
    if (!splatSprite)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to load the splat sprite.");
        return false;
    }
    splatSprite->AddListener(this);
    splatSprite->SetVisible(false);
    if (!node->GetXmlString(g_toolIcingBuffer, 0x80u, L"/SplatAnim"))
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to get the splat animation name.");
        return false;
    }
    state = ResourceAnimation::Create(g_toolIcingBuffer, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolIcing::Init() - Failed to create the splat animation.");
        return false;
    }
    anim = splatSprite->AddAnimation(state, false);
    splatAnimation = anim;
    splatSprite->StopAnimation(anim);
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105a646
void ToolIcing::ResetToolAnimation()
{
    for (unsigned int i = 0; i < frames.count; ++i)
        actionSprite->StopAnimation(frames.data[i]);
    actionSprite->SetAnimation(static_cast<unsigned int>(selectedType) - 15, true, true);
    streamSprite->StopAnimation(streamAnimation);
    streamSprite->SetAnimation(0, true, true);
    streamSprite->SetVisible(false);
    splatSprite->StopAnimation(splatAnimation);
    splatSprite->SetAnimation(0, true, true);
    splatSprite->SetVisible(false);
}

// FUNCTION: PURBLEPLACE 0x0105a6c3
void ToolIcing::PlayActionAnimation(int value)
{
    unsigned int index = static_cast<unsigned int>(value) - 15;
    actionSprite->SetAnimation(index, true, true);
    actionSprite->ResumeAnimation(frames.data[index]);
}

// FUNCTION: PURBLEPLACE 0x0105a6f3
void ToolIcing::PlayRotateAnimation(int value)
{
    if (previousType == 15)
    {
        if (value == 16)
        {
            actionSprite->SetAnimation(3, true, true);
            actionSprite->SetAnimationReverse(frames.data[3], false);
            actionSprite->ResumeAnimation(frames.data[3]);
            return;
        }
        if (value == 17)
        {
            actionSprite->SetAnimation(5, true, true);
            actionSprite->SetAnimationTimeToEnd(frames.data[5]);
            actionSprite->SetAnimationReverse(frames.data[5], true);
            actionSprite->ResumeAnimation(frames.data[5]);
        }
        return;
    }
    if (previousType == 16)
    {
        if (value == 15)
        {
            actionSprite->SetAnimation(3, true, true);
            actionSprite->SetAnimationTimeToEnd(frames.data[3]);
            actionSprite->SetAnimationReverse(frames.data[3], true);
            actionSprite->ResumeAnimation(frames.data[3]);
            return;
        }
        if (value == 17)
        {
            actionSprite->SetAnimation(4, true, true);
            actionSprite->SetAnimationReverse(frames.data[4], false);
            actionSprite->ResumeAnimation(frames.data[4]);
        }
        return;
    }
    if (previousType == 17)
    {
        if (value == 15)
        {
            actionSprite->SetAnimation(5, true, true);
            actionSprite->SetAnimationReverse(frames.data[5], false);
            actionSprite->ResumeAnimation(frames.data[5]);
            return;
        }
        if (value == 16)
        {
            actionSprite->SetAnimation(4, true, true);
            actionSprite->SetAnimationTimeToEnd(frames.data[4]);
            actionSprite->SetAnimationReverse(frames.data[4], true);
            actionSprite->ResumeAnimation(frames.data[4]);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0105a88e
void ToolIcing::OnAnimationInt(Event_AnimationInt* event)
{
    int y = splatY + ConveyorBelt::TOOL_START_SLOT - 35;
    if (event->animationId == streamAnimation)
    {
        splatSprite->SetVisible(true);
        splatSprite->SetPosition(splatSprite->x, y);
        splatSprite->SetAnimation(static_cast<unsigned int>(selectedType) - 15, true, true);
        splatSprite->Update(0.0f);
        splatSprite->ResumeAnimation(splatAnimation);
    }
    else
    {
        for (unsigned int i = 0; i < 3 && i < frames.count; ++i)
        {
            if (event->animationId == frames.data[i])
            {
                streamSprite->SetVisible(true);
                streamSprite->SetPosition(streamSprite->x, y);
                streamSprite->SetAnimation(static_cast<unsigned int>(selectedType) - 15, true, true);
                streamSprite->Update(0.0f);
                streamSprite->ResumeAnimation(streamAnimation);
            }
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0105a81b
void ToolIcing::OnAnimationComplete(Event_AnimationComplete* event)
{
    if (g_bIgnoreAnimComplete)
        return;
    if (event->animationId == splatAnimation)
    {
        splatSprite->SetVisible(false);
        FinishAddTool();
        phase = Idle;
    }
    else if (event->animationId == streamAnimation)
    {
        streamSprite->SetVisible(false);
    }
    else
    {
        for (unsigned int i = 3; i < frames.count; ++i)
        {
            if (event->animationId == frames.data[i])
                PlayActionAnimation(selectedType);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0105a981
void ToolIcing::PlayAddToolAnimation(int value)
{
    phase = Adding;
    for (unsigned int i = 0; i < frames.count; ++i)
        actionSprite->StopAnimation(frames.data[i]);
    if (previousType != value)
    {
        GameAudio::PlaySoundProto(0x1c, false, 0);
        PlayRotateAnimation(value);
    }
    else
    {
        GameAudio::PlaySoundProto(0x1c, false, 0);
        PlayActionAnimation(value);
    }
    Cake* cake = GetCakeUnderTool();
    if (!cake)
    {
        SharedDialogs::FatalDialog::Show(SharedDialogs::FatalDialog::Failure);
    }
    else
    {
        splatY = cake->layerHeight;
    }
}
