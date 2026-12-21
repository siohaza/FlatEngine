#include <new>
#include "stringconstants.h"
#include <math.h>
#include "concentration.h"
#include "concentrationui.h"
#include "../runtime/oberlib/dialog.h"
#include "card.h"
#include "board.h"
#include "engine.h"
#include "conrounddata.h"
#include "xmlnode.h"
#include "../runtime/oberlib/logging.h"
#include "serializabledata.h"
#include "audio.h"
#include "widgets.h"
#include "tips.h"

#pragma intrinsic(fabs, wcscmp, abs)
extern const double percentScale;

// FUNCTION: PURBLEPLACE 0x0105c9cd
unsigned int Card::GetTabIndex()
{
    if (state == FaceDown)
        return back->GetTabIndex();
    if (state == Matched)
        return matched->GetTabIndex();
    if (state == FaceUp)
        return front->GetTabIndex();
    if (front->visible)
        return front->GetTabIndex();
    if (back->visible)
        return back->GetTabIndex();
    if (matched->visible)
        return matched->GetTabIndex();
    return -1;
}

// GLOBAL: PURBLEPLACE 0x01029d38
extern const wchar_t bonusFaceFormat[] = L"|60472|ConAccesibility|Row %1!d!, Column %2!d!: %3!s! Bonus Icon";

// GLOBAL: PURBLEPLACE 0x01029dc0
extern const wchar_t cardFaceFormat[] = L"|55588|ConAccesibility|Row %1!d!, Column %2!d!: %3!s!";

// FUNCTION: PURBLEPLACE 0x0105ca1b
void Card::SetupFaceAccessibility()
{
    unsigned int displayRow = row + 1;
    unsigned int displayColumn = column + 1;
    unsigned int role = front->GetAccessRole();
    front->SetAccessible(true, role);
    wchar_t* feature = LocalizeMessage(featureName);
    wchar_t* text;
    if (!sneakIcon)
        text = LocalizeMessage(cardFaceFormat, displayRow, displayColumn, feature, 128);
    else
        text = LocalizeMessage(bonusFaceFormat, displayRow, displayColumn, feature, 128);
    front->SetAccessName(text);
    LocalFree(feature);
    LocalFree(text);
}

// FUNCTION: PURBLEPLACE 0x0105ca9a
bool Card::ToXml(XmlNode* node)
{
    XmlNode* root = SerializableData::AppendEmptyNode(node, L"CardData");
    if (!root)
        return false;

    const bool matchedCard = unavailable || state == Fading || state == Matched;
    if (!matchedCard && (state == FaceUp || state == TurningUp))
    {
        round->SetClicks(round->GetClicks() - 1);
        --clicks;
    }

    return SerializableData::AppendUInt(root, L"ID", faceID) &&
           SerializableData::AppendBool(root, L"Peaking", sneakPeek) &&
           SerializableData::AppendUInt(root, L"CurMoveCount", moveFrame) &&
           SerializableData::AppendBool(root, L"ForceMatch", forceMatch) &&
           SerializableData::AppendUInt(root, L"Index", index) &&
           SerializableData::AppendUInt(root, L"Column", column) && SerializableData::AppendUInt(root, L"Row", row) &&
           SerializableData::AppendUInt(root, L"CardState", matchedCard ? Matched : FaceDown) &&
           SerializableData::AppendUInt(root, L"LastCardState", previousState) &&
           SerializableData::AppendUInt(root, L"Clicks", clicks) &&
           SerializableData::AppendBool(root, L"SneakIcon", sneakIconVisible) &&
           SerializableData::AppendUInt(root, L"SneakIconTimer", static_cast<unsigned int>(sneakIconTimer)) &&
           SerializableData::AppendUInt(root, L"x", x) && SerializableData::AppendUInt(root, L"y", y) &&
           SerializableData::AppendUInt(root, L"scale", scale) && SerializableData::AppendUInt(root, L"index", index) &&
           SerializableData::AppendUInt(root, L"width", width) && SerializableData::AppendUInt(root, L"height", height);
}
// FUNCTION: PURBLEPLACE 0x0105ccfe
bool Card::FromXml(const XmlNode* node)
{
    if (!node)
        return false;
    faceID = node->GetXmlInt(L"/ID", -1);
    sneakPeek = node->GetXmlBool(L"/Peaking", false);
    moveFrame = node->GetXmlInt(L"/CurMoveCount", -1);
    forceMatch = node->GetXmlBool(L"/ForceMatch", false);
    index = node->GetXmlInt(L"/index", node->GetXmlInt(L"/Index", -1));
    column = node->GetXmlInt(L"/Column", -1);
    row = node->GetXmlInt(L"/Row", -1);
    state = node->GetXmlInt(L"/CardState", -1);
    previousState = node->GetXmlInt(L"/LastCardState", state);
    clicks = node->GetXmlInt(L"/Clicks", node->GetXmlInt(L"/m_iClicks", -1));
    sneakIconVisible = node->GetXmlBool(L"/SneakIcon", false);
    sneakIconTimer = static_cast<float>(node->GetXmlInt(L"/SneakIconTimer", -1));
    x = node->GetXmlInt(ConUI::pathX, -1);
    y = node->GetXmlInt(ConUI::pathY, -1);
    scale = node->GetXmlInt(ConUI::pathScale, -1);
    width = node->GetXmlInt(L"/width", -1);
    height = node->GetXmlInt(L"/height", -1);
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105ce46
bool Card::isMatch(Card* other)
{
    if (!other)
        return false;
    const int joker = board->GetJokerID();
    return faceID == other->faceID || faceID == joker || other->faceID == joker;
}

// FUNCTION: PURBLEPLACE 0x0105ce8d
void Card::FlipForward()
{
    if (state == Matched || state == Fading)
        return;
    GameAudio::PlaySoundProto(0x73, false, 0);
    if (state == TurningUp)
        return;
    if (sneakIcon)
    {
        board->sneakIconState = 2;
        sneakIndicator->SetVisible(false);
    }
    round->SetClicks(round->GetClicks() + 1);
    state = TurningUp;
    shadow->SetXScale(100);
}

// FUNCTION: PURBLEPLACE 0x0105cf05
void Card::FlipBack()
{
    if (state != FaceUp && state != JokerMatch)
        return;
    glow->SetVisible(false);
    if (sneakIcon)
        sneakIndicator->SetVisible(false);
    front->SetXScale(100);
    state = TurningDown;
    shadow->SetXScale(100);
}

// FUNCTION: PURBLEPLACE 0x0105cf60
bool Card::DoMixerCheck()
{
    int face = faceID;
    if (face != board->GetMixerID() || round->GetCardsLeft() <= 3)
        return false;
    GameAudio::PlaySoundProto(0x70, false, 0);
    board->DoMixer();
    return true;
}
// FUNCTION: PURBLEPLACE 0x0105cf9e
void Card::StopIntroAnimation()
{
    introImage->SetVisible(false);
    NodeBase* other = matched;
    state = previousState;
    other->SetVisible(false);
    back->SetVisible(true);
}

// FUNCTION: PURBLEPLACE 0x0105cfd5
void Card::DoFadingMatch()
{
    if (state != Fading)
        return;
    NodeSprite* face = static_cast<NodeSprite*>(front);
    NodeSprite* reverse = static_cast<NodeSprite*>(back);
    if (face->alpha > 10)
    {
        face->SetAlpha(face->alpha + 10);
        reverse->SetAlpha(reverse->alpha - 10);
        return;
    }
    front->SetVisible(false);
    state = Matched;
    back->SetVisible(false);
    board->DoFlyIntoJar(container->x, container->y);
    matched->SetVisible(true);
    if (board->selected == this)
        g_pUserInterface->SetFocus(matched);
}

// FUNCTION: PURBLEPLACE 0x0105d073
void Card::MoveToFront()
{
    container->MoveToFront();
}

// FUNCTION: PURBLEPLACE 0x0105d07b
int Card::GetWidth()
{
    return width;
}

// FUNCTION: PURBLEPLACE 0x0105d07f
int Card::GetHeight()
{
    return height;
}

// FUNCTION: PURBLEPLACE 0x0105d083
void Card::PlayBonusAnim()
{
    bonusMovie->SetPlaying(true);
    bonusMovie->Show();
    bonusFrame = 0;
    container->MoveToFront();
    bonusGlow->SetVisible(true);
    static_cast<NodeSprite*>(bonusGlow)->SetAlpha(0);
}
// FUNCTION: PURBLEPLACE 0x0105d0c6
void Card::UpdateBonusAnim(float deltaTime)
{
    if (!bonusMovie || !bonusMovie->playing)
        return;
    bonusMovie->Update(deltaTime);
    if (!bonusMovie->playing)
    {
        bonusMovie->ResetAndHide();
        bonusGlow->SetVisible(false);
        bonusCover->SetVisible(false);
        bonusFrame = 0;
        board->FixZOrdering();
        return;
    }
    ++bonusFrame;
    NodeSprite* glowSprite = static_cast<NodeSprite*>(bonusGlow);
    if (bonusFrame < 10)
    {
        glowSprite->SetAlpha(glowSprite->alpha + 25);
    }
    else if (bonusFrame >= 24)
    {
        if (glowSprite->alpha < 25)
        {
            glowSprite->SetAlpha(0);
            glowSprite->SetVisible(false);
        }
        else
        {
            glowSprite->SetAlpha(glowSprite->alpha - 25);
        }
    }
    bonusCover->SetVisible((bonusFrame >= 10 && bonusFrame <= 15) || (bonusFrame >= 20 && bonusFrame <= 25));
}
// FUNCTION: PURBLEPLACE 0x0105d1f2
extern "C" float __stdcall _floorf(float value)
{
    return static_cast<float>(floor(static_cast<double>(value)));
}
// FUNCTION: PURBLEPLACE 0x0105d28e
Card::Card()
    : restoreFocus(false), chefItem(false), moveFrame(0), sneakIcon(false), index(0), x(0), y(0), width(0), height(0),
      row(0), column(0), forceMatch(false), sneakPeek(false), faceID(0), unavailable(false), round(0),
      inputLocked(false), board(0), sneakIconVisible(false), sneakIconTimer(0), container(0), back(0), front(0),
      sneakIndicator(0), matched(0), introImage(0), shadow(0), glow(0), outline(0), bonusContainer(0), bonusMovie(0),
      bonusGlow(0), bonusCover(0), matchPartner(0), state(FaceDown), previousState(FaceDown)
{
    scale = introDelay = revealDelay = clicks = cardType = 0;
    imagePath[0] = 0;
    bonusFrame = explosionFrame = 0;
    mixerActive = 0;
    featureName[0] = 0;
}

// FUNCTION: PURBLEPLACE 0x0105d33d
bool Card::Init(const XmlNode* node, int id, bool reset)
{
    if (reset)
    {
        clicks = 0;
        revealDelay = -1;
        matchPartner = 0;
        sneakIcon = false;
        sneakPeek = false;
        forceMatch = false;
        inputLocked = false;
    }
    round = g_pConcentrationGame->round;
    board = g_pConcentrationGame->board;
    if (id < 0)
    {
        state = Matched;
        return true;
    }
    if (!node)
        return false;
    for (unsigned int i = 0; i < node->GetChildCount(); ++i)
    {
        const XmlNode* child = node->GetChild(i);
        if (child->GetXmlInt(L"/id", -1) != id)
            continue;
        faceID = id;
        if (reset)
            state = FaceDown;
        cardType = child->GetXmlInt(L"/type", -1);
        chefItem = child->GetXmlBool(L"/chefitem", false);
        child->GetXmlString(imagePath, 128, L"/path");
        child->GetXmlString(featureName, 128, L"/desc");
        break;
    }
    return true;
}
// FUNCTION: PURBLEPLACE 0x0105d464
void Card::SetCardBackAccessibility()
{
    const unsigned int level = round->GetLevel();
    if (level >= board->backs.count)
        return;
    wchar_t* name = LocalizeMessage(board->backs.data[level]->desc);
    wchar_t* text = LocalizeMessage(cardFaceFormat, row + 1, column + 1, name, 128);
    back->SetAccessName(text);
    LocalFree(text);
    LocalFree(name);
    wchar_t* matchedText =
        LocalizeMessage(L"|52013|ConAccesibility|Row %1!d!, Column %2!d!: Matched", row + 1, column + 1, 128);
    matched->SetAccessName(matchedText);
    LocalFree(matchedText);
}

// FUNCTION: PURBLEPLACE 0x0105d4f6
void Card::DoSneakIcon()
{
    if (!sneakIndicator)
        return;
    const bool show = sneakIcon && (state == FaceDown || state == FaceUp);
    if (sneakIndicator->visible == show)
        return;
    sneakIndicator->SetVisible(show);
    if (!sneakIcon && state != FaceDown)
        return;

    const unsigned int level = round->GetLevel();
    if (level >= board->backs.count)
        return;
    const wchar_t* format = show ? bonusFaceFormat : cardFaceFormat;
    wchar_t* faceName = LocalizeMessage(featureName);
    wchar_t* backName = LocalizeMessage(board->backs.data[level]->desc);
    wchar_t* faceText = LocalizeMessage(format, row + 1, column + 1, faceName, 128);
    wchar_t* backText = LocalizeMessage(format, row + 1, column + 1, backName, 128);
    front->SetAccessName(faceText);
    back->SetAccessName(backText);
    LocalFree(faceText);
    LocalFree(backText);
    LocalFree(faceName);
    LocalFree(backName);
}

// FUNCTION: PURBLEPLACE 0x0105d6cb
int Card::FindOtherMatch(int id, int exceptIndex)
{
    for (unsigned int i = 0; i < board->cards.count; ++i)
    {
        Card* candidate = board->cards.data[i];
        if (candidate->faceID != id || exceptIndex == i)
            continue;
        if (candidate->state != Matched && candidate->state != TurningDown)
            return i;
        if (candidate->state == TurningDown && !candidate->unavailable)
            return i;
    }
    return -1;
}

// FUNCTION: PURBLEPLACE 0x0105d71c
int Card::MoveRight()
{
    Card* current = board->cards.data[index];
    unsigned int nextColumn = current->column + 1;
    unsigned int nextRow = current->row;
    if (nextColumn >= board->layout->numCols)
        return g_pConcentrationGame->sideButton->GetTabIndex();

    int target = board->GetCardIndexByRowCol(nextRow, nextColumn);
    Card** slot = &board->cards.data[target];
    return (*slot)->GetTabIndex();
}

// FUNCTION: PURBLEPLACE 0x0105d765
int Card::MoveLeft()
{
    unsigned int nextColumn = board->cards.data[index]->column - 1;
    unsigned int nextRow = board->cards.data[index]->row;
    if (column <= 0)
    {
        int tab = board->sneak->GetTabIndex();
        if (tab == -1)
            return g_pConcentrationGame->sideButton->GetTabIndex();
        return tab;
    }

    int target = board->GetCardIndexByRowCol(nextRow, nextColumn);
    Card** slot = &board->cards.data[target];
    return (*slot)->GetTabIndex();
}

// FUNCTION: PURBLEPLACE 0x0105d7bd
int Card::MoveUp()
{
    unsigned int nextColumn = board->cards.data[index]->column;
    int nextRow = board->cards.data[index]->row - 1;
    if (nextRow < 0)
    {
        if (nextColumn < board->layout->numCols / 2)
        {
            if (Engine_IsMediaCenter())
                return g_pConcentrationGame->topLeft->GetTabIndex();
            int tab = board->sneak->GetTabIndex();
            if (tab != -1)
                return tab;
            return g_pConcentrationGame->sideButton->GetTabIndex();
        }
        if (!Engine_IsMediaCenter())
            return g_pConcentrationGame->sideButton->GetTabIndex();
        return g_pConcentrationGame->topRight->GetTabIndex();
    }

    int target = board->GetCardIndexByRowCol(nextRow, nextColumn);
    Card** slot = &board->cards.data[target];
    return (*slot)->GetTabIndex();
}

// FUNCTION: PURBLEPLACE 0x0105d848
int Card::MoveDown()
{
    Card* current = board->cards.data[index];
    unsigned int nextColumn = current->column;
    int nextRow = current->row + 1;
    if (nextRow >= board->layout->numRows)
    {
        if (nextColumn < board->layout->numCols / 2)
        {
            int tab = board->sneak->GetTabIndex();
            if (tab != -1)
                return tab;
            return g_pConcentrationGame->sideButton->GetTabIndex();
        }
        return g_pConcentrationGame->sideButton->GetTabIndex();
    }

    int target = board->GetCardIndexByRowCol(nextRow, nextColumn);
    Card** slot = &board->cards.data[target];
    return (*slot)->GetTabIndex();
}

// FUNCTION: PURBLEPLACE 0x0105d8b9
void Card::InitExplosion()
{
    explosionFrame = 0;
    explosionStarts.RemoveAll();
    explosionEnds.RemoveAll();
    for (unsigned int i = 0; i < sparkles.count; ++i)
    {
        sparkles.data[i]->SetVisible(true);
        sparkles.data[i]->MoveToFront();
    }
    for (int corner = 0; corner < 4; ++corner)
    {
        const bool right = corner == 1 || corner == 2;
        const bool bottom = corner >= 2;
        POINT start = {right ? x + width : x, bottom ? y + height : y};
        POINT end = {start.x + (right ? 30 : -30), start.y + (bottom ? 30 : -30)};
        explosionStarts.Add(start);
        explosionEnds.Add(end);
    }
}
// FUNCTION: PURBLEPLACE 0x0105d9b2
void Card::OnHide()
{
    front->SetXScale(100);
    front->SetYScale(100);
    front->SetPosition(0, 0);
    front->SetVisible(false);
    back->SetXScale(100);
    back->SetYScale(100);
    back->SetPosition(0, 0);
    back->SetVisible(true);
    shadow->SetXScale(100);
    shadow->SetYScale(100);
    shadow->SetPosition(0, 0);
    shadow->SetVisible(false);
    outline->SetXScale(100);
    outline->SetYScale(100);
    outline->SetPosition(0, 0);
    if (unavailable)
    {
        NodeBase* node = introImage;
        state = Matched;
        node->SetVisible(false);
        board->DoFlyIntoJar(container->x, container->y);
        matched->SetVisible(true);
        back->SetVisible(false);
        if (board->selected == this)
            g_pUserInterface->SetFocus(matched);
        int timeId = faceID;
        if (timeId == board->GetTimeID())
        {
            PlayBonusAnim();
            board->DoTimeBonus();
        }
    }
    else
    {
        if (sneakIcon)
        {
            board->sneakIconState = 1;
            sneakIndicator->SetVisible(true);
        }
        NodeBase* node = back;
        state = FaceDown;
        node->SetVisible(true);
        if (board->selected == this)
            g_pUserInterface->SetFocus(back);
    }
}

// FUNCTION: PURBLEPLACE 0x0105db28
Card::~Card()
{
    if (bonusMovie)
    {
        delete bonusMovie;
        bonusMovie = 0;
    }
    if (container)
    {
        container->DeleteSelf();
        container = 0;
    }
    if (matched)
    {
        matched->DeleteSelf();
        matched = 0;
    }
    if (back)
    {
        back->DeleteSelf();
        back = 0;
    }
    if (introImage)
    {
        introImage->DeleteSelf();
        introImage = 0;
    }
    if (shadow)
    {
        shadow->DeleteSelf();
        shadow = 0;
    }
    if (front)
    {
        front->DeleteSelf();
        front = 0;
    }
    if (glow)
    {
        glow->DeleteSelf();
        glow = 0;
    }
    if (outline)
    {
        outline->DeleteSelf();
        outline = 0;
    }
    if (sneakIndicator)
    {
        sneakIndicator->DeleteSelf();
        sneakIndicator = 0;
    }
    if (bonusContainer)
    {
        bonusContainer->DeleteSelf();
        bonusContainer = 0;
    }
    if (bonusGlow)
    {
        bonusGlow->DeleteSelf();
        bonusGlow = 0;
    }
    if (bonusCover)
    {
        bonusCover->DeleteSelf();
        bonusCover = 0;
    }
    for (unsigned int i = 0; i < sparkles.count; ++i)
    {
        NodeBase* node = static_cast<NodeBase*>(sparkles.data[i]);
        if (node)
        {
            node->DeleteSelf();
            sparkles.data[i] = 0;
        }
    }
    sparkles.count = 0;
}

// FUNCTION: PURBLEPLACE 0x0105dca5
void Card::InitCardButton(int index)
{
    if (index < 0 || static_cast<unsigned int>(index) >= board->backs.count)
        return;
    back = NodeBase::Create(board->backs.data[index]->buttonPath, container);
    if (!back)
        return;
    back->SetName(L"CardButton");
    back->SetScale(scale);
    back->AddListener(this);
    back->SetVisible(false);
    back->handlesDirectionalFocus = true;
    back->tabStop = true;
    back->SetAccessible(true, back->GetAccessRole());
    SetCardBackAccessibility();
}

// FUNCTION: PURBLEPLACE 0x0105dd21
void Card::DoCardClick()
{
    if (!board->introDone)
    {
        board->StopIntroAnimation();
        return;
    }
    ConcentrationGame* game = g_pConcentrationGame;
    if (game->state == 3 || game->state == 2 || board->sneak->state || inputLocked)
        return;

    ++clicks;
    game->SetHasGameStarted(true);
    board->timerRunning = true;
    CONTipManager* tips = game->tipManager;
    if (tips)
    {
        if (faceID == board->GetMixerID())
            tips->ShowMixerFlipTip();
        else if (faceID == board->GetTimeID())
            tips->ShowClockFlipTip();
        else if (faceID == board->GetJokerID())
            tips->ShowJokerFlipTip();
        else if (faceID == board->GetChefID())
            tips->ShowChefFlipTip();
        else if (sneakIndicator->visible)
            tips->ShowSneakFlipTip();
    }

    Card* first = board->firstReveal;
    if (!first)
    {
        board->firstReveal = this;
    }
    else
    {
        if (faceID == board->GetJokerID() || first->faceID == board->GetJokerID())
        {
            Card* target = faceID == board->GetJokerID() ? first : this;
            const int other = FindOtherMatch(target->faceID, target->index);
            if (other >= 0)
                board->cards.data[other]->inputLocked = true;
        }
        if (faceID == board->GetChefID() && first->faceID == faceID)
        {
            const int cake = board->GetChefCakeID();
            for (unsigned int i = 0; i < board->cards.count; ++i)
            {
                Card* candidate = board->cards.data[i];
                if (candidate->faceID == cake)
                    candidate->inputLocked = true;
            }
        }
        matchPartner = first;
        board->firstReveal = 0;
    }
    if (state == FaceDown)
        FlipForward();
    else
        state = TurningUp;
}
// FUNCTION: PURBLEPLACE 0x0105df03
void Card::DoForceMatch()
{
    int total = clicks;
    MarkMatched();
    InitExplosion();
    DoMixerCheck();
    if (sneakIcon)
    {
        PlayBonusAnim();
        board->sneak->AddPeak();
    }
    if (!matchPartner)
        return;
    int count = 1;
    while (matchPartner && count < 3)
    {
        Card* partner = matchPartner;
        matchPartner = partner->matchPartner;
        partner->matchPartner = 0;
        partner->MarkMatched();
        total += partner->clicks;
        partner->DoMixerCheck();
        ++count;
    }
    matchPartner = 0;
    board->MatchMade(total % count, total / count, false);
}
void Card::MarkMatched()
{
    unavailable = true;
    revealDelay = 10;
}

void Card::StartMatchEffect(Card* destination)
{
    forceMatch = true;
    board->sparks.Add(new Sparks(x + width / 2, y + height / 2, destination->x + width / 2, destination->y + height / 2,
                                 this, false));
}

void Card::MatchChefCards(Card* chef)
{
    const int cake = board->GetChefCakeID();
    Array<int> sortedClicks;
    for (unsigned int i = 0; i < board->cards.count; ++i)
    {
        Card* card = board->cards.data[i];
        if (card->faceID != cake)
            continue;
        card->StartMatchEffect(chef);
        unsigned int pos = 0;
        while (pos < sortedClicks.count && card->clicks <= sortedClicks.data[pos])
            ++pos;

        if (pos < sortedClicks.count)
            sortedClicks.Insert(pos, card->clicks);
        sortedClicks.Add(card->clicks);
    }
    for (unsigned int i = 1; i < sortedClicks.count; i += 2)
    {
        const int average = (sortedClicks.data[i - 1] + sortedClicks.data[i]) / 2;
        board->MatchMade(average, cardType, false);
    }
    GameAudio::PlaySoundProto(0x76, false, 0);
}

void Card::MatchJoker(Card* joker, Card* other)
{
    round->SetPoints(round->GetPoints() + 10);
    GameAudio::PlaySoundProto(0x72, false, 0);
    joker->state = other->state = JokerMatch;
    const int index = FindOtherMatch(other->faceID, other->index);
    if (index < 0)
        return;
    Card* remaining = board->cards.data[index];
    remaining->matchPartner = this;
    remaining->StartMatchEffect(joker);
}

// FUNCTION: PURBLEPLACE 0x0105dfdb
void Card::DoMatcher()
{
    if (forceMatch)
    {
        DoForceMatch();
        return;
    }
    Card* partner = matchPartner;
    if (!partner)
        return;
    if (!isMatch(partner))
    {
        revealDelay = board->GetRevealDuration();
        GameAudio::PlaySoundProto(0x74, false, 0);
        return;
    }

    board->professor->DisplayFlipMatched();
    const int average = (clicks + partner->clicks) / 2;
    if (faceID == board->GetChefID() || partner->faceID == board->GetChefID())
        MatchChefCards(faceID == board->GetChefID() ? this : partner);
    if (sneakIcon || partner->sneakIcon)
    {
        PlayBonusAnim();
        board->sneak->AddPeak();
        GameAudio::PlaySoundProto(0x79, false, 0);
        round->SetPoints(round->GetPoints() + 20);
    }

    const int joker = board->GetJokerID();
    if ((faceID == joker) != (partner->faceID == joker))
    {
        if (faceID == joker)
            MatchJoker(this, partner);
        else
            MatchJoker(partner, this);
        return;
    }
    if (!DoMixerCheck())
        partner->DoMixerCheck();
    GameAudio::PlaySoundProto(0x6E, false, 0);
    if (round->GetCardsLeft() == 3)
    {
        const int index = FindOtherMatch(joker, -1);
        if (index >= 0)
        {
            Card* last = board->cards.data[index];
            last->matchPartner = this;
            last->forceMatch = true;
            last->FlipForward();
            return;
        }
    }
    partner->MarkMatched();
    matchPartner = 0;
    MarkMatched();
    board->MatchMade(average, cardType, false);
}

// FUNCTION: PURBLEPLACE 0x0105e4e1
void Card::DoIntroMove()
{
    if (board->introDone)
        return;
    if (introDelay > 1)
    {
        --introDelay;
        return;
    }
    if (introDelay == 0)
    {
        introDelay = -1;
        state = Intro;
    }
    if (state != Intro)
        return;

    double t = moveFrame / 45.0;
    if (t < 0.0)
        t = 0.0;
    if (t > 1.0)
        t = 1.0;
    const double u = 1.0 - t;
    const double size =
        u * u * u * (scale / 10) + 6.0 * u * u * t * scale + 3.0 * u * t * t * (scale / 2) + t * t * t * scale;
    introImage->SetVisible(true);
    introImage->SetScale(static_cast<unsigned int>(size));
    const double backScale = back->scale / percentScale;
    const double imageScale = introImage->scale / percentScale;
    const int left = static_cast<int>((back->width * backScale - introImage->width * imageScale) / 2);
    const int top = static_cast<int>((back->height * backScale - introImage->height * imageScale) / 2);
    introImage->SetPosition(left, top);
    if (moveFrame >= 45)
        StopIntroAnimation();
    ++moveFrame;
}
// FUNCTION: PURBLEPLACE 0x0105e6c0
void Card::MixerMove()
{
    if (!mixerActive)
        return;
    float progress = moveFrame / 90.0f;
    if (progress < 0.0f)
        progress = 0.0f;
    if (progress > 1.0f)
        progress = 1.0f;
    const float weight = progress + (1.0f - progress) * (progress * progress * 3.0f);
    const int nextX = static_cast<int>(floorf(container->x * (1.0f - weight) + x * weight));
    const int nextY = static_cast<int>(floorf(container->y * (1.0f - weight) + y * weight));
    container->SetPosition(nextX, nextY);
    if (moveFrame >= 40)
    {
        container->SetPosition(x, y);
        mixerActive = 0;
        if (restoreFocus)
        {
            g_pUserInterface->ClearFocus();
            g_pUserInterface->SetFocus(back);
        }
    }
    ++moveFrame;
}

// FUNCTION: PURBLEPLACE 0x0105e7d6
void Card::AnimateExplosion()
{
    if (!explosionStarts.count)
        return;
    if (explosionFrame >= 30)
    {
        for (unsigned int i = 0; i < sparkles.count; ++i)
            sparkles.data[i]->SetVisible(false);
        explosionStarts.RemoveAll();
        explosionEnds.RemoveAll();
        board->FixZOrdering();
        return;
    }
    const float t = explosionFrame / 30.0f;
    const float u = 1.0f - t;
    const float weight = t + t * t * 3.0f * u;
    const float size = t * 300.0f + t * 600.0f * u + u * 100.0f + u * (t * 300.0f);
    for (unsigned int i = 0; i < sparkles.count && i < explosionStarts.count; ++i)
    {
        const POINT& start = explosionStarts.data[i];
        const POINT& end = explosionEnds.data[i];
        NodeSprite* sprite = static_cast<NodeSprite*>(sparkles.data[i]);
        sprite->SetVisible(true);
        sprite->SetPosition(static_cast<int>(floorf(end.x * weight + start.x * (1.0f - weight))),
                            static_cast<int>(floorf(end.y * weight + start.y * (1.0f - weight))));
        sprite->SetScale(static_cast<unsigned int>(size));
        if (explosionFrame > 15)
            sprite->SetAlpha(sprite->alpha - 10);
    }
    ++explosionFrame;
}

namespace
{
enum
{
    FlipSteps = 5,
    EdgeWidth = 15,
    EdgeHeight = 110,
    ShadowStep = 5
};

__forceinline void PositionFlip(Card& card, NodeBase* side)
{
    unsigned int shadowScale = card.shadow->xScale;
    double inset = fabs(percentScale - side->xScale) / percentScale * card.width * 0.5;
    double lift = fabs(percentScale - side->yScale) / percentScale * card.height * -1.0;
    int y = static_cast<int>(lift);
    int x = static_cast<int>(inset);
    side->SetPosition(x, y);
    card.outline->SetPosition(x, y);
    card.shadow->SetPosition(static_cast<int>(fabs(percentScale - shadowScale) / percentScale * card.width * 0.5), y);
}
}

// FUNCTION: PURBLEPLACE 0x0105ea02
void Card::UpdateFlipBackward()
{
    const int stepX = abs(100 - EdgeWidth) / FlipSteps;
    const int stepY = abs(100 - EdgeHeight) / FlipSteps;
    shadow->SetVisible(true);

    if (front->visible)
    {
        unsigned int nextX = front->xScale - stepX;
        unsigned int nextY = front->yScale + stepY;
        unsigned int shadowX = shadow->xScale - ShadowStep;
        unsigned int shadowY = shadow->yScale + stepY;
        unsigned int outlineX = outline->xScale - stepX;
        unsigned int outlineY = outline->yScale + stepY;
        if (nextX < EdgeWidth)
            nextX = EdgeWidth;

        if (nextX > 100)
        {
            OnHide();
            return;
        }
        front->SetXScale(nextX);
        front->SetYScale(nextY);
        shadow->SetXScale(shadowX);
        shadow->SetYScale(shadowY);
        outline->SetXScale(outlineX);
        outline->SetYScale(outlineY);
        PositionFlip(*this, front);
        if (front->xScale <= EdgeWidth)
        {
            front->SetVisible(false);
            back->SetVisible(true);
            back->SetXScale(front->xScale);
            back->SetYScale(front->yScale);
            back->SetPosition(front->x, front->y);
        }
        return;
    }

    back->SetXScale(back->xScale + stepX);
    back->SetYScale(back->yScale - stepY);
    outline->SetXScale(outline->xScale + stepX);
    outline->SetYScale(outline->yScale - stepY);
    shadow->SetXScale(shadow->xScale + ShadowStep);
    shadow->SetYScale(shadow->yScale - stepY);
    PositionFlip(*this, back);
    if (back->xScale >= 100)
        OnHide();
}

// FUNCTION: PURBLEPLACE 0x0105ed5a
void Card::OnReveal()
{
    if (board->selected == this)
    {
        g_pUserInterface->SetFocus(front);
        glow->SetVisible(true);
    }
    shadow->SetVisible(false);
    front->SetXScale(100);
    front->SetYScale(100);
    front->SetPosition(0, 0);
    back->SetXScale(100);
    back->SetYScale(100);
    back->SetPosition(0, 0);
    shadow->SetXScale(100);
    shadow->SetYScale(100);
    shadow->SetPosition(0, 0);
    outline->SetXScale(100);
    outline->SetYScale(100);
    outline->SetPosition(0, 0);
    shadow->SetVisible(false);
    SetupFaceAccessibility();
    state = FaceUp;
    if (sneakIcon)
        sneakIndicator->SetVisible(true);
    if (sneakPeek)
        board->SetRevealPeakDefault();
    else if (matchPartner || forceMatch)
        DoMatcher();
}

// FUNCTION: PURBLEPLACE 0x0105ee94
bool Card::InitUI(bool reset, NodeBase* parent)
{
    if (!board || !board->settings || !round || !parent)
        return false;
    const unsigned int level = round->GetLevel();
    if (level >= board->backs.count)
        return false;
    container = NodeBase::CreateFromType(ConUI::baseNodeType, parent, true);
    if (!container)
        return false;
    container->SetPosition(x, y);

    matched = NodeBase::Create(L"UI\\Concentration\\blankcardbutton.xml", container);
    if (!matched)
        return false;
    matched->SetScale(scale);
    matched->AddListener(this);
    matched->handlesDirectionalFocus = true;
    matched->tabStop = true;
    matched->SetName(L"BlankCard");
    matched->SetAccessible(true, matched->GetAccessRole());
    matched->SetVisible(false);

    introImage = NodeBase::Create(board->backs.data[level]->buttonPath, container);
    if (!introImage)
        return false;
    introImage->SetScale(scale);
    introImage->SetName(L"IntroImage");
    introImage->AddListener(this);
    introImage->SetVisible(false);

    shadow = NodeBase::Create(L"UI\\Concentration\\Card_shadow.xml", container);
    if (!shadow)
        return false;
    static_cast<NodeSprite*>(shadow)->SetRegistrationPoint(2, -2);
    shadow->SetVisible(false);
    shadow->SetScale(scale);
    InitCardButton(board->settings->levelIndex);
    if (!back)
        return false;

    front = NodeBase::Create(imagePath, container);
    if (!front)
        return false;
    NodeSprite* face = static_cast<NodeSprite*>(front);
    face->SetName(L"FaceAnimation");
    face->AddListener(this);
    face->SetScale(scale);
    face->SetVisible(false);
    face->animating = false;
    face->tabStop = true;
    face->handlesDirectionalFocus = true;
    face->SetRegistrationPoint(-3, 0);
    face->SetAccessible(false, face->GetAccessRole());

    glow = NodeBase::Create(L"UI\\Concentration\\card_glow.xml", container);
    if (!glow)
        return false;
    glow->SetVisible(false);
    glow->SetMaterial(2);
    glow->SetScale(scale);
    glow->SetPosition(-4, glow->y);
    glow->interactive = false;
    glow->SetAccessible(false, 0x28);

    outline = NodeBase::Create(L"UI\\Concentration\\highlite_outline.xml", container);
    if (!outline)
        return false;
    outline->SetVisible(false);
    outline->SetScale(scale);
    outline->interactive = false;

    sneakIndicator = NodeBase::Create(L"UI\\Concentration\\SneakPeakMiniIcon.xml", container);
    if (!sneakIndicator)
        return false;
    sneakIndicator->SetScale(scale);
    sneakIndicator->SetName(L"SneakIcon");
    sneakIndicator->SetAccessible(false, 0x28);
    sneakIndicator->interactive = false;
    sneakIndicator->SetVisible(false);

    bonusContainer = NodeBase::CreateFromType(ConUI::baseNodeType, container, true);
    if (!bonusContainer)
        return false;
    bonusContainer->SetPosition(width / 2 - 500, height / 2 - 400);
    bonusMovie = g_pConcentrationGame->uiLoader->LoadBonusTile(bonusContainer);
    if (!bonusMovie)
        return false;
    bonusMovie->ResetAndHide();

    bonusGlow = NodeBase::Create(L"UI\\Concentration\\tileglow.xml", container);
    if (!bonusGlow)
        return false;
    bonusGlow->SetVisible(false);
    bonusGlow->SetScale(scale);
    if (round->GetDifficulty() <= 1)
        bonusGlow->SetPosition(-18, -14);
    else
        bonusGlow->SetPosition(-16, -10);

    bonusCover = NodeBase::Create(L"UI\\Concentration\\tilecover.xml", container);
    if (!bonusCover)
        return false;
    bonusCover->SetVisible(false);
    bonusCover->SetPosition(-1, 4);
    bonusCover->SetScale(scale);
    for (int i = 0; i < 4; ++i)
    {
        NodeBase* sparkle = NodeBase::Create(L"UI\\Concentration\\SparkleSprite_y.xml", board->playArea);
        if (!sparkle)
            return false;
        sparkle->SetVisible(false);
        sparkles.Add(sparkle);
    }

    if (reset && !board->introStopped)
    {
        previousState = state;
        state = Intro;
        board->introDone = 0;
        moveFrame = 0;
    }
    else
    {
        introDelay = 0;
        moveFrame = 45;
        board->introDone = 1;
        if (state == Matched)
            matched->SetVisible(true);
        else if (state == FaceUp)
            front->SetVisible(true);
        else
            back->SetVisible(true);
    }
    return true;
}

// FUNCTION: PURBLEPLACE 0x0105f304
void Card::HandleEvent(Event* event)
{
    if (!event || !event->sender)
        return;
    const wchar_t* name = event->sender->GetName();
    switch (event->type)
    {
    case Event::ButtonClick:
        if (board->introDone == 1 && !wcscmp(name, L"CardButton"))
        {
            if (state == FaceDown || (state == TurningDown && !unavailable))
                DoCardClick();
        }
        else if (!wcscmp(name, L"FaceAnimation") && board->introDone == 1)
        {
            if (state == FaceUp)
            {
                if (board->firstReveal && board->firstReveal == this)
                    board->firstReveal = 0;
                FlipBack();
            }
            else if (state == TurningDown && !unavailable)
            {
                DoCardClick();
            }
        }
        else if (!wcscmp(name, L"BlankCard"))
        {
            g_pConcentrationGame->tipManager->ShowBlankTip();
        }
        break;
    case Event::FocusGot:
        if (glow && state == FaceUp)
            glow->SetVisible(true);
        outline->SetVisible(true);
        board->selected = this;
        break;
    case Event::FocusLost:
        outline->SetVisible(false);
        glow->SetVisible(false);
        break;
    case Event::FocusGetNodeAtDir:
    {
        Event_FocusGetNodeAtDir* move = static_cast<Event_FocusGetNodeAtDir*>(event);
        if (move->direction == Event_FocusGetNodeAtDir::Down)
        {
            move->tabIndex = MoveDown();
            break;
        }
        if (move->direction == Event_FocusGetNodeAtDir::Up)
        {
            move->tabIndex = MoveUp();
            break;
        }
        if (move->direction == Event_FocusGetNodeAtDir::Left)
        {
            move->tabIndex = MoveLeft();
            break;
        }
        if (move->direction == Event_FocusGetNodeAtDir::Right)
        {
            move->tabIndex = MoveRight();
            break;
        }
        break;
    }
    case Event::FocusGetNextTabNode:
    {
        Event_FocusGetNextTabNode* tab = static_cast<Event_FocusGetNextTabNode*>(event);
        unsigned int index;
        if (tab->shiftHeld == true)
        {
            index = board->sneak->GetTabIndex();
            if (index == static_cast<unsigned int>(-1))
            {
                NodeBase* target =
                    Engine_IsMediaCenter() ? g_pConcentrationGame->topRight : g_pConcentrationGame->sideButton;
                index = target->GetTabIndex();
            }
        }
        else
        {
            index = g_pConcentrationGame->sideButton->GetTabIndex();
        }
        tab->tabIndex = index;
        break;
    }
    }
}
// FUNCTION: PURBLEPLACE 0x0105f538
void Card::UpdateFlipForward()
{
    const int stepX = abs(100 - EdgeWidth) / FlipSteps;
    const int stepY = abs(100 - EdgeHeight) / FlipSteps;
    shadow->SetVisible(true);

    if (back->visible)
    {
        unsigned int nextX = back->xScale - stepX;
        unsigned int nextY = back->yScale + stepY;
        unsigned int shadowX = shadow->xScale - ShadowStep;
        unsigned int shadowY = shadow->yScale + stepY;
        unsigned int outlineX = outline->xScale - stepX;
        unsigned int outlineY = outline->yScale + stepY;
        if (nextX < EdgeWidth)
            nextX = EdgeWidth;

        if (nextX > 100)
        {
            Log(0x40001u, L"Card::UpdateFlipForward() - BAIL!");
            OnReveal();
            return;
        }
        back->SetXScale(nextX);
        back->SetYScale(nextY);
        shadow->SetXScale(shadowX);
        shadow->SetYScale(shadowY);
        outline->SetXScale(outlineX);
        outline->SetYScale(outlineY);
        PositionFlip(*this, back);
        if (back->xScale <= EdgeWidth)
        {
            back->SetVisible(false);
            front->SetVisible(true);
            front->SetXScale(back->xScale);
            front->SetYScale(back->yScale);
            front->SetPosition(back->x, back->y);
            outline->SetXScale(back->xScale);
            outline->SetYScale(back->yScale);
            outline->SetPosition(back->x, back->y);
        }
        return;
    }

    front->SetXScale(front->xScale + stepX);
    front->SetYScale(front->yScale - stepY);
    shadow->SetXScale(shadow->xScale + ShadowStep);
    shadow->SetYScale(shadow->yScale - stepY);
    outline->SetXScale(outline->xScale + stepX);
    outline->SetYScale(outline->yScale - stepY);
    PositionFlip(*this, front);
    if (front->xScale >= 100)
        OnReveal();
}

// FUNCTION: PURBLEPLACE 0x0105f8d8
void Card::Update(float deltaTime)
{
    if (state == TurningUp)
        UpdateFlipForward();
    else if (state == TurningDown)
        UpdateFlipBackward();
    DoIntroMove();
    DoSneakIcon();
    DoFadingMatch();
    AnimateExplosion();
    UpdateBonusAnim(deltaTime);
    MixerMove();
    if (unavailable && this->revealDelay <= 0)
        FlipBack();
    if (revealDelay >= 0 && --revealDelay < 0)
    {
        FlipBack();
        if (matchPartner)
        {
            matchPartner->FlipBack();
            matchPartner = 0;
        }
    }
}
