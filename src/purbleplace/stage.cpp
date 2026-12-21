#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x010576f2
void Stage::Cleanup()
{
    if (head)
        head->DeleteSelf();
    if (figure)
        figure->DeleteSelf();
    if (body)
        body->DeleteSelf();
    head = body = 0;
    figure = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (twinkles[i])
            twinkles[i]->DeleteSelf();
        twinkles[i] = 0;
        twinkleAnimations[i] = 0;
    }
    if (container)
        container->DeleteSelf();
    container = 0;
    inflate = headAnimation = bodyAnimation = 0;
    animationCount = 0;
}

// FUNCTION: PURBLEPLACE 0x01057773
void Stage::OnIntroAnimComplete()
{
    head->StopAnimation(headAnimation);
    body->StopAnimation(bodyAnimation);
    for (int i = 0; i < 3; ++i)
        twinkles[i]->StopAnimation(twinkleAnimations[i]);
    container->SetVisible(true);
    head->SetScale(100);
    body->SetScale(100);
    figure->SetVisible(false);
    g_pBuildAPurbleGame->winFace->SetVisibility(true);
    NodeSprite** node = twinkles;
    int remaining = 3;
    do
    {
        (*node)->SetVisible(false);
        ++node;
        --remaining;
    } while (remaining);
    animationCount = 0;
}
// FUNCTION: PURBLEPLACE 0x01057805
bool Stage::SetTemplate(const XmlNode* node)
{
    bool result = false;
    if (!node)
        return false;
    if (head)
    {
        head->DeleteSelf();
        head = 0;
    }
    if (body)
    {
        body->DeleteSelf();
        body = 0;
    }
    const XmlNode* features = node->XPathElementSearchSingle(L"/Features");
    if (!features)
        return false;
    const XmlNode* headNode = features->XPathElementSearchSingle(L"/Head");
    const XmlNode* bodyNode = features->XPathElementSearchSingle(L"/Body");
    if (!headNode || !bodyNode)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::AssignTemplate", L"Missing head xml node");
        return false;
    }
    body = PurblePlaceUILoader::LoadGraphic(bodyNode, figure, 0);
    if (!body)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::AssignTemplate", L"Unable to create the body node");
        return false;
    }
    head = PurblePlaceUILoader::LoadGraphic(headNode, figure, 0);
    if (!head)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::AssignTemplate", L"Unable to create the head node");
        return false;
    }
    head->SetRegistrationPoint(static_cast<int>(static_cast<unsigned int>(head->width) >> 1), 0);
    body->SetRegistrationPoint(static_cast<int>(static_cast<unsigned int>(body->width) >> 1), 0);
    body->AddListener(static_cast<IEventListener*>(this));
    body->SetName(L"BodySprite");
    body->AddListener(static_cast<IEventListener*>(this));
    head->AddListener(static_cast<IEventListener*>(this));
    head->SetName(L"HeadSprite");
    int stageX = headNode->GetXmlInt(L"/StageX", 0);
    head->SetPosition(stageX, head->y);
    head->SetPosition(head->x, -25);
    int bodyX = bodyNode->GetXmlInt(L"/StageX", 0);
    body->SetPosition(bodyX, body->y);
    int bodyY = bodyNode->GetXmlInt(L"/StageY", 0);
    body->SetPosition(body->x, bodyY);
    unsigned int headAnimHandle = head->AddAnimation(inflate, false);
    headAnimation = headAnimHandle;
    unsigned int bodyAnimHandle = body->AddAnimation(inflate, false);
    bodyAnimation = bodyAnimHandle;
    head->StopAnimation(headAnimation);
    body->StopAnimation(bodyAnimation);
    unsigned int count = 0;
    const XmlNode** positions = headNode->XPathElementSearch(L"/TwinklePos", &count);
    if (!positions)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::AssignTemplate", L"Missing Twinkle pos nodes");
        return false;
    }
    if (count == 3)
    {
        unsigned int i = 0;
        NodeSprite** sprite = twinkles;
        do
        {
            const XmlNode* pos = positions[i];
            int x = pos->GetXmlInt(L"/X", 0);
            (*sprite)->SetPosition(x, (*sprite)->y);
            int y = pos->GetXmlInt(L"/Y", 0);
            (*sprite)->SetPosition((*sprite)->x, y);
            ++i;
            ++sprite;
        } while (i < count);
        result = true;
    }
    else
    {
        Log(0x40001u, L"Stage::SetTemplate() - Incorrect number of twinkle pos nodes");
    }
    delete[] positions;
    return result;
}
// FUNCTION: PURBLEPLACE 0x01057a45
void Stage::HandleEvent(Event* event)
{
    if (event->type == Event::AnimationComplete)
    {
        if (animationCount == 0)
        {
            Log(0x40001u,
                L"Stage::HandleEvent() - Recieved animation complete event when all animations should already be completed.");
        }
        else
        {
            const wchar_t* name = event->sender->GetName();
            Log(0x40000u, L"Stage::HandleEvent() - %s stopped animating", name);
            if (--animationCount == 0)
                OnIntroAnimComplete();
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01057a9b
bool Stage::GetSprites(const XmlNode* node, const wchar_t* path, NodeBase* parent, NodeSprite** sprites,
                       unsigned int count)
{
    if (!node)
    {
        Log(0x40001u, L"Stage::GetSprites() - Null parent node");
        return false;
    }
    unsigned int found = 0;
    const XmlNode** nodes = node->XPathElementSearch(path, &found);
    if (!nodes)
    {
        Log(0x40001u, L"Stage::GetSprites() - Invalid path: %s", path);
        return false;
    }
    if (found != count)
    {
        Log(0x40001u, L"Stage::GetSprites() - Incorrect number of nodes at %s", path);
        delete[] nodes;
        return false;
    }
    if (count)
    {
        for (unsigned int i = 0; i < count; ++i)
        {
            NodeSprite* graphic = PurblePlaceUILoader::LoadGraphic(nodes[i], parent, 0);
            sprites[i] = graphic;
            if (!graphic)
            {
                Log(0x40001u, L"Stage::GetSprite() - Unable to load sprite node at %s", path);
                return false;
            }
            (static_cast<NodeBase*>(graphic))->AddListener(static_cast<IEventListener*>(this));
        }
    }
    delete[] nodes;
    return true;
}

// FUNCTION: PURBLEPLACE 0x01057b79
unsigned int Stage::GetAnimation(const XmlNode* node, const wchar_t* path)
{
    if (!node)
    {
        Log(0x40001u, L"Stage::GetAnimation() - Null parent node");
        return 0;
    }
    wchar_t destination[128] = {0};
    if (!node->GetXmlString(destination, 0x80u, path))
    {
        Log(0x40001u, L"Stage::GetAnimation() - Unable to get filename from node %s", path);
        return 0;
    }
    return ResourceAnimation::Create(destination, static_cast<unsigned int>(wcslen(destination)) + 1);
}

// FUNCTION: PURBLEPLACE 0x01057c2f
bool Stage::GetAnimations(const XmlNode* node, const wchar_t* path, unsigned int* animations, unsigned int count)
{
    if (!node)
    {
        Log(0x40001u, L"Stage::GetAnimations() - Null parent node");
        return false;
    }
    unsigned int found = 0;
    const XmlNode** nodes = node->XPathElementSearch(path, &found);
    if (!nodes)
    {
        Log(0x40001u, L"Stage::GetAnimations() - Invalid path: %s", path);
        return false;
    }
    if (found != count)
    {
        Log(0x40001u, L"Stage::GetAnimations() - Incorrect number of nodes at %s", path);
        delete[] nodes;
        return false;
    }
    wchar_t destination[128];
    destination[0] = 0;
    memset(&destination[1], 0, sizeof(destination) - sizeof(wchar_t));
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            if (!nodes[i]->GetNodeValue(destination, 0x80))
            {
                Log(0x40001u, L"Stage::GetAnimations() - Unable to get filename from node %u", i);
                delete[] nodes;
                return false;
            }
            unsigned int animation =
                ResourceAnimation::Create(destination, static_cast<unsigned int>(wcslen(destination)) + 1);
            animations[i] = animation;
            if (!animation)
            {
                Log(0x40001u, L"Stage::GetAnimations() - Unable to load animation %s", destination);
                delete[] nodes;
                return false;
            }
            ++i;
        } while (i < count);
    }
    delete[] nodes;
    return true;
}
// FUNCTION: PURBLEPLACE 0x01057d9d
void Stage::PlayAnimation(NodeSprite* sprite, unsigned int animation)
{
    (static_cast<NodeBase*>(sprite))->SetAnimationTime(animation, 0.0f);
    (static_cast<NodeBase*>(sprite))->ResumeAnimation(animation);
    ++animationCount;
}

// FUNCTION: PURBLEPLACE 0x01057dc9
void Stage::Update(float deltaTime)
{
    (void)deltaTime;
    if (head->IsAnimationPlaying(headAnimation) || body->IsAnimationPlaying(bodyAnimation))
    {
        NodeBase* node = head;
        float fraction = static_cast<float>(node->scale) / percentScale;
        float scaled = fraction * static_cast<float>(node->height);
        node->SetPosition(node->x, static_cast<int>(static_cast<double>(scaled) * -1.0));
        NodeBase* node2 = body;
        float fraction2 = static_cast<float>(node2->scale) / percentScale;
        node2->SetPosition(node2->x, static_cast<int>(fraction2 * -29.0));
    }
}

// FUNCTION: PURBLEPLACE 0x01057ee0
bool Stage::Init(const XmlNode* node, NodeBase* parent)
{
    if (!node)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::Init()", L"Missing initialization xml");
        Cleanup();
        return false;
    }
    unsigned int animation = GetAnimation(node, L"/HeadInflateAnimation");
    inflate = animation;
    if (!animation)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::Init()", L"Unable to load <HeadInflateAnimation>");
        Cleanup();
        return false;
    }
    unsigned int animations[3];
    if (!GetAnimations(node, L"/TwinkleAnimation", animations, 3))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::Init()", L"Unable to load <TwinkleAnimation>");
        Cleanup();
        return false;
    }
    const XmlNode* desc = PurblePlaceUILoader::GetDescNode(node);
    if (!desc)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::Init()", L"Missing <Desc> node");
        Cleanup();
        return false;
    }
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!container)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::Init()", L"Unable to create primary container");
        Cleanup();
        return false;
    }
    container->SetVisible(false);
    int x = node->GetXmlInt(L"/X", 0);
    container->SetPosition(x, container->y);
    int y = node->GetXmlInt(L"/Y", 0);
    container->SetPosition(container->x, y);
    figure = NodeBase::CreateFromType(ConUI::baseNodeType, container, true);
    if (!figure)
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::Init()", L"Unable to create head container");
        Cleanup();
        return false;
    }
    figure->SetVisible(false);
    if (!GetSprites(desc, L"/TwinkleSprite", container, twinkles, 3))
    {
        Log(0x40001u, ConUI::loaderErrorFormat, L"Stage::Init()", L"Unable to load the twinklw sprites");
        Cleanup();
        return false;
    }
    twinkles[0]->SetName(L"TwinkleSprite1");
    twinkles[1]->SetName(L"TwinkleSprite2");
    twinkles[2]->SetName(L"TwinkleSprite3");
    for (int i = 0; i < 3; ++i)
    {
        twinkleAnimations[i] = twinkles[i]->AddAnimation(animations[i], false);
        twinkles[i]->StopAnimation(twinkleAnimations[i]);
        twinkles[i]->SetVisible(false);
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x01058075
void Stage::PlayIntroAnim()
{
    animationCount = 0;
    container->SetVisible(true);
    head->SetScale(1);
    body->SetScale(1);
    figure->SetVisible(true);
    for (int i = 0; i < 3; ++i)
    {
        unsigned int maxFrames = twinkles[i]->GetCurrentMaxFrames();
        twinkles[i]->SetCurrentFrame(maxFrames - 1);
    }
    PlayAnimation(head, headAnimation);
    PlayAnimation(body, bodyAnimation);
    for (int i = 0; i < 3; ++i)
    {
        twinkles[i]->SetVisible(true);
        PlayAnimation(twinkles[i], twinkleAnimations[i]);
    }
    if (!g_pPurblePlaceManager->settings->GetPlayAnimations())
    {
        head->CompleteAnimation(headAnimation, false);
        body->CompleteAnimation(bodyAnimation, false);
        for (int i = 0; i < 3; ++i)
            twinkles[i]->CompleteAnimation(twinkleAnimations[i], false);
    }
}
