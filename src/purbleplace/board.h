#pragma once

#include "nodebase.h"
#include "state.h"
#include "serializabledata.h"
class XmlNode;
class Board;
class Card;
class CardBacks;
class ConRoundData;
class PurblePlaceMovie;
class TimeBar;
class Jar;
class Professor;
class Difficulty;
class Sparks;
class ProgressMeter;

#include "concentrationui.h"

// VTABLE: PURBLEPLACE 0x0102dffc
class SneakPeakArea : public IEventListener
{
  public:
    SneakPeakArea();
    virtual ~SneakPeakArea();
    int GetTabIndex();
    bool IsSneakMoviePlaying();
    void Init(Board* board);
    bool InitUI(NodeBase* parent);
    void FreeUI();
    void DoSneakAnimation();
    void AddPeak();
    void Update(float deltaTime);
    void CleanUpGame();
    virtual void HandleEvent(Event* event);

    NodeBase* container;
    int state;
    NodeSprite* background;
    NodeBase* movieRoot;
    PurblePlaceMovie* movie;

    NodeBase* TokenAt(unsigned int index) const
    {
        return reinterpret_cast<NodeBase*>(tokenNodes.data[index]);
    }

    Array<XmlNode*> tokenNodes;
    Board* board;
    ConRoundData* round;
    Array<XmlNode*> sparks;
    bool peekInProgress;
    int tokenX;
    int tokenY;
};

// VTABLE: PURBLEPLACE 0x0102f768 IEventListener@@
// VTABLE: PURBLEPLACE 0x0102f760 SerializableData@@
class Board : public IEventListener, public SerializableData
{
  public:
    Board();
    virtual ~Board();
    unsigned int GetTimeID();
    unsigned int GetJokerID();
    void SetRevealPeakDefault();
    unsigned int GetMixerID();
    unsigned int GetChefID();
    void ForceLose();
    void DoMixer();
    bool RestoreCards(const XmlNode* boardData);
    int GetTabIndex();
    int GetCardIndexByRowCol(unsigned int row, unsigned int column);
    void ClearAllSneakIcons();
    bool CheckWinState();
    void ForceWin();
    void ForceSneakHide();
    void StopIntroAnimation();
    void FixZOrdering();
    void DoSneakCounter();
    void DoSneakIconCounter();
    void SneakPeaker();
    bool SneakPeakCheck();
    void DoFlyIntoJar(int x, int y);
    void SneakRemoveTime();
    void DoTimeBonus();
    void ForceSpecialCardMatch();
    void CleanUpGame();
    void FreeUI();
    void CleanUpLevel();
    void ClearCards();
    void NewLevel();
    bool Init(const XmlNode* node);
    bool InitGame(bool reset);
    void InitLevel(bool reset);
    int PickCard(int type);
    void GetCardFromID(int id);
    void BuildCardLists();
    void GetCardList();
    void ShuffleCards();
    void SelectSneakCard();
    bool InitUI(bool reset, NodeBase* parent);
    void XMLConstants(const XmlNode* node);
    void MatchMade(int difficulty, int cardType, bool sneakBonus);
    int GetChefCakeID();
    int GetRevealDuration();
    void SparkAnimate();
    void Update(float deltaTime);
    virtual void HandleEvent(Event* event);
    virtual bool ToXml(XmlNode* node);
    virtual bool FromXml(const XmlNode* node);

    Array<CardBacks*> backs;
    Array<Card*> cards;
    Level* settings;
    Difficulty* layout;
    Array<Sparks*> sparks;
    ConRoundData* round;
    NodeBase* container;
    NodeBase* playArea;
    SneakPeakArea* sneak;
    TimeBar* timeBar;
    ProgressMeter* progress;
    Jar* jar;
    Professor* professor;
    Card* selected;
    Card* firstReveal;
    Card* pendingCard;
    Array<unsigned int> regularIDs;
    Array<unsigned int> trickyIDs;
    Array<unsigned int> trickierIDs;
    XmlNode* cardDefinitions;
    Difficulty* difficulties[3];
    Array<unsigned int> chosenIDs;
    Array<unsigned int> availableIDs;
    unsigned int totalMatches;
    int sneakCounter;
    bool timerRunning;
    bool lowCards;
    bool introStopped;
    int scale;
    unsigned int mixerID;
    unsigned int timeID;
    unsigned int specialID;
    unsigned int jokerID;
    int chefCakeID;
    unsigned int chefID;
    int revealPeak;
    int happyChefDuration;
    int sneakFrequency;
    int sneakDuration;
    int borderWidth;
    int borderHeight;
    int normalPoints;
    int sadChefPoints;
    int blenderPoints;
    int trickyPoints;
    int superTrickyPoints;
    int sneakBonusPoints;
    int revealDuration;
    int defaultRevealPeak;
    int timeBonusPercent;
    int sneakTimePercent;
    unsigned int remainingSpecialCards;
    unsigned int sparkFrames;
    bool specialMatch;
    unsigned int focusRow;
    unsigned int focusColumn;
    int introDone;
    int sneakIconState;
};
