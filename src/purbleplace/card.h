#pragma once
#include <windows.h>
#include "containers.h"
#include "state.h"
#include "serializabledata.h"

class Board;
class NodeBase;
class PurblePlaceMovie;

class ConRoundData;
class XmlNode;

// VTABLE: PURBLEPLACE 0x0102a81c SerializableData@@
// VTABLE: PURBLEPLACE 0x0102a824 IEventListener@@
class Card : public IEventListener, public SerializableData
{
  public:
    enum State
    {
        FaceDown = 0,
        FaceUp = 1,
        Matched = 2,
        TurningUp = 3,
        TurningDown = 4,
        Fading = 5,
        Intro = 6,
        JokerMatch = 8
    };

    Card();
    bool Init(const XmlNode* node, int id, bool reset);
    bool InitUI(bool reset, NodeBase* parent);
    unsigned int GetTabIndex();
    bool isMatch(Card* other);
    int GetWidth();
    int GetHeight();
    int FindOtherMatch(int id, int exceptIndex);
    int MoveRight();
    int MoveLeft();
    int MoveUp();
    int MoveDown();
    void MoveToFront();
    void StopIntroAnimation();
    void FlipForward();
    void FlipBack();
    void OnHide();
    void OnReveal();
    virtual void HandleEvent(Event* event);
    void DoMatcher();
    void MatchChefCards(Card* chef);
    void MatchJoker(Card* joker, Card* other);
    void StartMatchEffect(Card* destination);
    void MarkMatched();
    void DoCardClick();
    void PlayBonusAnim();
    bool DoMixerCheck();
    void SetCardBackAccessibility();
    void SetupFaceAccessibility();
    void MixerMove();
    void DoSneakIcon();
    void DoIntroMove();
    void AnimateExplosion();
    void Update(float deltaTime);
    void UpdateFlipForward();
    void UpdateFlipBackward();
    void InitCardButton(int index);
    void DoFadingMatch();
    void UpdateBonusAnim(float deltaTime);
    void InitExplosion();
    virtual bool ToXml(XmlNode* node);
    virtual bool FromXml(const XmlNode* node);
    void DoForceMatch();
    virtual ~Card();

    bool restoreFocus;
    bool chefItem;
    int moveFrame;
    bool sneakIcon;
    unsigned int index;
    int x;
    int y;
    int width;
    int height;
    int scale;
    unsigned int row;
    unsigned int column;
    int revealDelay;
    int introDelay;
    bool forceMatch;
    bool sneakPeek;
    int faceID;
    bool unavailable;
    int clicks;
    ConRoundData* round;
    bool inputLocked;
    unsigned int bonusFrame;
    Board* board;
    bool sneakIconVisible;
    float sneakIconTimer;
    NodeBase* container;
    NodeBase* back;
    NodeBase* front;
    NodeBase* sneakIndicator;
    NodeBase* matched;
    NodeBase* introImage;
    NodeBase* shadow;
    NodeBase* glow;
    NodeBase* outline;
    NodeBase* bonusContainer;
    PurblePlaceMovie* bonusMovie;
    NodeBase* bonusGlow;
    NodeBase* bonusCover;
    Card* matchPartner;
    Array<NodeBase*> sparkles;
    int explosionFrame;
    Array<tagPOINT> explosionStarts;
    Array<tagPOINT> explosionEnds;
    int mixerActive;
    wchar_t imagePath[128];
    wchar_t featureName[128];
    int cardType;
    int state;
    int previousState;
};
