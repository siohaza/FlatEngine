#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x0104aa36
void Curtain::Cleanup()
{
    openAnimation = 0;
    introAnimation = 0;
    shortIntroAnimation = 0;
    questionAnimation = 0;
    questionCloseAnimation = 0;
    if (rootNode)
    {
        rootNode->DeleteSelf();
        rootNode = 0;
    }
    if (headContainer)
    {
        headContainer->DeleteSelf();
        headContainer = 0;
    }
    if (closingSprite)
    {
        closingSprite->DeleteSelf();
        closingSprite = 0;
    }
    for (int i = 0; i < 3; ++i)
    {
        if (panels[i])
            panels[i]->DeleteSelf();
        panels[i] = 0;
        panelAnimations[i] = 0;
    }
    activeAnimations = 0;
}

// FUNCTION: PURBLEPLACE 0x0104aa9b
void Curtain::CompleteOpenAnim()
{
    state = Open;
    rootNode->CompleteAnimation(openAnimation, false);
    for (unsigned int i = 0; i < 3; ++i)
        panels[i]->CompleteAnimation(panelAnimations[i], false);
}

// FUNCTION: PURBLEPLACE 0x0104aad0
void Curtain::Close()
{
    state = Closed;
    g_pBuildAPurbleGame->curtainNode->SetVisible(false);
    g_pBuildAPurbleGame->face->GetContainer()->SetVisible(false);
    GameAudio::StopSound(0x45, 0);
    GameAudio::StopSound(0x59, 0);
    GameAudio::StopSound(0x58, 0);
    rootNode->StopAnimation(introAnimation);
    rootNode->StopAnimation(shortIntroAnimation);
    static_cast<NodeSprite*>(rootNode)->SetCurrentFrame(0);
    for (unsigned int i = 0; i < 3; ++i)
    {
        panels[i]->SetCurrentFrame(0);
        panels[i]->StopAnimation(panelAnimations[i]);
        panels[i]->SetVisible(false);
    }
    activeAnimations = 0;
}

// FUNCTION: PURBLEPLACE 0x0104ab72
void Curtain::CompleteCloseAnimation()
{
    state = Closed;
    g_pBuildAPurbleGame->curtainNode->SetVisible(false);
    g_pBuildAPurbleGame->face->GetContainer()->SetVisible(false);
    closingSprite->SetVisible(false);
    GameAudio::StopSound(0x45, 0);
    GameAudio::StopSound(0x59, 0);
    GameAudio::StopSound(0x58, 0);
    rootNode->StopAnimation(introAnimation);
    rootNode->StopAnimation(shortIntroAnimation);
    static_cast<NodeSprite*>(rootNode)->SetCurrentFrame(0);
    for (unsigned int i = 0; i < 3; ++i)
    {
        panels[i]->SetCurrentFrame(0);
        panels[i]->StopAnimation(panelAnimations[i]);
        panels[i]->SetVisible(false);
    }
    activeAnimations = 0;
}

// FUNCTION: PURBLEPLACE 0x0104ac1d
bool Curtain::SetTemplate(const XmlNode* node)
{
    if (!node)
        return false;
    const XmlNode* features = node->XPathElementSearchSingle(L"/Features");
    const XmlNode* head = features->XPathElementSearchSingle(L"/Head");
    if (!head)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::AssignTemplate", L"Missing <Head> node");
        return false;
    }
    unsigned int count = 0;
    const XmlNode** positions = head->XPathElementSearch(L"/TwinklePos", &count);
    if (!positions)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::AssignTemplate", L"Missing Twinkle pos nodes");
        return false;
    }
    bool result;
    if (count == 3)
    {
        NodeBase* curtainNode = g_pBuildAPurbleGame->curtainNode;
        int centerX = headContainer->x + static_cast<int>(curtainNode->width >> 1);
        int centerY = headContainer->y + static_cast<int>(curtainNode->height >> 1);
        for (unsigned int i = 0; i < count; ++i)
        {
            const XmlNode* pos = positions[i];
            int x = 50 * pos->GetXmlInt(L"/X", 0) / 100;
            int y = 50 * pos->GetXmlInt(L"/Y", 0) / 100;
            panels[i]->SetPosition(centerX + x, panels[i]->y);
            panels[i]->SetPosition(panels[i]->x, centerY + y);
        }
        result = true;
    }
    else
    {
        Log(0x40001u, L"Curtain::SetTemplate() - Incorrect number of twinkle pos nodes");
        result = false;
    }
    delete[] positions;
    return result;
}

// FUNCTION: PURBLEPLACE 0x0104ad53
void Curtain::HandleEvent(Event* event)
{
    if (!event)
        return;
    if (event->type == Event::AnimationComplete)
    {
        if (activeAnimations > 0)
            --activeAnimations;
        else
            Log(0x40001u, L"Curtain::HandleEvent() - Animation count hit zero too early.");
        if (state == Closing)
            CompleteCloseAnimation();
    }
    else if (event->type == Event::AnimationFrame)
    {
        Event_AnimationFrame* frameEvent = static_cast<Event_AnimationFrame*>(event);
        if (!wcsncmp(frameEvent->text, L"PlayCloseSound", 0xEu))
            GameAudio::PlaySoundProto(0x58, false, 0);
    }
}

// FUNCTION: PURBLEPLACE 0x0104adbd
unsigned int Curtain::GetAnimation(const XmlNode* parent, const wchar_t* path)
{
    if (!parent)
    {
        Log(0x40001u, L"Curtain::GetAnimation() - Null parent node");
        return 0;
    }
    wchar_t destination[128] = L"";
    if (!parent->GetXmlString(destination, 0x80, path))
    {
        Log(0x40001u, L"Curtain::GetAnimation() - Unable to get filename from node %s", path);
        return 0;
    }
    return ResourceAnimation::Create(destination, static_cast<unsigned int>(wcslen(destination)) + 1);
}

// FUNCTION: PURBLEPLACE 0x0104ae73
bool Curtain::GetAnimations(const XmlNode* parent, const wchar_t* path, unsigned int* animations, unsigned int count)
{
    if (!parent)
    {
        Log(0x40001u, L"Curtain::GetAnimations() - Null parent node");
        return false;
    }
    unsigned int found = 0;
    const XmlNode** nodes = parent->XPathElementSearch(path, &found);
    if (!nodes)
    {
        Log(0x40001u, L"Curtain::GetAnimations() - Invalid path: %s", path);
        return false;
    }
    if (found != count)
    {
        Log(0x40001u, L"Curtain::GetAnimations() - Incorrect number of nodes at %s", path);
        delete[] nodes;
        return false;
    }
    wchar_t destination[128];
    destination[0] = 0;
    memset(&destination[1], 0, sizeof(destination) - sizeof(wchar_t));
    for (unsigned int i = 0; i < count; ++i)
    {
        if (!nodes[i]->GetNodeValue(destination, 0x80))
        {
            Log(0x40001u, L"Curtain::GetAnimations() - Unable to get filename from node %u", i);
            delete[] nodes;
            return false;
        }
        unsigned int animation =
            ResourceAnimation::Create(destination, static_cast<unsigned int>(wcslen(destination)) + 1);
        animations[i] = animation;
        if (!animation)
        {
            Log(0x40001u, L"Curtain::GetAnimations() - Unable to load animation %s", destination);
            delete[] nodes;
            return false;
        }
    }
    delete[] nodes;
    return true;
}

// FUNCTION: PURBLEPLACE 0x0104b04f
bool Curtain::Init(const XmlNode* node, NodeBase* parent)
{
    if (!node || !parent)
        return false;
    configNode = node;
    headContainer = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!headContainer)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init()", L"Unable to create head container");
        Cleanup();
        return false;
    }
    int headX = node->GetXmlInt(L"/HeadX", 0);
    headContainer->SetPosition(headX, headContainer->y);
    int headY = node->GetXmlInt(L"/HeadY", 0);
    headContainer->SetPosition(headContainer->x, headY);
    for (unsigned int i = 0; i < 3; ++i)
    {
        wchar_t buffer[32];
        swprintf_s(buffer, 0x20u, L"/TwinkleSprite%u", i + 1);
        panels[i] = PurblePlaceUILoader::LoadGraphic(node, parent, buffer);
        if (!panels[i])
        {
            Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init()", L"Unable to load the twinkle sprite");
            Cleanup();
            return false;
        }
        Face::ScaleSprite(0x32u, panels[i]);
        panels[i]->AddListener(this);
    }
    const XmlNode* question = node->XPathElementSearchSingle(L"/QuestionMark");
    closingSprite = PurblePlaceUILoader::LoadGraphic(question, parent, 0);
    if (!closingSprite)
    {
        Log(0x40001u, L"Curtain::Init(): Failed to load the question mark sprite");
        return false;
    }
    rootNode = PurblePlaceUILoader::LoadGraphic(node, parent, 0);
    if (!rootNode)
    {
        Log(0x40001u, L"Curtain::Init(): Failed to load the Curtain sprite");
        return false;
    }
    rootNode->SetName(L"CurtainSprite");
    rootNode->AddListener(this);
    questionAnimation = GetAnimation(node, L"/QuestionAnimation");
    if (!questionAnimation)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init()", L"Unable to load <QuestionAnimation>");
        Cleanup();
        return false;
    }
    questionCloseAnimation = GetAnimation(node, L"/QuestionCloseAnimation");
    if (!questionCloseAnimation)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init()", L"Unable to load <QuestionCloseAnimation>");
        Cleanup();
        return false;
    }
    unsigned int openAnim = GetAnimation(node, L"/OpenAnimation");
    unsigned int closeAnim = GetAnimation(node, L"/CloseAnimation");
    if (!openAnim || !closeAnim)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init()", L"Unable to load <OpenAnimation>");
        Cleanup();
        return false;
    }
    unsigned int introAnim = GetAnimation(node, L"/IntroAnimation");
    if (!introAnim)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init()", L"Unable to load <IntroAnimation>");
        Cleanup();
        return false;
    }
    unsigned int shortIntroAnim = GetAnimation(node, L"/ShortIntroAnimation");
    if (!shortIntroAnim)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init()", L"Unable to load <ShortIntroAnimation>");
        Cleanup();
        return false;
    }
    unsigned int twinkles[3];
    if (!GetAnimations(node, L"/TwinkleAnimation", twinkles, 3))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init()", L"Unable to load <TwinkleAnimation>");
        Cleanup();
        return false;
    }
    questionAnimation = closingSprite->AddAnimation(questionAnimation, false);
    closingSprite->StopAnimation(questionAnimation);
    questionCloseAnimation = closingSprite->AddAnimation(questionCloseAnimation, false);
    closingSprite->StopAnimation(questionCloseAnimation);
    openAnimation = rootNode->AddAnimation(openAnim, false);
    if (!openAnimation)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init", L"Unable to attach open curtain animation");
        Cleanup();
        return false;
    }
    rootNode->StopAnimation(openAnimation);
    closeAnimation = rootNode->AddAnimation(closeAnim, false);
    if (!closeAnimation)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init", L"Unable to attach close curtain animation");
        Cleanup();
        return false;
    }
    rootNode->StopAnimation(closeAnimation);
    introAnimation = rootNode->AddAnimation(introAnim, false);
    if (!introAnimation)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init", L"Unable to attach intro curtain animation");
        Cleanup();
        return false;
    }
    rootNode->StopAnimation(introAnimation);
    shortIntroAnimation = rootNode->AddAnimation(shortIntroAnim, false);
    if (!shortIntroAnimation)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Curtain::Init", L"Unable to attach short intro curtain animation");
        Cleanup();
        return false;
    }
    rootNode->StopAnimation(shortIntroAnimation);
    for (unsigned int i = 0; i < 3; ++i)
    {
        panelAnimations[i] = panels[i]->AddAnimation(twinkles[i], false);
        panels[i]->StopAnimation(panelAnimations[i]);
        panels[i]->SetVisible(false);
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0104b36d
void Curtain::StartOpenAnim()
{
    state = Opening;
    activeAnimations = 0;
    GameAudio::PlaySoundProto(0x59, false, 0);
    rootNode->SetAnimationTime(openAnimation, 0.0f);
    rootNode->ResumeAnimation(openAnimation);
    ++activeAnimations;
    for (unsigned int i = 0; i < 3; ++i)
    {
        panels[i]->SetVisible(true);
        panels[i]->SetCurrentFrame(0);
        panels[i]->SetAnimationTime(panelAnimations[i], 0.0f);
        panels[i]->ResumeAnimation(panelAnimations[i]);
        ++activeAnimations;
    }
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
        CompleteOpenAnim();
}

// FUNCTION: PURBLEPLACE 0x0104b409
void Curtain::StartIntroAnim(bool reversed)
{
    (void)reversed;
    activeAnimations = 0;
    g_pBuildAPurbleGame->face->GetContainer()->SetVisible(false);
    g_pBuildAPurbleGame->curtainNode->SetVisible(true);
    g_pRenderManager->Render(true);
    GameAudio::PlaySoundProto(0x45, false, 0);
    closingSprite->SetVisible(true);
    StartOpenAnim();
    closingSprite->SetAnimationTime(questionAnimation, 0.0f);
    closingSprite->ResumeAnimation(questionAnimation);
}

// FUNCTION: PURBLEPLACE 0x0104b480
void Curtain::StartCloseAnimation()
{
    activeAnimations = 0;
    state = Closing;
    rootNode->SetAnimationTime(closeAnimation, 0.0f);
    rootNode->ResumeAnimation(closeAnimation);
    closingSprite->SetAnimation(questionCloseAnimation, true, false);
    closingSprite->SetAnimationTime(questionCloseAnimation, 0.0f);
    closingSprite->ResumeAnimation(questionCloseAnimation);
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
        CompleteCloseAnimation();
}

// FUNCTION: PURBLEPLACE 0x0104b4f0
void Curtain::Update(float deltaTime)
{
    (void)deltaTime;
    if (!g_pBuildAPurbleGame->tipManager->GetIsTipActive() && (state == Open || state == Opening) &&
        g_pBuildAPurbleGame->state == 2)
        StartCloseAnimation();
}
