#include <new>
#include "stringconstants.h"
#include <wchar.h>
#pragma intrinsic(wcscmp)
#include "board.h"
#include "concentration.h"
#include "concentrationui.h"
#include "card.h"
#include "conrounddata.h"
#include "widgets.h"
#include "audio.h"
#include "serializabledata.h"
#include "tips.h"
// GLOBAL: PURBLEPLACE 0x010ba46c
static bool g_concentrationIntroShown = false;
#include "engine.h"
#include "xmlnode.h"
#include "../runtime/oberlib/logging.h"

// FUNCTION: PURBLEPLACE 0x0104425b
unsigned int Board::GetTimeID()
{
    return timeID;
}

int Board::GetRevealDuration()
{
    return revealDuration;
}
// FUNCTION: PURBLEPLACE 0x0106621e
void Board::XMLConstants(const XmlNode* node)
{
    const XmlNode* constantsNode = node->XPathElementSearchSingle(L"/Constants");
    if (!constantsNode)
        return;
    happyChefDuration = constantsNode->GetXmlInt(L"/HappyChefDuration", -1);
    sneakFrequency = 30 * constantsNode->GetXmlInt(L"/SneakPeakIconFreq", -1);
    sneakDuration = 30 * constantsNode->GetXmlInt(L"/SneakPeakIconDur", -1);
    borderWidth = constantsNode->GetXmlInt(L"/BoardBorderWidth", -1);
    borderHeight = constantsNode->GetXmlInt(L"/BoardBorderHeight", -1);
    normalPoints = constantsNode->GetXmlInt(L"/MatchPointsNormal", -1);
    sadChefPoints = constantsNode->GetXmlInt(L"/MatchPointsSadChef", -1);
    blenderPoints = constantsNode->GetXmlInt(L"/MatchPointsBlender", -1);
    trickyPoints = constantsNode->GetXmlInt(L"/MatchPointsTricky", -1);
    superTrickyPoints = constantsNode->GetXmlInt(L"/MatchPointsSuperTricky", -1);
    sneakBonusPoints = constantsNode->GetXmlInt(L"/SneakMatchBonus", -1);
    revealDuration = constantsNode->GetXmlInt(L"/RevealDuration", -1);
    defaultRevealPeak = constantsNode->GetXmlInt(L"/SneakRevealDuration", -1);
    timeBonusPercent = constantsNode->GetXmlInt(L"/TimeBonusPercent", -1);
    sneakTimePercent = constantsNode->GetXmlInt(L"/SneakTimeDecrement", -1);
}
// FUNCTION: PURBLEPLACE 0x0106636c
void Board::DoFlyIntoJar(int x, int y)
{
    jar->DoFlyIntoJar(x + 150, y + 2);
}

// FUNCTION: PURBLEPLACE 0x0106638d
void Board::MatchMade(int difficulty, int cardType, bool sneakBonus)
{
    if (round->GetCardsLeft() <= 3)
        lowCards = true;

    unsigned int points;
    switch (cardType)
    {
    case 0:
        points = normalPoints;
        break;
    case 3:
        points = normalPoints;
        break;
    case 4:
        points = trickyPoints;
        break;
    case 5:
        points = superTrickyPoints;
        break;
    case 6:
        GameAudio::PlaySoundProto(0x77, false, 0);
        points = normalPoints;
        break;
    default:
        points = normalPoints;
        break;
    }

    if (difficulty > 1)
    {
        if (difficulty == 2)
            points *= 2;
    }
    else
    {
        points *= 3;
    }
    if (sneakBonus)
        points += sneakBonusPoints;

    round->AddPoints(points);
    Log(0x8000000u, L"Match Points: %d", points);
    Log(0x8000000u, L"Game Score: %d", round->GetPoints());
}
// FUNCTION: PURBLEPLACE 0x0106643e
void Board::DoTimeBonus()
{
    if (round->IsTimed())
    {
        GameAudio::PlaySoundProto(0x77, false, 0);
        double fraction = timeBonusPercent / 200.0;
        int bonus = static_cast<int>(fraction * static_cast<double>(settings->totalTime));
        timeBar->PlayBonusAnim();
        int maxTime = settings->totalTime;
        int left = round->GetTimeLeft();
        if (bonus + left < maxTime)
            round->SetTimeLeft(bonus + round->GetTimeLeft());
        else
            round->SetTimeLeft(maxTime + 1);
    }
}

// FUNCTION: PURBLEPLACE 0x010664b7
void Board::SneakRemoveTime()
{
    float fraction = static_cast<float>(static_cast<double>(sneakTimePercent) / percentScale);
    int delta = static_cast<int>(fraction * static_cast<double>(settings->totalTime));
    if (round->GetTimeLeft() - delta > 0)
        round->SetTimeLeft(round->GetTimeLeft() - delta);
    else
        round->SetTimeLeft(0);
}

// FUNCTION: PURBLEPLACE 0x01066509
unsigned int Board::GetJokerID()
{
    return jokerID;
}

// FUNCTION: PURBLEPLACE 0x01066510
void Board::SetRevealPeakDefault()
{
    revealPeak = defaultRevealPeak;
}

// FUNCTION: PURBLEPLACE 0x0106651d
unsigned int Board::GetMixerID()
{
    return mixerID;
}

// FUNCTION: PURBLEPLACE 0x01066524
unsigned int Board::GetChefID()
{
    return chefID;
}

// FUNCTION: PURBLEPLACE 0x0106652b
void Board::ForceLose()
{
    round->SetTimeLeft(1);
}

// FUNCTION: PURBLEPLACE 0x0106675a
Board::Board()
    : settings(0), layout(0), round(0), container(0), playArea(0), sneak(new SneakPeakArea()), timeBar(new TimeBar()),
      progress(new ProgressMeter()), jar(new Jar()), professor(new Professor()), selected(0), firstReveal(0),
      pendingCard(0), cardDefinitions(0), totalMatches(0), timerRunning(false), lowCards(false), introStopped(false),
      mixerID(0), timeID(0), jokerID(0), chefCakeID(-1), chefID(0), revealPeak(0), defaultRevealPeak(0),
      timeBonusPercent(0), sneakTimePercent(0), specialMatch(false), focusRow(-1), focusColumn(-1), introDone(0),
      sneakIconState(0)
{
    for (int i = 0; i < 3; ++i)
        difficulties[i] = new Difficulty();
    sneakCounter = scale = 0;
    remainingSpecialCards = sparkFrames = 0;
}
// FUNCTION: PURBLEPLACE 0x01066989
bool Board::Init(const XmlNode* node)
{
    Log(0x8000000u, L"Board::Init()");
    introDone = 0;
    round = g_pConcentrationGame->round;
    for (int i = 0; i < 4; ++i)
    {
        CardBacks* backs = new CardBacks();
        this->backs.Add(backs);
        backs->Init(i);
    }
    XMLConstants(node);
    const XmlNode* modes = node->XPathElementSearchSingle(L"/DifficultyModes");
    if (!modes)
        return false;
    const wchar_t* names[] = {L"/Beginner", L"/Intermediate", L"/Advanced"};
    for (int i = 0; i < 3; ++i)
    {
        const XmlNode* mode = modes->XPathElementSearchSingle(names[i]);
        if (!mode)
            return false;
        difficulties[i]->Init(mode);
        difficulties[i]->difficultyIndex = i;
    }
    cardDefinitions = g_pXmlManager->GetXml(L"UI\\Concentration\\Cards.xml");
    if (!cardDefinitions)
        return false;
    sneak->Init(this);
    timeBar->Init(this);
    progress->Init();
    jar->Init(this);
    professor->Init();
    return true;
}
// FUNCTION: PURBLEPLACE 0x01066ace
void Board::BuildCardLists()
{
    regularIDs.RemoveAll();
    trickyIDs.RemoveAll();
    trickierIDs.RemoveAll();
    if (!cardDefinitions)
        return;
    for (unsigned int i = 0; i < cardDefinitions->GetChildCount(); ++i)
    {
        const XmlNode* child = cardDefinitions->GetChild(i);
        int type = child->GetXmlInt(L"/type", -1);
        unsigned int id = child->GetXmlInt(L"/id", -1);
        switch (type)
        {
        case 1:
            chefID = id;
            break;
        case 3:
            mixerID = id;
            break;
        case 4:
            trickyIDs.Add(id);
            break;
        case 5:
            trickierIDs.Add(id);
            break;
        case 6:
            timeID = id;
            break;
        case 7:
            specialID = id;
            break;
        case 8:
            jokerID = id;
            break;
        default:
            regularIDs.Add(id);
            break;
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01066c12
bool Board::InitUI(bool reset, NodeBase* parent)
{
    if (!cards.count)
        return false;
    ConUILoader* loader = g_pConcentrationGame->uiLoader;
    if (!g_pConcentrationGame->uiInitialized)
    {
        container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
        if (!container)
            return false;
        playArea = loader->LoadPlayArea(container);
        if (!playArea)
            return false;
        playArea->SetAccessible(true, 0x28);
        playArea->SetAccessName(L"|55420|Board|Tile Container");
    }
    sparkFrames = loader->GetBoardSparkFrames();
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        if (!cards.data[i]->InitUI(reset, playArea))
            return false;
    }
    if (!timeBar->InitUI(container) || !sneak->InitUI(container) || !jar->InitUI(container) ||
        !progress->InitUI(container) || !professor->InitUI(container))
        return false;
    selected = cards.data[0];
    g_pConcentrationGame->uiInitialized = true;
    if (!introStopped && reset)
    {
        g_pRenderManager->Render(true);
        GameAudio::PlaySoundProto(0x71, false, 0);
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x01066d13
void Board::GetCardFromID(int id)
{
    Card* card = new Card();
    card->Init(cardDefinitions, id, true);
    cards.Add(card);
}
// FUNCTION: PURBLEPLACE 0x01066d68
void Board::DoMixer()
{
    if (specialMatch || !layout || layout->numCols <= 0)
        return;
    Array<Card*> candidates;
    for (unsigned int i = 0; i < cards.count; ++i)
        candidates.Add(cards.data[i]);

    focusRow = focusColumn = -1;
    for (unsigned int slot = 0; slot < cards.count; ++slot)
    {
        const unsigned int index = rand() % candidates.count;
        Card* card = candidates.data[index];
        candidates.Remove(index);
        const unsigned int row = slot / layout->numCols;
        const unsigned int column = slot % layout->numCols;
        NodeBase* focus = g_pUserInterface->GetCurrentFocus();
        if (focus && card->GetTabIndex() == focus->GetTabIndex())
        {
            focusRow = card->row;
            focusColumn = card->column;
            g_pUserInterface->ClearFocus();
        }
        else
        {
            card->restoreFocus = row == focusRow && column == focusColumn;
        }
        card->x = column * (layout->xSpacing + card->width) + layout->xSpacing + 13;
        card->y = row * (layout->ySpacing + card->height) + layout->ySpacing + 13;
        card->row = row;
        card->column = column;
        card->mixerActive = 1;
        card->moveFrame = 0;
        card->SetCardBackAccessibility();
        card->SetupFaceAccessibility();
        card->MoveToFront();
        card->clicks = 0;
    }
}
// FUNCTION: PURBLEPLACE 0x01066f28
int Board::GetChefCakeID()
{
    Array<int> uniqueFaceIDs(16);
    Array<int> counts(16);
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        Card* card = cards.data[i];
        if (card->chefItem && card->state != Card::Matched)
        {
            int faceID = card->faceID;
            unsigned int index = 0;
            while (index < uniqueFaceIDs.count && uniqueFaceIDs.data[index] != faceID)
                ++index;
            if (index < uniqueFaceIDs.count)
            {
                ++counts.data[index];
            }
            else
            {
                uniqueFaceIDs.Add(faceID);
                counts.Add(1);
            }
        }
    }
    int bestIndex = 0;
    for (unsigned int i = 0; i < counts.count; ++i)
    {
        if (counts.data[i] > counts.data[bestIndex])
            bestIndex = i;
    }
    if (uniqueFaceIDs.count)
        return uniqueFaceIDs.data[bestIndex];
    return -1;
}

// FUNCTION: PURBLEPLACE 0x0106700f
__declspec(noinline) int Board::PickCard(int type)
{
    Array<unsigned int>* pool = 0;
    switch (type)
    {
    case 0:
        pool = &regularIDs;
        break;
    case 4:
        pool = &trickierIDs;
        break;
    case 5:
        pool = &trickyIDs;
        break;
    default:
        return 0;
    }
    if (!pool->count)
        return 0;
    unsigned int index = rand() % pool->count;
    int id = pool->data[index];
    pool->Remove(index);
    return id;
}

// FUNCTION: PURBLEPLACE 0x0106707e
int Board::GetTabIndex()
{
    if (!selected)
        return cards.data[0]->GetTabIndex();
    return selected->GetTabIndex();
}

// FUNCTION: PURBLEPLACE 0x01067091
int Board::GetCardIndexByRowCol(unsigned int row, unsigned int column)
{
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        if (cards.data[i]->row == row && cards.data[i]->column == column)
            return i;
    }
    return -1;
}
// FUNCTION: PURBLEPLACE 0x010670c7
bool Board::ToXml(XmlNode* node)
{
    if (!node || !jar || !jar->foreground)
        return false;
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"BoardData");
    if (!root)
        return false;
    const unsigned int sneakIndex = pendingCard && pendingCard->index < cards.count ? pendingCard->index : 99999;
    if (!SerializableData::AppendUInt(root, L"BoardState", introDone) ||
        !SerializableData::AppendUInt(root, L"PeakCounter", revealPeak) ||
        !SerializableData::AppendUInt(root, L"SneakIconCard", sneakIndex) ||
        !SerializableData::AppendUInt(root, L"SneakIconCounter", sneakCounter) ||
        !SerializableData::AppendUInt(root, L"SneakIconState", sneakIconState) ||
        !SerializableData::AppendUInt(root, L"Scale", scale) ||
        !SerializableData::AppendUInt(root, L"JarFrame", jar->foreground->currentFrame) ||
        !SerializableData::AppendUInt(root, L"ChefCakeID", chefCakeID))
        return false;
    XmlNode* cardsNode = SerializableData::AppendEmptyNode(root, L"CardsData");
    if (!cardsNode)
        return false;
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        if (!cards.data[i]->ToXml(cardsNode))
            return false;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x0106722a
void Board::ForceSpecialCardMatch()
{
    specialMatch = true;
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        if (cards.data[i]->state == Card::FaceDown)
        {
            cards.data[i]->forceMatch = true;
            cards.data[i]->FlipForward();
            int otherIndex = cards.data[i]->FindOtherMatch(cards.data[i]->faceID, i);
            if (otherIndex != -1)
            {
                if (cards.data[otherIndex])
                {
                    cards.data[i]->matchPartner = cards.data[otherIndex];
                    cards.data[otherIndex]->forceMatch = true;
                    cards.data[otherIndex]->FlipForward();
                }
            }
        }
    }
}

// FUNCTION: PURBLEPLACE 0x010672b2
void Board::DoSneakCounter()
{
    if (revealPeak > 0)
    {
        --revealPeak;
        if (revealPeak <= 0)
        {
            for (unsigned int i = 0; i < totalMatches; ++i)
            {
                if (cards.data[i]->sneakPeek)
                {
                    cards.data[i]->sneakPeek = false;
                    cards.data[i]->FlipBack();
                }
            }
        }
    }
}
// FUNCTION: PURBLEPLACE 0x010672fc
void Board::ClearAllSneakIcons()
{
    for (unsigned int i = 0; i < cards.count; ++i)
        cards.data[i]->sneakIcon = false;
}

// FUNCTION: PURBLEPLACE 0x01067314
bool Board::CheckWinState()
{
    return round->GetMatchCount() >= cards.count;
}

// FUNCTION: PURBLEPLACE 0x0106732a
void Board::SneakPeaker()
{
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        Card* card = cards.data[i];
        int state = card->state;
        if (state == Card::FaceDown || state == Card::TurningDown)
        {
            card->sneakPeek = true;
            card->FlipForward();
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01067376
bool Board::SneakPeakCheck()
{
    if (selected)
        return false;
    if (introDone != 1)
        return false;
    unsigned int count = totalMatches;
    if (!count)
        return false;
    unsigned int zeros = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        int state = cards.data[i]->state;
        if (!state)
            ++zeros;
        else if (state == Card::Intro)
            return false;
    }
    if (zeros)
        return true;
    return false;
}
// FUNCTION: PURBLEPLACE 0x010673c1
void Board::SelectSneakCard()
{
    if (!cards.count || !round)
        return;
    if (static_cast<double>(round->GetMatchCount()) / cards.count * percentScale > 75.0)
        return;
    sneakCounter = sneakDuration;
    Array<Card*> candidates;
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        if (cards.data[i]->state != Card::Matched)
            candidates.Add(cards.data[i]);
    }
    if (candidates.count)
    {
        pendingCard = candidates.data[rand() % candidates.count];
        pendingCard->sneakIcon = true;
    }
}
// FUNCTION: PURBLEPLACE 0x0106748d
void Board::ForceWin()
{
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        if (cards.data[i]->state != Card::Matched)
        {
            cards.data[i]->forceMatch = true;
            cards.data[i]->FlipForward();
        }
    }
}

// FUNCTION: PURBLEPLACE 0x010674c7
void Board::StopIntroAnimation()
{
    GameAudio::StopAllSounds();
    introDone = 1;
    for (unsigned int i = 0; i < cards.count; ++i)
        cards.data[i]->StopIntroAnimation();
    introStopped = false;
}

// FUNCTION: PURBLEPLACE 0x010674fe
void Board::SparkAnimate()
{
    for (unsigned int i = 0; i < sparks.count;)
    {
        if (sparks.data[i]->Update())
        {
            ++i;
        }
        else
        {
            delete sparks.data[i];
            sparks.Remove(i);
        }
    }
}

// FUNCTION: PURBLEPLACE 0x01067552
void Board::FixZOrdering()
{
    if (!layout || layout->numCols <= 0)
        return;
    for (unsigned int slot = 0; slot < cards.count; ++slot)
    {
        const int index = GetCardIndexByRowCol(slot / layout->numCols, slot % layout->numCols);
        if (index >= 0)
            cards.data[index]->MoveToFront();
    }
}
// FUNCTION: PURBLEPLACE 0x0106759e
void Board::ForceSneakHide()
{
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        if (cards.data[i]->sneakPeek)
        {
            cards.data[i]->OnHide();
            cards.data[i]->sneakPeek = false;
        }
    }
    g_pRenderManager->Render(true);
}

void Board::HandleEvent(Event* event)
{
    (void)event;
}

void Board::ClearCards()
{
    for (unsigned int i = 0; i < cards.count; ++i)
        delete cards.data[i];
    for (unsigned int i = 0; i < sparks.count; ++i)
        delete sparks.data[i];
    cards.RemoveAll();
    sparks.RemoveAll();
    availableIDs.RemoveAll();
    chosenIDs.RemoveAll();
    regularIDs.RemoveAll();
    trickyIDs.RemoveAll();
    trickierIDs.RemoveAll();
    selected = firstReveal = pendingCard = 0;
}

// FUNCTION: PURBLEPLACE 0x010675dc
Board::~Board()
{
    ClearCards();
    for (unsigned int i = 0; i < backs.count; ++i)
        delete backs.data[i];
    for (int i = 0; i < 3; ++i)
        delete difficulties[i];
    delete timeBar;
    delete progress;
    delete professor;
    delete jar;
    delete sneak;
}

// FUNCTION: PURBLEPLACE 0x0106775e
void Board::FreeUI()
{
    sneak->FreeUI();
    timeBar->FreeUI();
    progress->FreeUI();
    jar->FreeUI();
    professor->FreeUI();
    ClearCards();
    if (container)
        container->DeleteSelf();
    container = 0;
    playArea = 0;
}
// FUNCTION: PURBLEPLACE 0x010677f0
void Board::GetCardList()
{
    availableIDs.RemoveAll();
    int tricky = layout->numTricky;
    int trickier = layout->numTrickier;
    for (unsigned int i = 0; i < totalMatches / 2 && i < 128; ++i)
    {
        wchar_t symbol = settings->cardPairs[i];
        if (!symbol)
            break;
        unsigned int id;
        if (symbol == L'Z')
            id = rand() % 10 >= 5 ? jokerID : chefID;
        else if (i && symbol == settings->cardPairs[i - 1])
            id = availableIDs.data[availableIDs.count - 1];
        else if (symbol == L'P')
            id = chefID;
        else if (symbol == L'T')
            id = timeID;
        else if (symbol == L'M')
            id = mixerID;
        else if (symbol == L'J')
            id = jokerID;
        else if (trickier > 0)
        {
            id = PickCard(5);
            --trickier;
        }
        else if (tricky > 0)
        {
            id = PickCard(4);
            --tricky;
        }
        else
            id = PickCard(0);
        availableIDs.Add(id);
        availableIDs.Add(id);
    }
}
// FUNCTION: PURBLEPLACE 0x01067977
void Board::DoSneakIconCounter()
{
    int count = sneakCounter;
    if (count <= 0)
    {
        if (sneakIconState)
            return;
        sneakCounter = sneakFrequency;
        return;
    }
    int state = sneakIconState;
    if (state == 2)
        return;
    if (timerRunning)
    {
        int next = count - 1;
        sneakCounter = next;
        if (next <= 0)
        {
            Card* card = pendingCard;
            if (!card)
            {
                sneakIconState = 1;
                ClearAllSneakIcons();
                SelectSneakCard();
                return;
            }
            if (state != 1)
                return;
            sneakIconState = 0;
            card->sneakIcon = false;
            pendingCard = 0;
            sneakCounter = sneakFrequency;
        }
    }
}
// FUNCTION: PURBLEPLACE 0x010679eb
void Board::CleanUpLevel()
{
    g_pUserInterface->ClearFocusAndLastFocus();
    Log(0x8000000u, L"ConcentrationGame::CleanUpLevel()");
    ClearCards();
    jar->CleanUpLevel();
    specialMatch = false;
    totalMatches = 0;
    remainingSpecialCards = 0;
}

// FUNCTION: PURBLEPLACE 0x01067abc
void Board::ShuffleCards()
{
    if (layout->numRows <= 0 || layout->numCols <= 0)
        return;
    const int width = (430 - layout->xSpacing * (layout->numRows + 1)) / layout->numRows;
    const int height = (434 - layout->ySpacing * (layout->numCols + 1)) / layout->numCols;
    const unsigned int sourceWidth = g_pConcentrationGame->uiLoader->GetCardWidth();
    if (!sourceWidth)
        return;
    scale = static_cast<int>(static_cast<double>(width) / sourceWidth * percentScale);
    GetCardList();
    if (totalMatches & 1)
        availableIDs.Add(jokerID);
    if (availableIDs.count != totalMatches)
        return;
    chosenIDs.RemoveAll();
    while (availableIDs.count)
    {
        unsigned int index = rand() % availableIDs.count;
        chosenIDs.Add(availableIDs.data[index]);
        availableIDs.Remove(index);
    }
    for (unsigned int i = 0; i < chosenIDs.count; ++i)
    {
        GetCardFromID(chosenIDs.data[i]);
        Card* card = cards.data[i];
        card->index = i;
        card->row = i / layout->numCols;
        card->column = i % layout->numCols;
        card->x = card->column * (layout->xSpacing + width) + layout->xSpacing + 13;
        card->y = card->row * (layout->ySpacing + height) + layout->ySpacing + 13;
        card->width = width;
        card->height = height;
        card->scale = scale;
    }
}

// FUNCTION: PURBLEPLACE 0x01067c68
void Board::Update(float deltaTime)
{
    if (g_pConcentrationGame->state == 4)
        return;
    if (introDone)
    {
        if (introDone == 1 && !g_pConcentrationGame->loadedStats && !g_concentrationIntroShown)
        {
            g_concentrationIntroShown = true;
            professor->DisplayIntro();
        }
    }
    else if (introStopped)
    {
        StopIntroAnimation();
    }
    else if (cards.count)
    {
        unsigned int i = 0;
        while (i < cards.count && cards.data[i]->state != Card::Intro)
            ++i;
        if (i == cards.count)
        {
            professor->DisplayIntro();
            introDone = 1;
        }
    }

    if (timerRunning && round->GetMatchCount() < totalMatches)
        round->SetTimeLeft(round->GetTimeLeft() - 1);

    round->SetMatchCount(0);
    remainingSpecialCards = 0;
    for (unsigned int i = 0; i < cards.count; ++i)
    {
        Card* card = cards.data[i];
        if (!card)
            continue;
        card->Update(deltaTime);
        if (card->state == Card::Matched)
            round->SetMatchCount(round->GetMatchCount() + 1);
        else if (card->faceID == jokerID || card->faceID == mixerID)
            ++remainingSpecialCards;
    }
    if (round->GetCardsLeft() <= remainingSpecialCards)
        ForceSpecialCardMatch();

    if (settings->totalTime > 0 && round->IsTimed() && round->GetTimeLeft() <= 0 && g_pConcentrationGame->state != 3)
    {
        g_pConcentrationGame->SetState(3);
        return;
    }
    progress->Update();
    sneak->Update(deltaTime);
    DoSneakCounter();
    DoSneakIconCounter();
    professor->Update(deltaTime);
    timeBar->Updater(deltaTime);
    SparkAnimate();
    jar->Update(deltaTime);
}
// FUNCTION: PURBLEPLACE 0x01067e48
void Board::NewLevel()
{
    Log(0x8000000u, L"ConcentrationGame::NewLevel()");
    if (!settings || !settings->next)
        return;
    round->UpdateAllGameMatches();
    round->CalcRoundTimeBonus();
    CleanUpLevel();
    settings = settings->next;
    timerRunning = false;
    unsigned int level = round->GetLevel();
    round->SetLevel(level + 1);
    g_pConcentrationGame->NewLevel();
}
// FUNCTION: PURBLEPLACE 0x01067ea6
void Board::CleanUpGame()
{
    Log(0x8000000u, L"ConcentrationGame::CleanUpGame()");
    round->ResetToDefault();
    sneak->CleanUpGame();
    progress->CleanUpGame();
    CleanUpLevel();
    professor->Reset();
    g_pConcentrationGame->tipManager->HideTip();
}

// FUNCTION: PURBLEPLACE 0x01067ef1
void Board::InitLevel(bool reset)
{
    ConRoundData* roundData = round;
    timerRunning = false;
    if (roundData->GetLevel())
        g_pConcentrationGame->SetHasGameStarted(true);
    lowCards = false;
    if (reset)
    {
        ClearCards();
        sneakIconState = 1;
        firstReveal = 0;
        roundData->SetMatchCount(0);
        revealPeak = 0;
    }
    totalMatches = layout->numCols * layout->numRows;
    BuildCardLists();
    if (reset)
    {
        ShuffleCards();
        SelectSneakCard();
        for (unsigned int i = 0; i < cards.count; ++i)
        {
            if (!introStopped)
                cards.data[i]->introDelay = rand() % 60;
        }
        roundData->SetTimeLeft(settings->totalTime);
    }
}

// FUNCTION: PURBLEPLACE 0x01067fbb
bool Board::InitGame(bool reset)
{
    introStopped = false;
    unsigned int difficulty = g_pConcentrationGame->GetGameDifficulty();
    if (difficulty >= 3)
        difficulty = 0;
    layout = difficulties[difficulty];
    settings = layout->levels;
    if (!settings || layout->numCols <= 0 || layout->numRows <= 0)
        return false;
    round->SetDifficulty(difficulty);
    if (reset)
    {
        round->SetLevel(0);
        round->SetTokensLeft(layout->numStartTokens);
        round->SetPoints(0);
        round->ResetToDefault();
        g_pConcentrationGame->SetHasGameStarted(false);
    }
    InitLevel(reset);
    return !reset || cards.count == totalMatches;
}

bool Board::RestoreCards(const XmlNode* data)
{
    if (!data || !round || !layout)
        return false;
    const int savedState = data->GetXmlInt(L"/BoardState", -1);
    const XmlNode* savedCards = data->XPathElementSearchSingle(L"/CardsData");
    if (savedState < 0 || savedState > 5 || !savedCards || !totalMatches || savedCards->GetChildCount() != totalMatches)
        return false;

    Level* level = layout->levels;
    for (unsigned int i = 0; level && i < round->GetLevel(); ++i)
        level = level->next;
    if (!level)
        return false;

    ClearCards();
    settings = level;
    introDone = savedState;
    revealPeak = data->GetXmlInt(L"/PeakCounter", -1);
    sneakCounter = data->GetXmlInt(L"/SneakIconCounter", -1);
    chefCakeID = data->GetXmlInt(L"/ChefCakeID", -1);
    scale = data->GetXmlInt(L"/Scale", -1);
    for (unsigned int i = 0; i < totalMatches; ++i)
    {
        Card* card = new Card();
        if (!card->FromXml(savedCards->GetChild(i)) || card->index != i || card->row >= layout->numRows ||
            card->column >= layout->numCols || !card->Init(cardDefinitions, card->faceID, false))
        {
            delete card;
            ClearCards();
            return false;
        }
        cards.Add(card);
    }
    const unsigned int sneakIndex = data->GetXmlInt(L"/SneakIconCard", -1);
    sneakIconState = 0;
    if (sneakIndex < cards.count)
    {
        pendingCard = cards.data[sneakIndex];
        pendingCard->sneakIcon = true;
        sneakIconState = 1;
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0106806d
bool Board::FromXml(const XmlNode* node)
{
    if (!node || !g_pConcentrationGame->gameXml)
        return false;
    const XmlNode* data = node->XPathElementSearchSingle(L"/BoardData");
    if (!data || !Init(g_pConcentrationGame->gameXml) || !InitGame(false))
        return false;
    if (!RestoreCards(data) || !InitUI(false, g_pConcentrationGame->gameRoot))
        return false;
    jar->DoFiller();
    FixZOrdering();
    g_pConcentrationGame->SetHasGameStarted(true);
    timerRunning = false;
    firstReveal = 0;
    timeBar->CalculateTimer();
    return true;
}
