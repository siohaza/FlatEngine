#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x010430ba
void ColorCountWidget::Cleanup()
{
    NodeBase* simple = simpleSprite;
    simpleAnimation = 0;
    exactAnimation = 0;
    colorAnimation = 0;
    exactCount = 0;
    colorCount = 0;
    animating = false;
    if (simple)
    {
        simple->DeleteSelf();
        simpleSprite = 0;
    }
    if (simpleLabel)
    {
        simpleLabel->DeleteSelf();
        simpleLabel = 0;
    }
    if (exactSprite)
    {
        exactSprite->DeleteSelf();
        exactSprite = 0;
    }
    if (colorSprite)
    {
        colorSprite->DeleteSelf();
        colorSprite = 0;
    }
    if (exactLabel)
    {
        exactLabel->DeleteSelf();
        exactLabel = 0;
    }
    if (colorLabel)
    {
        colorLabel->DeleteSelf();
        colorLabel = 0;
    }
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x01043140
void ColorCountWidget::UpdateAccessibilityText()
{
    wchar_t* text;
    if (colorLabel->visible == true)
        text = LocalizeMessage(
            L"|49757|Accessibility|Current Guess Result: %1!d! Right color right feature, %2!d! Right color wrong feature",
            exactCount, colorCount);
    else
    {
        if (simpleLabel->visible != true)
            return;
        text = LocalizeMessage(L"|52196|Accessibility|Current Guess Result: %1!d! Features Right", exactCount);
    }
    if (text)
    {
        container->SetAccessDescription(text);
        LocalFree(text);
    }
}
// FUNCTION: PURBLEPLACE 0x01043195
void ColorCountWidget::SkipAnimation()
{
    unsigned int animation = simpleAnimation;
    NodeBase* node = simpleSprite;
    animating = false;
    node->StopAnimation(animation);
    exactSprite->StopAnimation(exactAnimation);
    colorSprite->StopAnimation(colorAnimation);
    simpleSprite->SetScale(100);
    exactSprite->SetScale(100);
    colorSprite->SetScale(100);
    simpleSprite->SetCurrentFrame(exactCount);
    exactSprite->SetCurrentFrame(exactCount);
    colorSprite->SetCurrentFrame(colorCount);
}

// FUNCTION: PURBLEPLACE 0x01043200
void ColorCountWidget::UpdateCount(NodeSprite* sprite, unsigned int value, unsigned int target)
{
    unsigned int current = sprite->currentFrame;
    if (current < target)
        sprite->SetCurrentFrame(++current);
    else
        sprite->SetCurrentFrame(--current);
    sprite->SetAnimationTime(value, 0.0f);
    sprite->ResumeAnimation(value);
    animating = true;
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
        sprite->CompleteAnimation(value, false);
}

// FUNCTION: PURBLEPLACE 0x010432bf
void ColorCountWidget::SetCount(unsigned int count)
{
    simpleSprite->SetVisible(true);
    simpleLabel->SetVisible(true);
    exactSprite->SetVisible(false);
    colorSprite->SetVisible(false);
    exactLabel->SetVisible(false);
    colorLabel->SetVisible(false);
    simpleSprite->interactive = true;
    exactSprite->interactive = false;
    colorSprite->interactive = false;
    unsigned int role = container->GetAccessRole();
    container->SetAccessible(true, role);
    SkipAnimation();
    NodeLabel* label = simpleLabel;
    exactCount = count;
    colorCount = 0;
    if (count == 1)
        label->SetText(L"|52011|BAP_UI|Feature\nRight");
    else
        label->SetText(L"|56570|BAP_UI|Features\nRight");
    UpdateAccessibilityText();
    NodeSprite* sprite = simpleSprite;
    if (sprite->currentFrame != exactCount)
        UpdateCount(sprite, simpleAnimation, exactCount);
}

// FUNCTION: PURBLEPLACE 0x01043378
void ColorCountWidget::SetCounts(unsigned int exactMatches, unsigned int colorMatches)
{
    simpleSprite->SetVisible(false);
    simpleLabel->SetVisible(false);
    exactSprite->SetVisible(true);
    colorSprite->SetVisible(true);
    exactLabel->SetVisible(true);
    colorLabel->SetVisible(true);
    simpleSprite->interactive = false;
    exactSprite->interactive = true;
    colorSprite->interactive = true;
    unsigned int role = container->GetAccessRole();
    container->SetAccessible(true, role);
    SkipAnimation();
    exactCount = exactMatches;
    colorCount = colorMatches;
    UpdateAccessibilityText();
    if (exactSprite->currentFrame != exactCount)
        UpdateCount(exactSprite, exactAnimation, exactCount);
    else if (colorSprite->currentFrame != colorCount)
        UpdateCount(colorSprite, colorAnimation, colorCount);
}

// FUNCTION: PURBLEPLACE 0x01043431
void ColorCountWidget::HideCounts()
{
    SkipAnimation();
    simpleSprite->SetVisible(false);
    simpleLabel->SetVisible(false);
    exactSprite->SetVisible(false);
    colorSprite->SetVisible(false);
    exactLabel->SetVisible(false);
    colorLabel->SetVisible(false);
    simpleSprite->interactive = false;
    exactSprite->interactive = false;
    colorSprite->interactive = false;
    unsigned int role = container->GetAccessRole();
    container->SetAccessible(false, role);
}

// FUNCTION: PURBLEPLACE 0x0104349b
void ColorCountWidget::OnChangeAnimationDone(NodeSprite* sprite)
{
    if (sprite == simpleSprite)
    {
        if (simpleSprite->currentFrame != exactCount)
            UpdateCount(simpleSprite, simpleAnimation, exactCount);
        else
            animating = false;
    }
    else if (sprite == exactSprite)
    {
        if (colorSprite->currentFrame != colorCount)
            UpdateCount(colorSprite, colorAnimation, colorCount);
        else if (exactSprite->currentFrame != exactCount)
            UpdateCount(exactSprite, exactAnimation, exactCount);
        else
            animating = false;
    }
    else if (sprite == colorSprite)
    {
        if (exactSprite->currentFrame != exactCount)
            UpdateCount(exactSprite, exactAnimation, exactCount);
        else if (colorSprite->currentFrame != colorCount)
            UpdateCount(colorSprite, colorAnimation, colorCount);
        else
            animating = false;
    }
}
// FUNCTION: PURBLEPLACE 0x01043528
void ColorCountWidget::HandleEvent(Event* event)
{
    switch (event->type)
    {
    case Event::MouseEnter:
    {
        BAPTipManager* tips = g_pBuildAPurbleGame->tipManager;
        if (event->sender == simpleSprite)
            tips->ShowColorCountTip(L"RCRFMouseOver", exactCount);
        else if (event->sender == exactSprite)
            tips->ShowColorCountTip(L"RCRFMouseOver", exactCount);
        else if (event->sender == colorSprite)
            tips->ShowColorCountTip(L"RCWFMouseOver", colorCount);
        break;
    }
    case Event::MouseLeave:
        if (event->sender == exactSprite || event->sender == simpleSprite || event->sender == colorSprite)
            g_pBuildAPurbleGame->tipManager->HideTip();
        break;
    case Event::AnimationComplete:
        OnChangeAnimationDone(static_cast<NodeSprite*>(event->sender));
        break;
    }
}

// FUNCTION: PURBLEPLACE 0x010435cb
bool ColorCountWidget::Init(const XmlNode* node, NodeBase* parent)
{
    if (!node || !parent)
        return false;
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Can't find <Desc> node in ColorCountWidget template");
        Cleanup();
        return false;
    }
    DWORD pdwDefaultLayout = 0;
    GetProcessDefaultLayout(&pdwDefaultLayout);
    bool rtl = (pdwDefaultLayout & 1) != 0;
    const XmlNode* rcrfLabelSimple = desc->XPathElementSearchSingle(L"/RCRFLabelSimple");
    if (!rcrfLabelSimple)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Can't find <RCRFLabelSimple> node in ColorCountWidget template");
        Cleanup();
        return false;
    }
    const XmlNode* rcrfSpriteSimple = desc->XPathElementSearchSingle(L"/RCRFSpriteSimple");
    if (!rcrfSpriteSimple)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Can't find <RCRFSpriteSimple> node in ColorCountWidget template");
        Cleanup();
        return false;
    }
    const XmlNode* rcrfLabelNode = desc->XPathElementSearchSingle(rtl ? L"/RCRFLabelRTL" : L"/RCRFLabel");
    if (!rcrfLabelNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Can't find <RCRFLabel> node in ColorCountWidget template");
        Cleanup();
        return false;
    }
    const XmlNode* rcwfLabelNode = desc->XPathElementSearchSingle(rtl ? L"/RCWFLabelRTL" : L"/RCWFLabel");
    if (!rcwfLabelNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Can't find <RCWFLabel> node in ColorCountWidget template");
        Cleanup();
        return false;
    }
    const XmlNode* rcrfSpriteNode = desc->XPathElementSearchSingle(rtl ? L"/RCRFSpriteRTL" : L"/RCRFSprite");
    if (!rcrfSpriteNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Can't find <RCRFSprite> node in ColorCountWidget template");
        Cleanup();
        return false;
    }
    const XmlNode* rcwfSpriteNode = desc->XPathElementSearchSingle(rtl ? L"/RCWFSpriteRTL" : L"/RCWFSprite");
    if (!rcwfSpriteNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Can't find <RCWFSprite> node in ColorCountWidget template");
        Cleanup();
        return false;
    }
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!container)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init", L"Unable to create parent container");
        Cleanup();
        return false;
    }
    int x = node->GetXmlInt(L"/X", 0);
    container->SetPosition(x, container->y);
    int y = node->GetXmlInt(L"/Y", 0);
    container->SetPosition(container->x, y);
    unsigned int w = static_cast<unsigned int>(node->GetXmlInt(L"/W", 0));
    container->SetSize(w, container->height);
    unsigned int h = static_cast<unsigned int>(node->GetXmlInt(L"/H", 0));
    container->SetSize(container->width, h);
    container->SetAccessible(true, 0x28u);
    wchar_t* accessibleName = LocalizeMessage(L"|41258|Accessibility|Current Guess Result");
    container->SetAccessName(accessibleName);
    LocalFree(accessibleName);
    simpleLabel = PurblePlaceUILoader::LoadLabel(rcrfLabelSimple, container);
    if (!simpleLabel)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init", L"Unable to load the RCRF simple label");
        Cleanup();
        return false;
    }
    simpleSprite = PurblePlaceUILoader::LoadGraphic(rcrfSpriteSimple, container, 0);
    if (!simpleSprite)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init", L"Unable to load the RCRF simple sprite");
        Cleanup();
        return false;
    }
    exactLabel = PurblePlaceUILoader::LoadLabel(rcrfLabelNode, container);
    if (!exactLabel)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init", L"Unable to load the RCRF label");
        Cleanup();
        return false;
    }
    colorLabel = PurblePlaceUILoader::LoadLabel(rcwfLabelNode, container);
    if (!colorLabel)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init", L"Unable to load the RCWF label");
        Cleanup();
        return false;
    }
    exactSprite = PurblePlaceUILoader::LoadGraphic(rcrfSpriteNode, container, 0);
    if (!exactSprite)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init", L"Unable to load the RCRF sprite");
        Cleanup();
        return false;
    }
    colorSprite = PurblePlaceUILoader::LoadGraphic(rcwfSpriteNode, container, 0);
    if (!colorSprite)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init", L"Unable to load the RCWF sprite");
        Cleanup();
        return false;
    }
    exactSprite->AddListener(this);
    colorSprite->AddListener(this);
    simpleSprite->AddListener(this);
    wchar_t destination[128] = L"";
    if (!node->GetXmlString(destination, 0x80u, L"/ChangeAnimation"))
    {
        Log(0x40001u, L"Curtain::Init(): Missing the <ChangeAnimation>");
        Cleanup();
        return false;
    }
    unsigned int state = ResourceAnimation::Create(destination, static_cast<unsigned int>(wcslen(destination)) + 1);
    if (!state)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init", L"Unable to load the change animation");
        Cleanup();
        return false;
    }
    unsigned int anim = simpleSprite->AddAnimation(state, false);
    simpleAnimation = anim;
    if (!anim)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Unable to attach the change animation to the simple RCRF sprite");
        Cleanup();
        return false;
    }
    simpleSprite->StopAnimation(anim);
    anim = exactSprite->AddAnimation(state, false);
    exactAnimation = anim;
    if (!anim)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Unable to attach the change animation to the RCRF sprite");
        Cleanup();
        return false;
    }
    exactSprite->StopAnimation(anim);
    anim = colorSprite->AddAnimation(state, false);
    colorAnimation = anim;
    if (!anim)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"ColorCountWidget::Init",
            L"Unable to attach the change animation to the RCWF sprite");
        Cleanup();
        return false;
    }
    colorSprite->StopAnimation(anim);
    HideCounts();
    return true;
}
