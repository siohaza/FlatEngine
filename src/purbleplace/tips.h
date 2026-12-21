#pragma once

#include "containers.h"
#include "xmlnode.h"
#include "widgets.h"
#include "state.h"
#include "serializabledata.h"
#include "../runtime/oberlib/str.h"
class NodeButton;
class FaceFeatureButton;
class FaceFeature;
class Cake;
namespace D3DXTex
{
class TF_Row
{
  public:
    TF_Row();
    int data[3];
};
}
class NodeBase;
class NodeSprite;

// VTABLE: PURBLEPLACE 0x010328f0
class TipManager : public IEventListener
{
  public:
    struct TipInfo
    {
        TipInfo();
        ~TipInfo();

        Str id;
        Str message;
        Str title;
        bool enabled;
        float duration;
        bool captureGlobalClick;
        bool noTimeout;
        int maxHeight;
        int maxWidth;
        int minHeight;
        int minWidth;
        int imageWidth;
        int imageHeight;
        int type;
    };

    TipManager(const XmlNode* xml = 0, NodeBase* parent = 0, bool attachListeners = false);
    virtual void HandleEvent(Event* event);
    virtual ~TipManager();
    void HideTip(bool immediate);
    bool IsTipEnabled(const wchar_t* name);
    bool ShowTipIfEnabledAtLoc(const wchar_t* name, bool disableAfterShow, int x, int y, NodeSprite* sprite,
                               bool pinResources, ...);
    bool ShowTipIfEnabled(const wchar_t* name, bool disableAfterShow, bool disableRollover, ...);
    void SetRolloverDisabled();
    Str GetActiveTipName();
    void AttachGlobalListeners();
    void RemoveGlobalListeners();
    void DestroyTip();
    void DestroyLastTip();
    void ClearTipQueue();
    void ToggleTipEnabled(const wchar_t* name, bool enabled);
    void GetDisabledTips(Array<Str*>& tips);
    void RestoreNewTipDefaults();

  private:
    void parseXml(const XmlNode* xml);

  public:
    SortedListW<TipInfo*> tips;
    TipInfo* tipActive;
    TipInfo* lastTip;
    Str defaultIntroStyle;
    Str defaultHelpStyle;
    Str defaultErrorStyle;
    unsigned int timerEvent;
    NodeBase* parent;
    NodeBase* lastParent;
    bool listenersAttached;
    bool playAnimations;
};

// VTABLE: PURBLEPLACE 0x010079e4
class BAPTipManager
{
  public:
    BAPTipManager();
    struct QueuedTip
    {
        QueuedTip();
        int x;
        int y;
        bool disableAfterShow;
        bool disableRollover;
        Str name;
        NodeSprite* sprite;
        const wchar_t* text;
        void(__stdcall* callback)(QueuedTip*);
        void* data;
    };
    static void __stdcall OnFaceFeatureCheckBoxTip(QueuedTip* tip);
    bool GetIsTipActive();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);
    virtual ~BAPTipManager();
    bool Init(const wchar_t* fileName, NodeBase* parent);
    void OnGameEnded();
    void OnSetFaceFeature(FaceFeatureButton* button);
    void ShowHint(bool show);
    void ShowBeginnerModeHint(bool show);
    void ShowIntermediateModeHint(bool show);
    void ShowAdvancedModeHint();
    void OnGuessMade(bool* const previousFeatures, bool* const currentFeatures);
    void ShowStartGameTip();
    void ShowSimpleTip(NodeBase* parent, const wchar_t* name, int x, int y, bool disableAfterShow, bool disableRollover,
                       NodeSprite* sprite);
    void ShowFewGuessesLeftTip();
    void ShowNoGuessesMadeTip(bool force);
    void QueueTip(NodeBase* pv, const wchar_t* Source, int x, int y, bool disableAfterShow, bool disableRollover,
                  NodeSprite* sprite, const wchar_t* text, void(__stdcall* callback)(QueuedTip*), void* data);
    void ShowColorCountTip(const wchar_t* name, unsigned int count);
    void QueueColorCountTip();
    void ShowAlreadyMadeGuessTip(unsigned int guessNumber);
    void ShowMissingSelectionTip();
    void OnNewGameCreated(bool reset);
    void QueueGreenCheckTip(int feature, int color, bool disableRollover);
    void QueueRedXTip(int feature, int color, bool disableRollover);
    void OnWrongLockedFeatureClicked(FaceFeature* feature);
    void OnRightLockedFeatureClicked(FaceFeature* feature);
    void ShowAlreadySelectedTip();
    void ShowSwappedColorsTip();
    void Update();
    void HideTip();
    void DestroyLastTip();
    void MoveToFront();
    void ClearTipQueue();
    void Cleanup();

    Array<QueuedTip*> tips;
    bool featureFlags[2][5];
    bool hasSetFeature;
    int hintCycleIndex;
    TipManager* tipManager;
    NodeBase* overlayNode;
};

// VTABLE: PURBLEPLACE 0x0100ea00 IEventListener@@
// VTABLE: PURBLEPLACE 0x0100e9f8 SerializableData@@
class CCTipManager : public IEventListener, public SerializableData
{
  public:
    struct QueuedTip
    {
        QueuedTip();
        int x, y;
        bool disableAfterShow;
        Str name;
        void(__stdcall* callback)(QueuedTip*);
        void* data;
    };
    CCTipManager();
    virtual ~CCTipManager();
    bool GetIsTipActive();
    void OnGameEnded();
    void OnArrowButtonClick(NodeButton* button);
    void MoveToFront();
    void HideTip();
    void DestroyLastTip();
    void OnChefLeft();
    void OnChefTip(NodeBase* node, wchar_t* tip);
    void OnToolButtonClick(NodeButton* button, int tool);
    void ShowSimpleTip(NodeBase* parent, const wchar_t* name, int x, int y, bool disableAfterShow);
    void ShowSimpleTip(NodeBase* parent, const wchar_t* name, int x, int y, bool disableAfterShow, NodeSprite* sprite);
    void ClearTipQueue();
    void OnIdleTimerFired();
    void OnNewGameCreated();
    void OnExistingGameLoaded();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);
    bool Init(const wchar_t* fileName, NodeBase* parent);
    void ChooseStartGameTip();
    void QueueTip(NodeBase* node, const wchar_t* name, int x, int y, bool disableAfterShow,
                  void(__stdcall* callback)(QueuedTip*), void* data);
    void RemoveQueuedTip(const wchar_t* String2);
    void Update();
    virtual void HandleEvent(Event* event);
    void Cleanup();
    static void __stdcall OnStartHereTip(QueuedTip* tip);

    bool showInitialIdleTip;
    int tipStage;
    Array<QueuedTip*> tips;
    TipManager* tipManager;
    NodeBase* overlayNode;
    NodeBase* chefAnchor;
    unsigned int timerEvent;
    float idleSeconds;
    bool idleTipShown;
};

// VTABLE: PURBLEPLACE 0x0102e25c
class CONTipManager
{
  public:
    CONTipManager();
    void FreeUI();
    void HideTip();
    void DestroyLastTip();
    void Cleanup();
    void ClearTipQueue();
    void ShowSimpleTip(NodeBase* parent, const wchar_t* name, int x, int y, bool disableAfterShow, bool disableRollover,
                       NodeSprite* sprite);
    void ShowPurbleProfessorTip(wchar_t* name, int y, bool disableAfterShow);
    void ShowTimeMeterTip();
    void ShowJokerFlipTip();
    void ShowChefFlipTip();
    void ShowSneakEmptyTip();
    void ShowJarTip();
    void ShowMixerFlipTip();
    void ShowSneakFlipTip();
    void ShowClockFlipTip();
    void ShowSneakTip();
    void ShowBlankTip();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);
    virtual ~CONTipManager();
    bool Init(const wchar_t* fileName, NodeBase* parent);

    Array<XmlNode*> tips;
    TipManager* tipManager;
    NodeBase* overlayNode;
};

class TweakVars
{
  public:
    TweakVars();
    ~TweakVars();
    void Cleanup();
    bool Load(const wchar_t* fileName);
    void Bind(const wchar_t* name, void* target, unsigned int type);
    void BindUInt(const wchar_t* name, unsigned int* target);
    void BindInt(const wchar_t* name, int* target);
    void BindFloat(const wchar_t* name, float* target);
    void BindBool(const wchar_t* name, bool* target);

    struct Binding
    {
        unsigned int type;
        void* target;
    };
    SortedListW<Binding*> vars;
};
