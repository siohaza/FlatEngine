#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01059dc4
void ToolFinalTouch::PlayAddToolAnimation(int value)
{
    phase = Adding;
    if (previousType != value)
        PlayBaseAnimation(value);
    else
        PlayActionAnimation(value);
}

static wchar_t g_toolFinalTouchBuffer[128];

// FUNCTION: PURBLEPLACE 0x01059e65
bool ToolFinalTouch::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x2000000u, L"ToolFinalTouch::Init()::pXML == %p", node);
    Log(0x2000000u, L"ToolFinalTouch::Init()::pParent == %p", parent);
    if (!Tool::Init(node, parent))
    {
        Log(0x2000000u, L"ToolFinalTouch::Init() - Failed on base init.");
        return false;
    }
    const XmlNode* actionNode = node->XPathElementSearchSingle(L"/ActionSprite");
    if (!actionNode)
    {
        Log(0x400001u, L"ToolFinalTouch::Init() - Failed to load the action sprite xml.");
        return false;
    }
    actionSprite = PurblePlaceUILoader::LoadGraphic(actionNode, machine, 0);
    if (!actionSprite)
    {
        Log(0x400001u, L"ToolFinalTouch::Init() - Failed to load the action sprite graphic.");
        return false;
    }
    actionSprite->AddListener(this);
    actionX = actionSprite->x;
    actionY = actionSprite->y;
    const XmlNode* actionAnims = node->XPathElementSearchSingle(L"/ActionAnims");
    if (!actionAnims)
    {
        Log(0x400001u, L"ToolFinalTouch::Init() - Failed to load the action sprite animations.");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** animNodes = actionAnims->XPathElementSearch(L"/Anim", &count);
    if (!animNodes)
    {
        Log(0x400001u, L"ToolFinalTouch::Init() - Failed to get the action anims.");
        return false;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!animNodes[i]->GetNodeValue(g_toolFinalTouchBuffer, 0x80u))
        {
            Log(0x400001u, L"ToolFinalTouch::Init() - Failed to get the action node value.");
            delete[] animNodes;
            return false;
        }
        unsigned int state = ResourceAnimation::Create(g_toolFinalTouchBuffer, 0x80u);
        if (!state)
        {
            Log(0x400001u, L"ToolFinalTouch::Init() - Failed to create the animation.");
            delete[] animNodes;
            return false;
        }
        unsigned int added = actionSprite->AddAnimation(state, false);
        actionSprite->StopAnimation(added);
        frames1.Add(added);
    }
    delete[] animNodes;
    const XmlNode* baseNode = node->XPathElementSearchSingle(L"/BaseSprite");
    if (!baseNode)
    {
        Log(0x400001u, L"ToolFinalTouch::Init() - Failed to load the base sprite xml.");
        return false;
    }
    baseSprite = PurblePlaceUILoader::LoadGraphic(baseNode, machine, 0);
    if (!baseSprite)
    {
        Log(0x400001u, L"ToolFinalTouch::Init() - Failed to load the base sprite graphic.");
        return false;
    }
    baseSprite->AddListener(this);
    const XmlNode* baseAnims = node->XPathElementSearchSingle(L"/BaseAnims");
    if (!baseAnims)
    {
        Log(0x400001u, L"ToolFinalTouch::Init() - Failed to load the base sprite animations.");
        return false;
    }
    count = 0;
    animNodes = baseAnims->XPathElementSearch(L"/Anim", &count);
    if (!animNodes)
    {
        Log(0x400001u, L"ToolFinalTouch::Init() - Failed to get the base anims.");
        return false;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!animNodes[i]->GetNodeValue(g_toolFinalTouchBuffer, 0x80u))
        {
            Log(0x400001u, L"ToolFinalTouch::Init() - Failed to get the base node value.");
            delete[] animNodes;
            return false;
        }
        unsigned int state = ResourceAnimation::Create(g_toolFinalTouchBuffer, 0x80u);
        if (!state)
        {
            Log(0x400001u, L"ToolFinalTouch::Init() - Failed to create the animation.");
            delete[] animNodes;
            return false;
        }
        unsigned int added = baseSprite->AddAnimation(state, false);
        baseSprite->StopAnimation(added);
        frames2.Add(added);
    }
    delete[] animNodes;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105a0dc
void ToolFinalTouch::ResetToolAnimation()
{
    for (unsigned int i = 0; i < frames1.count; ++i)
        actionSprite->StopAnimation(frames1.data[i]);
    actionSprite->SetAnimation(static_cast<unsigned int>(selectedType) - 13, true, true);
    actionSprite->SetVisible(true);
    actionSprite->SetPosition(actionX, actionSprite->y);
    actionSprite->SetPosition(actionSprite->x, actionY);
    for (unsigned int i = 0; i < frames2.count; ++i)
        baseSprite->StopAnimation(frames2.data[i]);
    baseSprite->SetAnimation(0, true, true);
}

// FUNCTION: PURBLEPLACE 0x0105a16b
void ToolFinalTouch::PlayActionAnimation(int value)
{
    if (value == 13)
    {
        GameAudio::PlaySoundProto(0x14, false, 0);
        actionSprite->SetPosition(actionX, actionSprite->y);
        actionSprite->SetPosition(actionSprite->x, actionY);
    }
    else if (value == 14)
    {
        GameAudio::PlaySoundProto(0x15, false, 0);
        actionSprite->SetPosition(actionX, actionSprite->y);
        actionSprite->SetPosition(actionSprite->x, actionY);
    }
    unsigned int index = static_cast<unsigned int>(value) - 13;
    actionSprite->SetAnimation(index, true, true);
    actionSprite->Update(0.0f);
    actionSprite->ResumeAnimation(frames1.data[index]);
}

// FUNCTION: PURBLEPLACE 0x0105a1e7
void ToolFinalTouch::PlayBaseAnimation(int value)
{
    actionSprite->SetVisible(false);
    if (value == 13)
    {
        baseSprite->SetAnimation(2, true, true);
        baseSprite->SetAnimationReverse(frames2.data[0], false);
    }
    else if (value == 14)
    {
        baseSprite->SetAnimation(2, true, true);
        baseSprite->SetAnimationTimeToEnd(frames2.data[0]);
        baseSprite->SetAnimationReverse(frames2.data[0], true);
    }
    else
    {
        return;
    }
    baseSprite->ResumeAnimation(frames2.data[0]);
}

// FUNCTION: PURBLEPLACE 0x0105a25e
void ToolFinalTouch::OnAnimationComplete(Event_AnimationComplete* event)
{
    for (unsigned int i = 0; i < frames2.count; ++i)
    {
        if (event->animationId == frames2.data[i])
        {
            actionSprite->SetVisible(true);
            if (selectedType == 13)
                baseSprite->SetAnimation(0, true, true);
            else if (selectedType == 14)
                baseSprite->SetAnimation(1, true, true);
            PlayActionAnimation(selectedType);
        }
    }
    for (unsigned int i = 0; i < frames1.count; ++i)
    {
        if (event->animationId == frames1.data[i])
            static_cast<NodeSprite*>(event->sender)->SetCurrentFrame(0);
    }
}

// FUNCTION: PURBLEPLACE 0x0105a2e6
void ToolFinalTouch::OnAnimationInt(Event_AnimationInt* event)
{
    for (unsigned int i = 0; i < frames1.count; ++i)
    {
        if (event->animationId == frames1.data[i])
        {
            FinishAddTool();
            phase = Idle;
        }
    }
}
