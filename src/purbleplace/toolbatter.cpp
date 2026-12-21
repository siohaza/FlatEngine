#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x010588d4
void ToolBatter::Cleanup()
{
    if (fallingSprite)
    {
        fallingSprite->DeleteSelf();
        fallingSprite = 0;
    }
    if (actionSprite)
    {
        actionSprite->DeleteSelf();
        actionSprite = 0;
    }
    activeFillSprite = 0;
    activeFillAnimation = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (fillSprites[i])
        {
            fillSprites[i]->DeleteSelf();
            fillSprites[i] = 0;
        }
        fillAnims[i] = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01058927
void ToolBatter::FinishRemoveTool()
{
    Cake* cake = GetCakeUnderTool();
    unsigned int shape = static_cast<unsigned int>(cake->GetTopLayer()->shape);
    cake->DeleteTopLayer();
    cake->AddLayer(1, shape);
}

// FUNCTION: PURBLEPLACE 0x01058950
void ToolBatter::OnAnimationComplete(Event_AnimationComplete* event)
{
    if (event->animationId != fallingAnimation)
        return;

    fallingSprite->SetVisible(false);
    activeFillSprite->SetVisible(false);
    node->ImportNode(activeFillSprite);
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

// FUNCTION: PURBLEPLACE 0x010589bd
void ToolBatter::PositionFallingAnim(bool animate)
{
    int offset = 0;
    Cake* cake = g_pComfyCakesGame->GetCake(beltPosition);
    if (animate && cake)
    {
        unsigned int layer = cake->layerArray.count;
        if (layer > 0)
            offset = cake->layerHeight - cake->GetLayer(layer - 1)->heightDelta;
        fallingSprite->SetPosition(fallingSprite->x, fallingBaseY + offset);
    }
    else
    {
        fallingSprite->SetPosition(fallingSprite->x, fallingBaseY);
    }
}

// FUNCTION: PURBLEPLACE 0x01058a38
void ToolBatter::PositionFillSprite(bool animate)
{
    Cake* cake = GetCakeUnderTool();
    int offset = cake->GetTopLayer()->heightDelta;
    int x1 = 0;
    int y1 = 0;
    machine->GetLayoutLocation(&x1, &y1);
    int x2 = 0;
    int y2 = 0;
    cake->GetContainer()->GetLayoutLocation(&x2, &y2);
    activeFillSprite->SetPosition(x2 - x1, activeFillSprite->y);
    int base = cake->layerHeight + y2 - y1;
    if (animate)
        base -= offset;
    activeFillSprite->SetPosition(activeFillSprite->x, base);
}

static wchar_t g_toolBatterBuffer[128];

// FUNCTION: PURBLEPLACE 0x01058b64
bool ToolBatter::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x2000000u, L"ToolBatter::Init()::pXML == %p", node);
    Log(0x2000000u, L"ToolBatter::Init()::pParent == %p", parent);
    if (!Tool::Init(node, parent))
    {
        Log(0x2000000u, L"ToolBatter::Init() - Failed on base init.");
        return false;
    }
    static const wchar_t paths[3][32] = {L"/RoundFillingSprite", L"/RectangleFillingSprite", L"/HeartFillingSprite"};
    for (unsigned int i = 0; i < 3; ++i)
    {
        const XmlNode* fillNode = node->XPathElementSearchSingle(paths[i]);
        if (!fillNode)
        {
            Log(0x400001u, L"ToolBatter::Init() - Failed to load the filling sprite.");
            Cleanup();
            return false;
        }
        fillSprites[i] = PurblePlaceUILoader::LoadGraphic(fillNode, machine, 0);
        if (!fillSprites[i])
        {
            Log(0x400001u, L"ToolBatter::Init() - Failed to load the filling sprite.");
            Cleanup();
            return false;
        }
        fillSprites[i]->AddListener(this);
        fillSprites[i]->SetVisible(false);
    }
    const XmlNode* fillAnimsNode = node->XPathElementSearchSingle(L"/FillAnims");
    if (!fillAnimsNode)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the fill sprite animations.");
        Cleanup();
        return false;
    }
    unsigned int count = 0;
    const XmlNode** animNodes = fillAnimsNode->XPathElementSearch(L"/Anim", &count);
    if (!animNodes || count != 3)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to get the fill anims.");
        Cleanup();
        return false;
    }
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (!animNodes[i]->GetNodeValue(g_toolBatterBuffer, 0x80u))
        {
            Log(0x400001u, L"ToolBatter::Init() - Failed to get the fill node value.");
            delete[] animNodes;
            Cleanup();
            return false;
        }
        unsigned int state = ResourceAnimation::Create(g_toolBatterBuffer, 0x80u);
        if (!state)
        {
            Log(0x400001u, L"ToolBatter::Init() - Failed to create the animation.");
            delete[] animNodes;
            Cleanup();
            return false;
        }
        unsigned int anim = fillSprites[i]->AddAnimation(state, false);
        fillSprites[i]->StopAnimation(anim);
        fillAnims[i] = anim;
    }
    delete[] animNodes;
    const XmlNode* fallingNode = node->XPathElementSearchSingle(L"/FallingSprite");
    if (!fallingNode)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the falling sprite.");
        Cleanup();
        return false;
    }
    fallingSprite = PurblePlaceUILoader::LoadGraphic(fallingNode, machine, 0);
    if (!fallingSprite)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the falling sprite.");
        Cleanup();
        return false;
    }
    fallingSprite->AddListener(this);
    fallingSprite->SetVisible(false);
    fallingBaseY = fallingSprite->y;
    if (!node->GetXmlString(g_toolBatterBuffer, 0x80u, L"/FallingAnim"))
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to get the falling animation name.");
        Cleanup();
        return false;
    }
    unsigned int state = ResourceAnimation::Create(g_toolBatterBuffer, 0x80u);
    if (!state)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to create the falling animation.");
        Cleanup();
        return false;
    }
    unsigned int anim = fallingSprite->AddAnimation(state, false);
    fallingAnimation = anim;
    fallingSprite->StopAnimation(anim);
    const XmlNode* actionNode = node->XPathElementSearchSingle(L"/ActionSprite");
    if (!actionNode)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the action sprite xml.");
        Cleanup();
        return false;
    }
    actionSprite = PurblePlaceUILoader::LoadGraphic(actionNode, machine, 0);
    if (!actionSprite)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the action sprite graphic.");
        Cleanup();
        return false;
    }
    actionSprite->AddListener(this);
    const XmlNode* actionAnims = node->XPathElementSearchSingle(L"/ActionAnims");
    if (!actionAnims)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to load the action sprite animations.");
        Cleanup();
        return false;
    }
    count = 0;
    animNodes = actionAnims->XPathElementSearch(L"/Anim", &count);
    if (!animNodes)
    {
        Log(0x400001u, L"ToolBatter::Init() - Failed to get the action anims.");
        Cleanup();
        return false;
    }
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!animNodes[i]->GetNodeValue(g_toolBatterBuffer, 0x80u))
        {
            Log(0x400001u, L"ToolBatter::Init() - Failed to get the action node value.");
            delete[] animNodes;
            Cleanup();
            return false;
        }
        state = ResourceAnimation::Create(g_toolBatterBuffer, 0x80u);
        if (!state)
        {
            Log(0x400001u, L"ToolBatter::Init() - Failed to create the animation.");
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

// FUNCTION: PURBLEPLACE 0x01058ead
void ToolBatter::ResetToolAnimation()
{
    PositionFallingAnim(false);
    for (unsigned int i = 0; i < frames.count; ++i)
    {
        actionSprite->StopAnimation(frames.data[i]);
        actionSprite->SetAnimationTime(frames.data[i], 0.0f);
    }
    actionSprite->SetAnimation(0, true, true);
    fallingSprite->StopAnimation(fallingAnimation);
    fallingSprite->SetAnimationTime(fallingAnimation, 0.0f);
    fallingSprite->SetAnimation(0, true, true);
    fallingSprite->SetVisible(false);
    fallingSprite->SetAlpha(255);
    if (activeFillSprite && activeFillSprite->parent != node)
        node->ImportNode(activeFillSprite);
    activeFillSprite = 0;
    activeFillAnimation = 0;
    for (int i = 0; i < 3; ++i)
    {
        fillSprites[i]->StopAnimation(fillAnims[i]);
        fillSprites[i]->SetAnimationTime(fillAnims[i], 0.0f);
        fillSprites[i]->SetAnimation(0, true, true);
        fillSprites[i]->SetVisible(false);
    }
}

// FUNCTION: PURBLEPLACE 0x01058f96
void ToolBatter::PlayAddToolAnimation(int value)
{
    Cake* cake = GetCakeUnderTool();
    phase = phase == Removing ? Replacing : Adding;
    Layer* top = cake->GetTopLayer();
    int shape = top->shape - 3;
    actionSprite->SetAnimation(value, true, true);
    actionSprite->SetCurrentFrame(0);
    actionSprite->SetAnimationReverse(frames.data[value], false);
    actionSprite->SetAnimationTime(frames.data[value], 0.0f);
    actionSprite->ResumeAnimation(frames.data[value]);
    fallingSprite->SetAnimation(value, true, true);
    fallingSprite->SetCurrentFrame(0);
    fallingSprite->SetAnimationReverse(fallingAnimation, false);
    fallingSprite->SetAnimationTime(fallingAnimation, 0.0f);
    fallingSprite->ResumeAnimation(fallingAnimation);
    fallingSprite->SetVisible(true);
    fallingSprite->SetAlpha(255);
    PositionFallingAnim(false);
    activeFillSprite = fillSprites[shape];
    activeFillAnimation = fillAnims[shape];
    activeFillSprite->SetAnimation(value, true, true);
    activeFillSprite->SetCurrentFrame(0);
    activeFillSprite->SetAnimationReverse(activeFillAnimation, false);
    activeFillSprite->SetAnimationTime(activeFillAnimation, 0.0f);
    activeFillSprite->ResumeAnimation(activeFillAnimation);
    activeFillSprite->SetVisible(true);
    top->node->SetVisible(false);
    PositionFillSprite(false);
    cake->GetContainer()->ImportNode(activeFillSprite);
    int x2 = 0;
    int y2 = 0;
    int x1 = 0;
    int y1 = 0;
    cake->GetContainer()->GetLayoutLocation(&x1, &y1);
    node->GetLayoutLocation(&x2, &y2);
    cake->GetContainer()->ImportNode(activeFillSprite);
    activeFillSprite->SetPosition(x2 + activeFillSprite->x - x1, activeFillSprite->y);
    activeFillSprite->SetPosition(activeFillSprite->x, y2 + activeFillSprite->y - y1);
    GameAudio::PlaySoundProto(0x20, false, 0);
}

// FUNCTION: PURBLEPLACE 0x010591a8
void ToolBatter::PlayRemoveToolAnimation(int value)
{
    Cake* cake = GetCakeUnderTool();
    pendingType = value;
    phase = Removing;
    Layer* top = cake->GetTopLayer();
    unsigned int topValue = static_cast<unsigned int>(top->type);
    int index = top->shape - 3;
    actionSprite->SetCurrentFrame(actionSprite->GetCurrentMaxFrames() - 1);
    actionSprite->SetAnimationReverse(frames.data[topValue], true);
    actionSprite->SetAnimationTimeToEnd(frames.data[topValue]);
    actionSprite->ResumeAnimation(frames.data[topValue]);
    fallingSprite->SetAnimation(topValue, true, true);
    fallingSprite->SetCurrentFrame(fallingSprite->GetCurrentMaxFrames() - 1);
    fallingSprite->SetAnimationReverse(fallingAnimation, true);
    fallingSprite->SetAnimationTimeToEnd(fallingAnimation);
    fallingSprite->ResumeAnimation(fallingAnimation);
    fallingSprite->SetVisible(true);
    fallingSprite->SetAlpha(0);
    PositionFallingAnim(true);
    activeFillSprite = fillSprites[index];
    activeFillAnimation = fillAnims[index];
    activeFillSprite->SetAnimation(topValue, true, true);
    activeFillSprite->SetCurrentFrame(activeFillSprite->GetCurrentMaxFrames() - 1);
    activeFillSprite->SetAnimationReverse(activeFillAnimation, true);
    activeFillSprite->SetAnimationTimeToEnd(activeFillAnimation);
    activeFillSprite->ResumeAnimation(activeFillAnimation);
    activeFillSprite->SetVisible(true);
    top->node->SetVisible(false);
    PositionFillSprite(true);
    int x2 = 0;
    int y2 = 0;
    int x1 = 0;
    int y1 = 0;
    cake->GetContainer()->GetLayoutLocation(&x1, &y1);
    node->GetLayoutLocation(&x2, &y2);
    cake->GetContainer()->ImportNode(activeFillSprite);
    activeFillSprite->SetPosition(x2 + activeFillSprite->x - x1, activeFillSprite->y);
    activeFillSprite->SetPosition(activeFillSprite->x, activeFillSprite->y - y1 + y2 - 4);
}

// FUNCTION: PURBLEPLACE 0x010593a4
void ToolBatter::OnAnimationInt(Event_AnimationInt* event)
{
    if (event->animationId == fallingAnimation)
    {
        if (phase == Adding || phase == Replacing)
        {
            if (event->value == 2)
                PositionFallingAnim(true);
            else if (event->value == 7)
                fallingSprite->SetAlpha(0);
            return;
        }
    }
    if (event->animationId == fallingAnimation && phase == Removing)
    {
        if (event->value == 2)
            PositionFallingAnim(false);
        return;
    }
    if (event->animationId == activeFillAnimation && phase == Removing && event->value == 0)
        fallingSprite->SetAlpha(255);
}
