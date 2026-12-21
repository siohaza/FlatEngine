#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01059953
void ToolFilling::OnAnimationInt(Event_AnimationInt* event)
{
    if (event->animationId == actionAnimation)
    {
        splatSprite->SetVisible(true);
        splatSprite->SetAnimation(static_cast<unsigned int>(selectedType) - 10, true, true);
        splatSprite->ResumeAnimation(splatAnimation);
    }
}

static wchar_t g_toolFillingBuffer[128];

// FUNCTION: PURBLEPLACE 0x010599f0
bool ToolFilling::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x2000000u, L"ToolFilling::Init()::pXML == %p", node);
    Log(0x2000000u, L"ToolFilling::Init()::pParent == %p", parent);
    if (!Tool::Init(node, parent))
    {
        Log(0x2000000u, L"ToolFilling::Init() - Failed on base init.");
        return false;
    }
    const XmlNode* splatNode = node->XPathElementSearchSingle(L"/SplatSprite");
    if (!splatNode)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to load the splat sprite.");
        return false;
    }
    splatSprite = PurblePlaceUILoader::LoadGraphic(splatNode, machine, 0);
    if (!splatSprite)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to load the splat sprite.");
        return false;
    }
    splatSprite->AddListener(this);
    splatSprite->SetVisible(false);
    if (!node->GetXmlString(g_toolFillingBuffer, 0x80u, L"/SplatAnim"))
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to get the splat animation name.");
        return false;
    }
    unsigned int state = ResourceAnimation::Create(g_toolFillingBuffer, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to create the splat animation.");
        return false;
    }
    unsigned int anim = splatSprite->AddAnimation(state, false);
    splatAnimation = anim;
    splatSprite->StopAnimation(anim);
    const XmlNode* baseNode = node->XPathElementSearchSingle(L"/BaseSprite");
    if (!baseNode)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to load the base sprite xml.");
        return false;
    }
    baseSprite = PurblePlaceUILoader::LoadGraphic(baseNode, machine, 0);
    if (!baseSprite)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to load the base sprite graphic.");
        return false;
    }
    baseSprite->AddListener(this);
    const XmlNode* baseAnims = node->XPathElementSearchSingle(L"/BaseAnims");
    if (!baseAnims)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to load the base sprite animations.");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** animNodes = baseAnims->XPathElementSearch(L"/Anim", &count);
    if (!animNodes)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to get the base anims.");
        return false;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!animNodes[i]->GetNodeValue(g_toolFillingBuffer, 0x80u))
        {
            Log(0x400001u, L"ToolFilling::Init() - Failed to get the base node value.");
            delete[] animNodes;
            return false;
        }
        state = ResourceAnimation::Create(g_toolFillingBuffer, 0x80u);
        if (!state)
        {
            Log(0x400001u, L"ToolFilling::Init() - Failed to create the animation.");
            delete[] animNodes;
            return false;
        }
        anim = baseSprite->AddAnimation(state, false);
        baseSprite->StopAnimation(anim);
        frames2.Add(anim);
    }
    delete[] animNodes;
    const XmlNode* actionNode = node->XPathElementSearchSingle(L"/ActionSprite");
    if (!actionNode)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to load the action sprite xml.");
        return false;
    }
    actionSprite = PurblePlaceUILoader::LoadGraphic(actionNode, machine, 0);
    if (!actionSprite)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to load the action sprite graphic.");
        return false;
    }
    actionSprite->AddListener(this);
    if (!node->GetXmlString(g_toolFillingBuffer, 0x80u, L"/ActionAnim"))
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to get the action animation name.");
        return false;
    }
    state = ResourceAnimation::Create(g_toolFillingBuffer, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolFilling::Init() - Failed to create the action animation.");
        return false;
    }
    anim = actionSprite->AddAnimation(state, false);
    actionAnimation = anim;
    actionSprite->StopAnimation(anim);
    actionSprite->SetVisible(false);
    return true;
}

// FUNCTION: PURBLEPLACE 0x01059c8f
void ToolFilling::ResetToolAnimation()
{
    for (unsigned int i = 0; i < frames2.count; ++i)
        baseSprite->StopAnimation(frames2.data[i]);
    baseSprite->SetAnimation(0, true, true);
    actionSprite->StopAnimation(actionAnimation);
    actionSprite->SetAnimation(0, true, true);
    splatSprite->StopAnimation(splatAnimation);
    splatSprite->SetVisible(false);
}

// FUNCTION: PURBLEPLACE 0x01059cee
void ToolFilling::PlayAddToolAnimation(int value)
{
    (void)value;
    unsigned int frame = static_cast<unsigned int>(selectedType) - 10;
    phase = Adding;
    GameAudio::PlaySoundProto(0x1f, false, 0);
    baseSprite->MoveToFront();
    baseSprite->SetAnimation(frame, true, true);
    baseSprite->ResumeAnimation(frames2.data[frame]);
}

// FUNCTION: PURBLEPLACE 0x01059d34
void ToolFilling::OnAnimationComplete(Event_AnimationComplete* event)
{
    if (event->animationId == splatAnimation)
    {
        splatSprite->SetVisible(false);
        splatSprite->SetCurrentFrame(0);
        FinishAddTool();
        phase = Idle;
    }
    else if (frames2.count > 0)
    {
        for (unsigned int i = 0; i < frames2.count; ++i)
        {
            if (event->animationId == frames2.data[i])
            {
                baseSprite->SetCurrentFrame(0);
                actionSprite->MoveToFront();
                actionSprite->ResumeAnimation(actionAnimation);
            }
        }
    }
}
