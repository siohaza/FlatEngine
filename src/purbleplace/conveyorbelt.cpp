#include "widgets_internal.h"

// FUNCTION: PURBLEPLACE 0x01049a80
void ConveyorBelt::SetCakePosition(int position, Cake* cake)
{
    if (!position)
    {
        cake->SetXPos(66);
        cake->SetYPos(-43);
    }
    else if (position > 0)
    {
        cake->SetXPos(98 * position - 66);
        cake->SetYPos(29);
    }
}

// FUNCTION: PURBLEPLACE 0x01049ab9
void ConveyorBelt::SetXPos(int x)
{
    xPos = x;
    container->SetPosition(x, container->y);
}

// FUNCTION: PURBLEPLACE 0x01049ad4
void ConveyorBelt::SetYPos(int y)
{
    yPos = y;
    container->SetPosition(container->x, y);
}

// FUNCTION: PURBLEPLACE 0x01049aef
int ConveyorBelt::GetXPos()
{
    return xPos;
}

// FUNCTION: PURBLEPLACE 0x01049af3
int ConveyorBelt::GetYPos()
{
    return yPos;
}
// FUNCTION: PURBLEPLACE 0x01049af7
void ConveyorBelt::HandleEvent(Event* event)
{
    if (!event || event->type != Event::AnimationFrame)
        return;
    Event_AnimationFrame* frameEvent = static_cast<Event_AnimationFrame*>(event);
    if (frameEvent->animationId != static_cast<unsigned int>(animationID))
        return;
    unsigned int frame = wcstoul(frameEvent->text, 0, 10);
    leftSprite->SetAnimation(frame, true, true);
}

// FUNCTION: PURBLEPLACE 0x01049b32
void ConveyorBelt::OnEndSlideLeft()
{
    GameAudio::StopSound(0x12, 0);
    if (--slideCount == 0)
        g_pComfyCakesGame->OnEndSlideLeft();
}

// FUNCTION: PURBLEPLACE 0x01049b52
void ConveyorBelt::OnEndSlideRight()
{
    GameAudio::StopSound(0x12, 0);
    if (--slideCount == 0)
    {
        g_pComfyCakesGame->OnEndSlideRight(pendingCake);
        pendingCake = 0;
    }
}
// FUNCTION: PURBLEPLACE 0x01049b79
bool ConveyorBelt::GetBeltLocked()
{
    return beltLocked > 0;
}

// FUNCTION: PURBLEPLACE 0x01049b83
void ConveyorBelt::AddBeltLock()
{
    Log(0x400000u, L"ComfyCakesGame::AddBeltLock()");
    Log(0x400000u, L"ComfyCakesGame::AddBeltLock() - m_uiBeltLocks == %u", ++beltLocked);
}

// FUNCTION: PURBLEPLACE 0x01049bb0
void ConveyorBelt::RemoveBeltLock()
{
    Log(0x400000u, L"ComfyCakesGame::RemoveBeltLock()");
    if (beltLocked > 0)
        --beltLocked;
    Log(0x400000u, L"ComfyCakesGame::RemoveBeltLock() - m_uiBeltLocks == %u", beltLocked);
}

// FUNCTION: PURBLEPLACE 0x01049cdc
bool ConveyorBelt::SlideLeft()
{
    Log(0x800000u, L"ConveyorBelt::SlideLeft()");
    for (unsigned int i = 1; i < cakesArray.count; ++i)
    {
        Cake** slot = cakesArray.data + i;
        if (*slot && !cakesArray.data[i - 1])
        {
            if (i == 1)
            {
                Cake* cake = cakesArray.data[1];
                leftContainer->ImportNode(cake->GetContainer());
                cake->GetContainer()->MoveToFront();
                cake->AnimateUpRight();
                Log(0x800000u, L"ConveyorBelt - AnimateUpRight - Slot 1");
            }
            else
            {
                (*slot)->AnimateLeft();
                Log(0x800000u, L"ConveyorBelt - AnimateLeft - Slot %d", i);
            }
            ++slideCount;
            cakesArray.data[i - 1] = cakesArray.data[i];
            cakesArray.data[i] = 0;
        }
    }
    if (slideCount)
    {
        GameAudio::PlaySoundProto(0x12, false, 0);
        Log(0x800000u, L"ConveyorBelt - Cakes slid");
        leftSprite->ResumeAnimation(animationID);
        leftSprite->CompleteAnimation(animationID, true);
        leftSprite->SetAnimationReverse(animationID, true);
        leftSprite->ResumeAnimation(animationID);
        for (unsigned int i = 0; i < mainBeltSprites.count; ++i)
        {
            NodeBase* node = mainBeltSprites.data[i];
            unsigned int beltAnim = beltAnimations.data[i];
            node->SetAnimationTimeToEnd(beltAnim);
            node->SetAnimationReverse(beltAnim, true);
            node->ResumeAnimation(beltAnim);
        }
        g_pComfyCakesGame->SetLocked(true);
    }
    return slideCount != 0;
}

// FUNCTION: PURBLEPLACE 0x01049ec1
bool ConveyorBelt::SlideRight(bool animate)
{
    Log(0x800000u, L"ConveyorBelt::SlideRight()");

    for (unsigned int end = cakesArray.count; end > 1; --end)
    {
        unsigned int destination = end - 1;
        if (end == cakesArray.count && g_pComfyCakesGame->deliveryInProgress)
            continue;
        Cake*& source = cakesArray.data[destination - 1];
        if (!source || cakesArray.data[destination])
            continue;
        if (destination == 1)
        {
            mainContainer->ImportNode(source->GetContainer());
            source->GetContainer()->MoveToBack();
            source->AnimateDownLeft();
        }
        else
        {
            source->AnimateRight();
        }
        ++slideCount;
        cakesArray.data[destination] = source;
        source = 0;
    }
    if (slideCount || animate)
    {
        GameAudio::PlaySoundProto(0x12, false, 0);
        if (animate)
            leftSprite->CompleteAnimation(animationID, false);
        leftSprite->SetAnimationReverse(animationID, false);
        leftSprite->ResumeAnimation(animationID);
        for (unsigned int i = 0; i < mainBeltSprites.count; ++i)
        {
            NodeBase* node = mainBeltSprites.data[i];
            unsigned int beltAnim = beltAnimations.data[i];
            if (animate)
                node->CompleteAnimation(beltAnim, false);
            node->SetAnimationReverse(beltAnim, false);
            node->ResumeAnimation(beltAnim);
        }
        g_pComfyCakesGame->SetLocked(true);
    }
    if (cakesArray.count > 8 && cakesArray.data[8])
    {
        pendingCake = cakesArray.data[8];
        cakesArray.data[8] = 0;
        g_pComfyCakesGame->CompareCake(pendingCake);
    }
    ComfyCakesGame* game = g_pComfyCakesGame;
    ComfyCakesRoundData* stats = game->stats;
    unsigned int entrySlots = stats->difficulty == 0 ? 3 : 2;
    if (!game->toolsLayoutActive)
        ++entrySlots;
    for (unsigned int i = 0; i < entrySlots && i < cakesArray.count; ++i)
    {
        if (cakesArray.data[i])
            return slideCount != 0;
    }
    stats->lastCakeEnteredFirstStation = true;
    stats->timeAttackNewCakeTimerLocked = false;
    return slideCount != 0;
}
// FUNCTION: PURBLEPLACE 0x0104a13d
void ConveyorBelt::AddCake()
{
    Log(0x800000u, L"ConveyorBelt::AddCake()");
    ComfyCakesRoundData* stats = g_pComfyCakesGame->stats;
    if (stats->lastCakeCorrect && (stats->singleCake == true || !stats->difficulty))
        g_pComfyCakesGame->GenerateCorrectCake();
    if (cakesArray.data[0])
    {
        Log(0x800000u, L"ConveyorBelt::AddCake() - Cake already in line, ignore the add.");
        return;
    }
    stats->lastCakeEnteredFirstStation = false;
    Cake* cake = new Cake();
    if (cake)
    {
        if (cake->Init(leftContainer))
        {
            cake->SetXPos(100);
            cake->SetYPos(-115);
            cakesArray.data[0] = cake;
            if (cakesArray.count > 1)
            {
                for (unsigned int i = 1; i < cakesArray.count; ++i)
                {
                    Cake* other = cakesArray.data[i];
                    if (other)
                        other->GetContainer()->MoveToFront();
                }
            }
            cake->AnimateDownLeft();
            ++slideCount;
        }
        else
        {
            Log(0x400001u, L"ConveyorBelt::AddCake() - Cake tried to initialized and failed.");
            delete cake;
        }
    }
}

// FUNCTION: PURBLEPLACE 0x0104a23f
void ConveyorBelt::AddInitialCake()
{
    g_pComfyCakesGame->stats->startPending = true;
    Cake* cake = new Cake();
    if (!cake->Init(mainContainer))
    {
        Log(0x400001u, L"ConveyorBelt::AddInitialCake() - Cake tried to initialize and failed.");
        delete cake;
        return;
    }
    if (g_pComfyCakesGame->stats->difficulty)
    {
        cakesArray.data[2] = cake;
        SetCakePosition(2, cake);
    }
    else
    {
        cakesArray.data[3] = cake;
        SetCakePosition(3, cake);
    }
}

// FUNCTION: PURBLEPLACE 0x0104a2d6
Cake* ConveyorBelt::GetCake(int position)
{
    if (position < 0 || static_cast<unsigned int>(position) >= cakesArray.count)
    {
        Log(0x400001u, L"ConveyorBelt::GetCake() - Invalid belt position! %d", position);
        return 0;
    }
    return cakesArray.data[position];
}

// FUNCTION: PURBLEPLACE 0x0104a304
void ConveyorBelt::ClearBelt()
{
    slideCount = 0;
    Log(0x800000u, L"ConveyorBelt::ClearBelt()");
    for (unsigned int i = 0; i < cakesArray.count; ++i)
    {
        if (cakesArray.data[i])
            delete cakesArray.data[i];
        cakesArray.data[i] = 0;
    }
    delete pendingCake;
    pendingCake = 0;
}
// FUNCTION: PURBLEPLACE 0x0104a356
void ConveyorBelt::ResetBeltAnimations()
{
    leftSprite->SetAnimationReverse(animationID, false);
    leftSprite->StopAnimation(animationID);
    leftSprite->SetCurrentFrame(0);
    for (unsigned int i = 0; i < mainBeltSprites.count; ++i)
    {
        NodeBase* node = mainBeltSprites.data[i];
        node->SetAnimationReverse(beltAnimations.data[i], false);
        node->StopAnimation(beltAnimations.data[i]);
        static_cast<NodeSprite*>(node)->SetCurrentFrame(0);
    }
}

// FUNCTION: PURBLEPLACE 0x0104a3c4
unsigned int ConveyorBelt::GetNumCakes()
{
    unsigned int result = 0;
    for (unsigned int i = 0; i < cakesArray.count; ++i)
    {
        if (cakesArray.data[i])
            ++result;
    }
    return result;
}

// FUNCTION: PURBLEPLACE 0x0104a3dd
bool ConveyorBelt::IsFull()
{
    Log(0x800000u, L"ConveyorBelt::IsFull()");
    for (unsigned int i = 0; i < cakesArray.count && i < 8; ++i)
    {
        if (!cakesArray.data[i])
            return false;
    }
    return cakesArray.count >= 8;
}

// FUNCTION: PURBLEPLACE 0x0104a40d
bool ConveyorBelt::ToXml(XmlNode* node)
{
    Log(0x800000u, L"ConveyorBelt::ToXml()");
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"ConveyorBelt");
    if (!root)
    {
        Log(0x400001u, L"ConveyorBelt::ToXml() - Failed to create the empty root node.");
        return false;
    }
    XmlNode* beltSlots = SerializableData::AppendEmptyNode(root, L"BeltSlots");
    if (!beltSlots)
    {
        Log(0x400001u, L"ConveyorBelt::ToXml() - Failed to create the belt slots array node.");
        return false;
    }
    for (unsigned int offset = 0; offset < 9; ++offset)
    {
        Cake* cake = cakesArray.data[offset];
        if (cake)
        {
            if (!static_cast<SerializableData*>(cake)->ToXml(beltSlots))
                return false;
        }
        else if (!SerializableData::AppendEmptyNode(beltSlots, L"Empty"))
        {
            Log(0x400001u, L"ConveyorBelt::ToXml() - Failed to add an empty belt slot.");
            return false;
        }
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0104a4ee
void ConveyorBelt::Cleanup()
{
    ClearBelt();
    if (leftSprite)
    {
        leftSprite->DeleteSelf();
        leftSprite = 0;
    }
    if (wall)
    {
        wall->DeleteSelf();
        wall = 0;
    }
    for (unsigned int i = 0; i < mainBeltSprites.count; ++i)
        mainBeltSprites.data[i]->DeleteSelf();
    mainBeltSprites.RemoveAll();
    mainBeltSprites.FreeExtra();
    beltAnimations.RemoveAll();
    beltAnimations.FreeExtra();
    if (leftContainer)
    {
        leftContainer->DeleteSelf();
        leftContainer = 0;
    }
    if (mainContainer)
    {
        mainContainer->DeleteSelf();
        mainContainer = 0;
    }
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
}

// FUNCTION: PURBLEPLACE 0x0104a596
bool ConveyorBelt::FromXml(const XmlNode* node)
{
    const XmlNode* slots = node->XPathElementSearchSingle(L"/BeltSlots");
    if (!slots)
    {
        Log(0x400001u, L"ConveyorBelt::FromXml() - Failed to get the belt slots.");
        return false;
    }
    if (!slots->GetChildCount())
        return true;
    for (unsigned int i = 0; i < slots->GetChildCount(); ++i)
    {
        const XmlNode* child = slots->GetChild(i);
        if (child->MatchName(L"Cake") == true)
        {
            Cake* cake = new Cake();
            if (!cake->Init(i == 0 ? leftContainer : mainContainer))
            {
                Log(0x400001u, L"ConveyorBelt::FromXml() - Failed to initialize the cake.");
                delete cake;
                return false;
            }
            if (!static_cast<SerializableData*>(cake)->FromXml(child))
            {
                Log(0x400001u, L"ConveyorBelt::FromXml() - Failed to load the cake for the belt.");
                delete cake;
                return false;
            }
            SetCakePosition(static_cast<int>(i), cake);
            cakesArray.SetAt(i, cake);
        }
        else
        {
            cakesArray.SetAt(i, 0);
        }
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x0104a71d
bool ConveyorBelt::Init(const XmlNode* node, NodeBase* parent)
{
    Log(0x800000u, L"ConveyorBelt::Init()::pXML == %u", node);
    Log(0x800000u, L"ConveyorBelt::Init()::pParent == %u", parent);
    if (!node)
    {
        Log(0x400001u, L"ConveyorBelt::Init() - Passed in a null xml pointer.");
        Cleanup();
        return false;
    }
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!container)
    {
        Log(0x400001u, L"ConveyorBelt::Init() - Failed to create the container for the belt.");
        Cleanup();
        return false;
    }
    const XmlNode* leftBelt = node->XPathElementSearchSingle(L"/LeftBeltSprite");
    if (!leftBelt)
    {
        Log(0x400001u, L"%s - %s", L"ConveyorBelt::Init()", L"Couldn't load the left belt sprite node.");
        Cleanup();
        return false;
    }
    leftSprite = PurblePlaceUILoader::LoadGraphic(leftBelt, container, 0);
    if (!leftSprite)
    {
        Log(0x400001u, L"%s - %s", L"ConveyorBelt::Init()", L"Couldn't load the left belt sprite.");
        Cleanup();
        return false;
    }
    leftSprite->AddListener(this);
    wchar_t destination[128];
    if (!node->GetXmlString(destination, 0x80u, L"/LeftBeltAnim"))
    {
        Log(0x400001u, L"ConveyorBelt::Init() - Failed to get the left belt animation name.");
        Cleanup();
        return false;
    }
    unsigned int leftAnimation = ResourceAnimation::Create(destination, 0x80u);
    unsigned int added = leftSprite->AddAnimation(leftAnimation, false);
    animationID = static_cast<int>(added);
    leftSprite->StopAnimation(added);
    const XmlNode* mainBelt = node->XPathElementSearchSingle(L"/MainBeltSprite");
    if (!mainBelt)
    {
        Log(0x400001u, L"%s - %s", L"ConveyorBelt::Init()", L"Couldn't get the main belt sprite node.");
        Cleanup();
        return false;
    }
    for (unsigned int i = 0; i < 7; ++i)
    {
        NodeSprite* sprite = PurblePlaceUILoader::LoadGraphic(mainBelt, container, 0);
        if (!sprite)
        {
            Log(0x400001u, L"%s - %s", L"ConveyorBelt::Init()", L"Failed to create a sprite for the belt.");
            Cleanup();
            return false;
        }
        sprite->SetPosition(sprite->x + 99 * static_cast<int>(i), sprite->y);
        if (i == 6)
            sprite->SetAnimation(1u, true, true);
        mainBeltSprites.Add(sprite);
    }
    leftContainer = NodeBase::CreateFromType(ConUI::baseNodeType, container, true);
    if (!leftContainer)
    {
        Log(0x400001u, L"ConveyorBelt::Init() - Failed to create the left belt cake container.");
        Cleanup();
        return false;
    }
    const XmlNode* backWall = node->XPathElementSearchSingle(L"/BackWall");
    if (!backWall)
    {
        Log(0x400001u, L"%s - %s", L"ConveyorBelt::Init()", L"Failed to find the wall node.");
        Cleanup();
        return false;
    }
    if (wall)
    {
        wall->DeleteSelf();
        wall = 0;
    }
    wall = static_cast<NodeBase*>(PurblePlaceUILoader::LoadGraphic(backWall, container, 0));
    if (!wall)
    {
        Log(0x400001u, L"%s - %s", L"ConveyorBelt::Init()", L"Failed to load up the wall sprite.");
        Cleanup();
        return false;
    }
    if (!node->GetXmlString(destination, 0x80u, L"/MainBeltAnim"))
    {
        Log(0x400001u, L"ConveyorBelt::Init() - Failed to get the main belt animation.");
        Cleanup();
        return false;
    }
    unsigned int mainAnimation = ResourceAnimation::Create(destination, 0x80u);
    for (unsigned int i = 0; i < mainBeltSprites.count; ++i)
    {
        NodeBase* sprite = mainBeltSprites.data[i];
        unsigned int addedAnim = sprite->AddAnimation(mainAnimation, false);
        beltAnimations.Add(addedAnim);
        sprite->StopAnimation(addedAnim);
    }
    cakesArray.RemoveAll();
    for (unsigned int i = 0; i < 9; ++i)
        cakesArray.SetAt(i, 0);
    mainContainer = NodeBase::CreateFromType(ConUI::baseNodeType, container, true);
    if (!mainContainer)
    {
        Log(0x400001u, L"ConveyorBelt::Init() - Failed to create the main belt cake container.");
        Cleanup();
        return false;
    }
    return true;
}
