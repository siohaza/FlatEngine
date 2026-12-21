#pragma once
#include <stddef.h>
#include <windows.h>

#include "../runtime/oberlib/str.h"
#include "containers.h"
#include "state.h"
#include "nodebase.h"
#include "serializabledata.h"

class NodeBase;
class NodeSprite;
class Layer;
class Cake;
class Card;
class Board;
class CakeScreen;
class IEventListener;
struct PPMovieFrame;
class PPMovieInstance;
struct IDirectSound8;
class XmlNode;
class FramedAnimation;
class Face;
class FaceFeature;
class NodeLabel;
class FaceFeatureCheckBox;
class FaceFeatureButton;
class FaceFeature;
class FaceFeatureSprite;
class ResourceWav;
void __stdcall SetDebugFeature(unsigned int feature, unsigned int menuBaseId, UINT uIDCheckItem);
class GuessButton;
class Curtain;
class PurbleChef;

class IWidget
{
  public:
    virtual void SetXPos(int x) = 0;
    virtual void SetYPos(int y) = 0;
    virtual void SetXmlXPos(int x);
    virtual void SetXmlYPos(int y);
    virtual int GetXPos() = 0;
    virtual int GetYPos() = 0;
    virtual int GetXmlXPos();
    virtual int GetXmlYPos();

    int xPos;
    int yPos;
    int xmlX;
    int xmlY;
};

// VTABLE: PURBLEPLACE 0x010179cc SerializableData@@
// VTABLE: PURBLEPLACE 0x010179d4 IWidget@@
// VTABLE: PURBLEPLACE 0x010179c4 IEventListener@@
class ConveyorBelt : public IWidget, public SerializableData, public IEventListener
{
  public:
    ConveyorBelt();
    virtual ~ConveyorBelt();
    virtual int GetXPos();
    virtual int GetYPos();
    bool GetBeltLocked();
    unsigned int GetNumCakes();
    virtual void SetXPos(int x);
    virtual void SetYPos(int y);
    void AddBeltLock();
    void RemoveBeltLock();
    Cake* GetCake(int position);
    bool IsFull();
    void SetCakePosition(int position, Cake* cake);
    void OnEndSlideLeft();
    bool SlideRight(bool animate);
    bool SlideLeft();
    void AddCake();
    void ClearBelt();
    void OnEndSlideRight();
    virtual void HandleEvent(Event* event);
    void ResetBeltAnimations();
    void AddInitialCake();
    void Cleanup();
    virtual bool ToXml(XmlNode* node);
    virtual bool FromXml(const XmlNode* node);
    bool Init(const XmlNode* node, NodeBase* parent);
    static const int TOOL_START_SLOT;

    NodeBase* container;
    NodeBase* leftContainer;
    NodeBase* mainContainer;
    NodeSprite* leftSprite;
    NodeBase* wall;
    int animationID;
    int slideCount;
    Array<NodeBase*> mainBeltSprites;
    Array<unsigned int> beltAnimations;
    Array<Cake*> cakesArray;
    unsigned int beltLocked;
    Cake* pendingCake;
};

struct Event_AnimationComplete;
struct Event_AnimationFrame;
struct Event_AnimationInt;
struct Event_Timer;

// VTABLE: PURBLEPLACE 0x01025478 IWidget@@
// VTABLE: PURBLEPLACE 0x01025470 IEventListener@@
class Tool : public IWidget, public IEventListener
{
  public:
    Tool();
    virtual ~Tool();
    virtual bool Init(const XmlNode* node, NodeBase* parent);
    virtual void ResetToolAnimation() = 0;
    virtual void PlayAddToolAnimation(int value) = 0;
    virtual void PlayRemoveToolAnimation(int value);
    virtual void FinishAddTool();
    virtual void FinishRemoveTool();
    virtual void OnAnimationFrame(Event_AnimationFrame* event);
    virtual void OnAnimationComplete(Event_AnimationComplete* event);
    virtual void OnAnimationInt(Event_AnimationInt* event);
    virtual void OnTimer(Event_Timer* event);
    virtual void HandleEvent(Event* event);
    void Cleanup();
    void SetBeltPosition(int position);
    void ResetTool();
    virtual void SetXPos(int x);
    virtual void SetYPos(int y);
    virtual int GetXPos();
    virtual int GetYPos();
    void PlayHighlightAnimation();
    void StopHighlightAnimation();
    void UseTool(int type);
    void CompleteTool();
    Cake* GetCakeUnderTool();
    void SetAccessibility(bool accessible);

    NodeBase* node;
    NodeBase* machine;
    int station;
    int beltPosition;
    bool busy;
    enum Phase
    {
        Idle,
        Adding,
        Removing,
        Replacing
    };
    Phase phase;
    NodeBase* auxiliaryNode;
    int previousType;
    int selectedType;
    unsigned int shakeAnimation;
    Array<class ButtonTool*> buttons;
    NodeSprite* highlight;
    int highlightAnimation;

    friend class FaceFeatureSprite;

  protected:
    void OnAnimEnd(void* event);
};

// VTABLE: PURBLEPLACE 0x01025260
class Stage : public IEventListener
{
  public:
    Stage();
    virtual ~Stage();

  public:
    void PlayAnimation(NodeSprite* sprite, unsigned int animation);
    virtual void Update(float deltaTime);
    virtual void HandleEvent(Event* event);
    void OnIntroAnimComplete();
    void PlayIntroAnim();
    void Cleanup();
    bool SetTemplate(const XmlNode* node);
    bool Init(const XmlNode* node, NodeBase* parent);
    bool GetSprites(const XmlNode* node, const wchar_t* path, NodeBase* parent, NodeSprite** sprites,
                    unsigned int count);
    unsigned int GetAnimation(const XmlNode* node, const wchar_t* path);
    bool GetAnimations(const XmlNode* node, const wchar_t* path, unsigned int* animations, unsigned int count);

    NodeBase* container;
    NodeBase* figure;
    NodeSprite* head;
    NodeSprite* body;
    NodeSprite* twinkles[3];
    unsigned int inflate;
    unsigned int headAnimation;
    unsigned int bodyAnimation;
    unsigned int twinkleAnimations[3];
    unsigned int animationCount;
};

class HistorySlotWidget
{
  public:
    HistorySlotWidget();
    __declspec(noinline) ~HistorySlotWidget();
    void Cleanup();
    bool Init(const XmlNode* node, NodeBase* parent);
    void SetContentsVisible(bool visible);
    bool SetFaceTemplate(const XmlNode* node);

    NodeBase* node00;
    NodeBase* node04;
    NodeBase* first;
    NodeBase* second;
    Face* face;
};

// VTABLE: PURBLEPLACE 0x0101fb04 SerializableData@@
// VTABLE: PURBLEPLACE 0x0101fb0c IEventListener@@
class HistoryWindow : public IEventListener, public SerializableData
{
  public:
    HistoryWindow();
    ~HistoryWindow();
    unsigned int HasMadeGuess(int* const colors);
    void AddEntry(unsigned int exactMatches, unsigned int colorMatches, int* const colors);
    void SlideLeft();
    void SlideRight();
    void UpdateSlots();
    bool Init(const XmlNode* node, NodeBase* parent);
    void ClearHistory();
    void SetGhosted(NodeButton* button, bool ghosted);
    bool SetFaceTemplate(const XmlNode* node);
    void Cleanup();
    virtual void HandleEvent(Event* event);
    virtual bool ToXml(XmlNode* node);
    virtual bool FromXml(const XmlNode* node);

    int firstVisibleGuess;
    NodeBase* container;
    Array<XmlNode*> slots;
    Array<XmlNode*> guesses;
    NodeButton* previousButton;
    NodeButton* nextButton;
};

// VTABLE: PURBLEPLACE 0x010270b8 IWidget@@
// VTABLE: PURBLEPLACE 0x010270b0 IEventListener@@
class ToolIcing : public Tool
{
  public:
    ToolIcing();
    virtual ~ToolIcing();
    virtual void PlayActionAnimation(int value);
    virtual void PlayAddToolAnimation(int value);
    void PlayRotateAnimation(int value);
    virtual void OnAnimationComplete(Event_AnimationComplete* event);
    virtual void OnAnimationInt(Event_AnimationInt* event);
    virtual void ResetToolAnimation();
    virtual bool Init(const XmlNode* node, NodeBase* parent);

    NodeSprite* actionSprite;
    NodeSprite* streamSprite;
    NodeSprite* splatSprite;
    int splatY;
    Array<unsigned int> frames;
    unsigned int streamAnimation;
    unsigned int splatAnimation;
};

// VTABLE: PURBLEPLACE 0x01026f60 IEventListener@@
// VTABLE: PURBLEPLACE 0x01026f68 IWidget@@
class ToolFinalTouch : public Tool
{
  public:
    ToolFinalTouch();
    virtual ~ToolFinalTouch();
    virtual void PlayAddToolAnimation(int value);
    virtual void PlayActionAnimation(int value);
    virtual void PlayBaseAnimation(int value);
    virtual void OnAnimationInt(Event_AnimationInt* event);
    virtual void OnAnimationComplete(Event_AnimationComplete* event);
    virtual void ResetToolAnimation();
    virtual bool Init(const XmlNode* node, NodeBase* parent);

    NodeSprite* actionSprite;
    NodeSprite* baseSprite;
    Array<unsigned int> frames1;
    Array<unsigned int> frames2;
    int actionX;
    int actionY;
};

// VTABLE: PURBLEPLACE 0x010259a0 IWidget@@
// VTABLE: PURBLEPLACE 0x01025998 IEventListener@@
class ToolBatter : public Tool
{
  public:
    ToolBatter();
    virtual ~ToolBatter();
    void Cleanup();
    virtual void FinishRemoveTool();
    void PositionFallingAnim(bool animate);
    void PositionFillSprite(bool animate);
    virtual void PlayAddToolAnimation(int value);
    virtual void PlayRemoveToolAnimation(int value);
    virtual void OnAnimationInt(Event_AnimationInt* event);
    virtual void OnAnimationComplete(Event_AnimationComplete* event);
    virtual void ResetToolAnimation();
    virtual bool Init(const XmlNode* node, NodeBase* parent);

    int pendingType;
    NodeSprite* actionSprite;
    Array<unsigned int> frames;
    NodeSprite* fallingSprite;
    unsigned int fallingAnimation;
    NodeSprite* fillSprites[3];
    unsigned int fillAnims[3];
    NodeSprite* activeFillSprite;
    unsigned int activeFillAnimation;
    int fallingBaseY;
};

// VTABLE: PURBLEPLACE 0x010266d4 IEventListener@@
// VTABLE: PURBLEPLACE 0x010266e0 IWidget@@
class ToolFilling : public Tool
{
  public:
    ToolFilling();
    virtual ~ToolFilling();
    virtual void OnAnimationInt(Event_AnimationInt* event);
    virtual void OnAnimationComplete(Event_AnimationComplete* event);
    virtual void PlayAddToolAnimation(int value);
    virtual void ResetToolAnimation();
    virtual bool Init(const XmlNode* node, NodeBase* parent);

    NodeSprite* baseSprite;
    NodeSprite* actionSprite;
    NodeSprite* splatSprite;
    Array<unsigned int> frames2;
    unsigned int actionAnimation;
    unsigned int splatAnimation;
};

// VTABLE: PURBLEPLACE 0x01026100 IWidget@@
// VTABLE: PURBLEPLACE 0x010260f8 IEventListener@@
class ToolDecoration : public Tool
{
  public:
    ToolDecoration();
    virtual ~ToolDecoration();
    virtual void PlayAddToolAnimation(int value);
    void Cleanup();
    virtual void OnAnimationComplete(Event_AnimationComplete* event);
    virtual void OnAnimationInt(Event_AnimationInt* event);
    virtual void OnTimer(Event_Timer* event);
    virtual void ResetToolAnimation();
    virtual bool Init(const XmlNode* node, NodeBase* parent);

    NodeSprite* actionSprite;
    NodeSprite* fallingSprite;
    unsigned int timerEvent;
    float fallStep;
    int maxY;
    Array<unsigned int> frames;
    unsigned int fallingAnimation;
};

// VTABLE: PURBLEPLACE 0x01027814 IEventListener@@
// VTABLE: PURBLEPLACE 0x01027820 IWidget@@
class ToolPan : public Tool
{
  public:
    ToolPan();
    virtual ~ToolPan();
    void Cleanup();
    virtual void FinishRemoveTool();
    virtual void PlayAddToolAnimation(int value);
    virtual void PlayRemoveToolAnimation(int value);
    virtual void OnAnimationComplete(Event_AnimationComplete* event);
    virtual void OnAnimationInt(Event_AnimationInt* event);
    virtual void OnTimer(Event_Timer* event);
    virtual void ResetToolAnimation();
    virtual bool Init(const XmlNode* node, NodeBase* parent);

    int pendingType;
    NodeSprite* dispenser;
    NodeSprite* pan;
    unsigned int timerEvent;
    float velocity;
    int startY;
    int endY;
    int releaseX;
    unsigned int dispenseAnimation;
    unsigned int panAnimation;
};

class ArcBehavior;
class PurblePlaceMovie;
class ConRoundData;
class NodeEmitter;

// VTABLE: PURBLEPLACE 0x0102dbe0
class Jar : public IEventListener
{
  public:
    Jar();
    virtual ~Jar();
    void DoFlyIntoJar(int x, int y);
    void Init(Board* board);
    bool InitUI(NodeBase* parent);
    void FreeUI();
    void CleanUpLevel();
    void Reset();
    virtual void HandleEvent(Event* event);
    void LoadMovies();
    void DoFiller();
    void InitExplosion();
    void StopExplosion();
    void Update(float deltaTime);

    NodeBase* container;
    NodeBase* arcContainer;
    NodeBase* movieContainer;
    NodeBase* fillerContainer;
    NodeSprite* base;
    PurblePlaceMovie* activeMovie;
    Array<PurblePlaceMovie*> movies;
    NodeSprite* foreground;
    Board* board;
    Array<NodeBase*> fillers;
    NodeBase* background;
    const XmlNode* points;
    ConRoundData* round;
    Array<ArcBehavior*> behaviors;
    const XmlNode* movieXml;
    unsigned int filledPoints;
    unsigned int arcFrames;
    int lidOffset;
    int exploding;
};

namespace LayerOperations
{
int __stdcall GetLayerOperation(unsigned int current, unsigned int added);
}

// VTABLE: PURBLEPLACE 0x0102190c IEventListener
// VTABLE: PURBLEPLACE 0x01021914 SerializableData
class Layer : public SerializableData, public IEventListener
{
  public:
    Layer();
    virtual ~Layer();
    virtual void HandleEvent(Event*);
    bool InitLayer(const XmlNode* description, NodeBase* parent);
    bool FromXml(const XmlNode* node);
    bool ToXml(XmlNode* node);
    void StartFadeOutAnimation();
    void SetOrientation(int orientation, unsigned int decorationType, int offsetX, int topOffset, int bottomOffset);
    void SetDecorationPosition(unsigned int type, int offsetX, int topOffset, int bottomOffset);
    void CleanupLayer();

    int station;
    int type;
    int flavor;
    int orientation;
    int height;
    int heightDelta;
    int shape;
    unsigned int fadeAnimation;
    NodeSprite* node;
};

// SYNTHETIC: PURBLEPLACE 0x01053e3f
// Layer::`scalar deleting destructor'

// VTABLE: PURBLEPLACE 0x0100ced4 SerializableData
// VTABLE: PURBLEPLACE 0x0100cedc IEventListener
class Cake : public IEventListener, public SerializableData
{
  public:
    Cake();
    virtual ~Cake();
    NodeBase* GetContainer();
    Layer* GetLayer(unsigned int index);
    Layer* GetTopLayer();
    void SetWaxPaperVisibility(bool visible);
    void SetVisible(bool visible);
    void SetXPos(int x);
    void SetYPos(int y);
    bool DeleteTopLayer();
    bool CanAddLayer(unsigned int station, unsigned int type);
    bool CanRemoveAndAddLayer(unsigned int station, unsigned int type);
    int Compare(Cake* other);
    bool ToXml(XmlNode* node);
    bool FromXml(const XmlNode* node);
    bool AddLayer(unsigned int station, unsigned int type);
    void Cleanup();
    void AnimateLeft();
    void AnimateRight();
    void AnimateDownLeft();
    void AnimateUpRight();
    void StartFadeOutAnimation();
    void SetLayerOrientation(unsigned int index, int orientation);
    bool PutLayerOnTop(int station, int layerType, int shape, int orientation);
    virtual void HandleEvent(Event* event);
    void OnAnimEnd(Event_AnimationComplete* event);
    unsigned int AttachAnimation(const wchar_t* source);
    bool Init(NodeBase* parent);

    bool orderHighlighted;
    int layerHeight;
    NodeBase* container;
    NodeBase* waxPaper;
    Array<Layer*> layerArray;
    int animationLeft;
    int animationRight;
    int animationDownLeft;
    int animationUpRight;
    int moveToTrash;
    int moveToBox;
};

// SYNTHETIC: PURBLEPLACE 0x01041c8f
// Cake::`scalar deleting destructor'

// VTABLE: PURBLEPLACE 0x0101cbd8 SerializableData@@
// VTABLE: PURBLEPLACE 0x0101cbe0 IEventListener@@
class Face : public IEventListener, public SerializableData
{
  public:
    NodeBase* GetContainer();
    NodeSprite* GetFeatureIcon(unsigned int index);
    __declspec(noinline) void SetVisibility(bool visible);
    int GetFeatureColor(unsigned int feature);
    void GetFeatureColors(int* const colors);
    void OnWinAnimationDone();
    void OverrideRandomFeature(int feature, int color);
    static void __stdcall ScaleSprite(unsigned int percent, NodeSprite* sprite);
    virtual void HandleEvent(Event* event);
    virtual bool ToXml(XmlNode* node);
    virtual bool FromXml(const XmlNode* node);
    bool SetTemplate(const XmlNode* node);
    const XmlNode* GetFeaturesNode(const XmlNode* node);
    FaceFeatureSprite* CreateFeature(const wchar_t* name, const XmlNode* node);
    bool GetFeatureName(unsigned int color, unsigned int feature, wchar_t* buffer, size_t bufferCount);
    static unsigned int FaceFeatureMultiples[5][5];
    static wchar_t FaceFeatureToName[25][32];
    void SetFeatureColors(int* const colors);
    void SetFeature(FaceFeature* feature);
    bool Compare(bool* const features, unsigned int* rightRight, unsigned int* rightWrong, Face* guess);
    void GenerateRandom(unsigned int colors, unsigned int features);
    void OnIdleAnimationDone();
    void Clear();
    void CompleteWinAnimation();
    void PlayWinAnimation();
    void Cleanup();
    void CleanupTemplate();
    void UpdateAccessibilityText();
    bool Init(const XmlNode* node, NodeBase* parent);
    Face();
    virtual ~Face();

    FaceFeatureSprite* icons[5];
    int featureColors[5];
    int randomFeatureColors[5];
    NodeBase* container;
    NodeBase* head;
    NodeBase* body;
    SortedListW<FaceFeatureSprite*> sprites;
    int scale;
    Array<FaceFeatureSprite*> featuresArray;
    unsigned int inflateAnimation;
    unsigned int winAnimationCount;
};

// VTABLE: PURBLEPLACE 0x0100e174
class CakeScreen : public IEventListener
{
  public:
    CakeScreen();
    virtual void HandleEvent(Event* event);
    virtual ~CakeScreen();
    virtual void PlayHighlightAnimation();
    Cake* GetCake();
    bool GetCakeToXml(XmlNode* node);
    void ClearScreen();
    void Cleanup();
    void SetCake(Cake* newCake, bool animate);
    bool SetCakeFromXml(const XmlNode* node);
    bool Init(const XmlNode* node, NodeBase* parent);

    int cakeX;
    int cakeY;
    NodeBase* container;
    NodeSprite* background;
    NodeSprite* display;
    Cake* cake;
    NodeSprite* glass;
    NodeBase* highlightNode;
    unsigned int highlightAnimation;
    unsigned int displayAnimation;
};

class Audio
{
  public:
    Audio();
    ~Audio();
    IDirectSound8* GetDS();
    bool Initialize();
    void Cleanup();
    void SetMasterVolume(int volume);
    void SetMusicVolume(int volume);

    int masterVolume;
    int musicVolume;
    int effectVolume;
    IDirectSound8* ds;
    int cooperativeLevel;
};

class Shelf;

// VTABLE: PURBLEPLACE 0x0101e9ec
class FeatureSet : public SerializableData
{
  public:
    FeatureSet();
    virtual ~FeatureSet()
    {
        Cleanup();
    }
    bool Init(const XmlNode* node, NodeBase* parent);
    bool IsFeatureSelected(unsigned int feature);
    bool GetDebugFeature(int feature, int& color, int& version);
    void SetDebugFeature(int feature, int color, int version);
    bool AreAllFeaturesSelected();
    bool AreNoFeaturesSelected();
    NodeButton* GetLeftMostButton();
    unsigned int GetLeftMostTabIndex();
    void Lock(bool locked);
    void SetShelfFeatureRange(unsigned int index);
    void OnFaceClicked(const wchar_t* name);
    void RandomizeFeatureVersions();
    FaceFeatureButton* GetFeatureButton(unsigned int feature, unsigned int color);
    FaceFeatureButton* GetFirstMarkedOK(unsigned int feature);
    void SetSelectedColor(unsigned int feature, unsigned int color);
    void MarkFeatureRow(unsigned int feature, unsigned int color);
    bool IsFeatureMarked(unsigned int feature, unsigned int color);
    bool Reset(unsigned int features, unsigned int colors, bool randomize);
    void MarkFeature(unsigned int feature, unsigned int color);
    void Cleanup();
    virtual bool ToXml(XmlNode* node);
    virtual bool FromXml(const XmlNode* node);
    static unsigned int SHELF_FEATURE_RANGES[3][2];

    unsigned int counts[2];
    unsigned int firstFeature;
    unsigned int lastFeature;
    NodeBase* container;
    Shelf* shelves[15];
    int featureVersions[25];
    FaceFeatureButton* buttons[125];
    FaceFeatureButton* selected[5];
    NodeBase* colorIndicators[3];
    int debugColor[5];
    int debugVersion[5];
    FaceFeatureButton* returnFocus;
};

// VTABLE: PURBLEPLACE 0x0101dbac
class FaceFeatureSprite : public IEventListener
{
  public:
    FaceFeatureSprite();
    virtual void HandleEvent(Event* event);
    virtual ~FaceFeatureSprite();
    bool HasWinAnimation();
    bool IsVisible();
    void Hide();
    void Show(bool animate);
    bool Init(const XmlNode* node, Face* face);
    void OnFramedAnimStopped(FramedAnimation* animation);
    void CompleteWinAnimation();
    unsigned int PlayWinAnimation();
    void Cleanup();

    int animation;
    NodeBase* node;
    NodeBase* icon;
    FramedAnimation* framed1;
    FramedAnimation* framed2;
    Face* face;
    wchar_t* name;
    int soundId;
};

// VTABLE: PURBLEPLACE 0x0101d7a0 SerializableData@@
// VTABLE: PURBLEPLACE 0x0101d7a8 IEventListener@@
class FaceFeatureButton : public IEventListener, public SerializableData
{
  public:
    FaceFeatureButton();
    virtual ~FaceFeatureButton();
    virtual bool Init(const XmlNode* node, NodeBase* parent);
    bool GetEnabled();
    void SetEnabled(bool value);
    void SetLocked(bool value);
    void SetGhost(bool ghost, bool animate);
    bool SetFeature(FaceFeature* feature);
    virtual void Cleanup();
    void ResetAnims();
    virtual void OnClicked();
    bool GetIsLocked();
    bool GetIsGhosted();
    __declspec(noinline) void SetCheckBoxState(int state);
    __declspec(noinline) int GetCheckBoxState();
    virtual bool FromXml(const XmlNode* node);
    virtual bool ToXml(XmlNode* node);
    virtual void HandleEvent(Event* event);

    NodeBase* node;
    FaceFeature* feature;
    NodeButton* button;
    FaceFeatureCheckBox* checkBox;
    unsigned int fadeOutAnimation;
    unsigned int fadeInAnimation;
    bool enabled;
    bool locked;
    bool ghosted;
    bool hasWinAnimation;
};

class PurblePlaceMovie
{
  public:
    PurblePlaceMovie();
    ~PurblePlaceMovie();
    bool InitFromXml(const XmlNode* movie, NodeBase* parent, bool pin);
    bool SetPlaying(bool playing);
    bool SetLooping(bool looping);
    void SetListener(IEventListener* listener);
    void Show();
    void ResetAndHide();
    unsigned int GetCurrentFrame();
    bool SetFrame(unsigned int frame);
    void CompleteMovie(bool suppressEvent);
    void ApplyFrames();
    void NotifyComplete();
    void Update(float deltaTime);

    unsigned int currentFrame;
    float position;
    unsigned int frameCount;
    bool looping;
    bool initialized;
    float speed;
    IEventListener* listener;
    Array<PPMovieInstance*> instances;
    bool playing;
};

struct PPMovieFrame
{
    enum Property
    {
        X = 1,
        Y = 2,
        XScale = 4,
        YScale = 8,
        Rotation = 16,
        Alpha = 32
    };
    unsigned int flags;
    unsigned int id;
    int x;
    int y;
    int xScale;
    int yScale;
    float rotation;
    int alpha;
};

class PPMovieInstance
{
  public:
    PPMovieInstance();
    ~PPMovieInstance();
    bool InitFromXml(const XmlNode* instance, NodeSprite* sprite);
    bool IsFrameActive(unsigned int id);
    void UpdateFrame(unsigned int frame);

    PPMovieFrame* FrameAt(unsigned int index) const
    {
        return reinterpret_cast<PPMovieFrame*>(frames.data[index]);
    }

    Array<XmlNode*> frames;
    NodeSprite* node;
};

class NodeEmitter;

// VTABLE: PURBLEPLACE 0x01033bc4
class Particle
{
  public:
    explicit Particle(NodeEmitter* owner);
    virtual ~Particle() {}
    void reset(float x, float y, float vx, float vy, float life, float width, float height);
    void start();
    void stop();
    void update(float deltaTime);
    void getQuad(int baseX, int baseY, int* out);

    float lifetime, remaining;
    NodeEmitter* emitter;
    bool stopped;
    float x, y;
    float velocityX, velocityY;
    float originX, originY;
    int alpha;
    float width, height;
    float rotation;
};

// VTABLE: PURBLEPLACE 0x010331c0
class NodeEmitter : public NodeSprite
{
  public:
    enum EmitterState
    {
        Draining,
        Running,
        Finished,
        Stopped
    };
    NodeEmitter();
    virtual void Update(float deltaTime);
    virtual NodeBase* HitTest(int x, int y, bool includeHidden);
    virtual void Render(unsigned int layer);
    virtual void onEnter(EmitterState state);
    virtual EmitterState onRun(EmitterState state, float deltaTime);
    void setState(EmitterState next);
    bool doRunning(float deltaTime);

  protected:
    friend class NodeBase;
    virtual ~NodeEmitter();
    virtual bool Load(const XmlNode* node);

  public:
    Particle* findDeadParticle();
    Particle* spawnParticle();
    int getParticleCreateCount(float rate);

    Array<Particle*> active;
    Array<Particle*> recycled;
    const XmlNode* config;
    float elapsed, lastSpawn;
    void(__stdcall* acceleration)(NodeEmitter*, float, float, float, float, float*, float*);
    void(__stdcall* move)(NodeEmitter*, float, float*, float*);
    void(__stdcall* onCreate)(NodeEmitter*);
    void(__stdcall* fade)(NodeEmitter*, int*);
    Particle* current;
    char hitTestEnabled;
    bool localOrigin;
    EmitterState state;
    void(__stdcall* onUpdate)(float, NodeEmitter*);
};

void __stdcall ParticleUpdate(float deltaTime, NodeEmitter* emitter);
void __stdcall ParticleStarUpdate(float deltaTime, NodeEmitter* emitter);
void __stdcall ParticleStarCreation(NodeEmitter* emitter);
void __stdcall ParticlePaperCreation(NodeEmitter* emitter);

class Sparks
{
  public:
    Sparks(int endX, int endY, int startX, int startY, Card* target, bool enhancedEffect);
    ~Sparks();
    bool Update();

    bool enhanced;
    int startX, startY;
    int endX, endY;
    int controlX, controlY;
    Card* target;
    int frame;
    NodeBase* root;
    NodeEmitter* white;
    NodeEmitter* gold;
};

class Shelf
{
  public:
    Shelf();
    ~Shelf();
    void Cleanup();
    void SetVisible(bool visible);
    void Arrange();
    bool BindFeatures(SortedListW<void*>* widgets);
    bool Init(const XmlNode* node, NodeBase* parent);

    NodeSprite* graphic;
    int itemsY;
    Array<FaceFeatureButton*> first;
    Array<int> second;
    const XmlNode* itemList;
};

class ProgressMeter
{
  public:
    ProgressMeter();
    ~ProgressMeter();
    void Init();
    bool InitUI(NodeBase* parent);
    void DisplayFinal();
    void CleanUpGame();
    void FreeUI();
    void Update();

    class ConRoundData* round;
    NodeBase* container;
    Array<XmlNode*> buttons;
    bool showingFinal;
};

// VTABLE: PURBLEPLACE 0x0100ca78
class ButtonTool : public IEventListener
{
  public:
    ButtonTool();
    virtual ~ButtonTool();
    bool Init(const XmlNode* node, NodeBase* parent);
    void Cleanup();
    virtual void HandleEvent(Event* event);

    int toolType;
    NodeBase* button;
    Tool* tool;
};

// VTABLE: PURBLEPLACE 0x0100edf0
class ColorCountWidget : public IEventListener
{
  public:
    void HideCounts();
    ColorCountWidget();
    virtual ~ColorCountWidget();
    virtual bool Init(const XmlNode* node, NodeBase* parent);
    virtual void Cleanup();
    void SetCount(unsigned int count);
    void SetCounts(unsigned int first, unsigned int second);
    void SkipAnimation();
    void UpdateCount(NodeSprite* sprite, unsigned int value, unsigned int target);
    void OnChangeAnimationDone(NodeSprite* sprite);
    void UpdateAccessibilityText();
    void Lock(bool locked);
    void OnEvent();
    virtual void HandleEvent(Event* event);

    unsigned int exactCount;
    unsigned int colorCount;
    bool animating;
    NodeBase* container;
    unsigned int simpleAnimation;
    NodeSprite* simpleSprite;
    NodeLabel* simpleLabel;
    unsigned int exactAnimation;
    unsigned int colorAnimation;
    NodeSprite* exactSprite;
    NodeSprite* colorSprite;
    NodeLabel* exactLabel;
    NodeLabel* colorLabel;
};

namespace BuildAPurbleUILoader
{
void* __stdcall LoadCustomWidget(const XmlNode* node, NodeBase* parent);
Face* __stdcall LoadPurbleFace(const XmlNode* node, NodeBase* parent);
HistorySlotWidget* __stdcall LoadHistorySlot(const XmlNode* node, NodeBase* parent);
FaceFeatureButton* __stdcall LoadFaceFeatureButton(const XmlNode* node, NodeBase* parent);
GuessButton* __stdcall LoadGuessButton(const XmlNode* node, NodeBase* parent);
ColorCountWidget* __stdcall LoadColorCountWidget(const XmlNode* node, NodeBase* parent);
Shelf* __stdcall LoadShelf(const XmlNode* node, NodeBase* parent);
Stage* __stdcall LoadStage(const XmlNode* node, NodeBase* parent);
Curtain* __stdcall LoadCurtain(const XmlNode* node, NodeBase* parent);
HistoryWindow* __stdcall LoadHistoryWindow(const XmlNode* node, NodeBase* parent);
FeatureSet* __stdcall LoadFeatureSet(const XmlNode* node, NodeBase* parent);
}

namespace ComfyCakesUILoader
{
Tool* __stdcall LoadTool(const XmlNode* node, NodeBase* parent);
ButtonTool* __stdcall LoadButtonTool(const XmlNode* node, NodeBase* parent);
ConveyorBelt* __stdcall LoadConveyorBelt(const XmlNode* node, NodeBase* parent);
CakeScreen* __stdcall LoadCakeScreen(const XmlNode* node, NodeBase* parent);
PurbleChef* __stdcall LoadPurbleChef(const XmlNode* node, NodeBase* parent);
}

namespace PurblePlaceUILoader
{
const XmlNode* __stdcall GetDescNode(const XmlNode* node);
NodeSprite* __stdcall LoadBackground(const XmlNode* node, NodeBase* parent);
NodeSprite* __stdcall LoadGraphic(const XmlNode* node, NodeBase* parent, const wchar_t* name);
void __stdcall SetNodeMaterial(const XmlNode* node, NodeBase* target);
bool __stdcall SetNodePos(const XmlNode* node, NodeBase* target);
NodeButton* __stdcall LoadButton(const XmlNode* node, NodeBase* parent);
NodeLabel* __stdcall LoadLabel(const XmlNode* node, NodeBase* parent);
bool __stdcall SetWidgetPos(const XmlNode* node, IWidget* widget);
bool __stdcall LoadWidgets(const XmlNode* node, NodeBase* parent, SortedListW<void*>* widgets,
                           void*(__stdcall* loader)(const XmlNode*, NodeBase*));
NodeButton* __stdcall BindButton(SortedListW<void*>* widgets, const wchar_t* name, IEventListener* listener);
}

class ResourceAnimation
{
  public:
    static unsigned int __stdcall Create(const wchar_t* name, unsigned int length);
    static unsigned int __stdcall Create(class AnimationDescriptor* descriptor);
};

// VTABLE: PURBLEPLACE 0x01018cc0
class Curtain : public IEventListener
{
  public:
    Curtain();
    virtual void HandleEvent(Event* event);
    virtual ~Curtain();
    void Cleanup();
    void StartOpenAnim();
    void CompleteOpenAnim();
    void Update(float deltaTime);
    void StartCloseAnimation();
    void CompleteCloseAnimation();
    void Close();
    bool SetTemplate(const XmlNode* node);
    bool Init(const XmlNode* node, NodeBase* parent);
    void StartIntroAnim(bool reversed);
    unsigned int GetAnimation(const XmlNode* parent, const wchar_t* path);
    bool GetAnimations(const XmlNode* parent, const wchar_t* path, unsigned int* animations, unsigned int count);

    enum State
    {
        Opening,
        Open,
        Closing,
        Closed
    };

    NodeBase* rootNode;
    NodeSprite* closingSprite;
    NodeBase* headContainer;
    NodeSprite* panels[3];
    unsigned int openAnimation;
    unsigned int closeAnimation;
    unsigned int introAnimation;
    unsigned int shortIntroAnimation;
    unsigned int questionAnimation;
    unsigned int questionCloseAnimation;
    unsigned int panelAnimations[3];
    unsigned int activeAnimations;
    const XmlNode* configNode;
    State state;
};

class ConRoundData;

// VTABLE: PURBLEPLACE 0x0102e0f0
class TimeBar : public IEventListener
{
  public:
    TimeBar();
    virtual ~TimeBar();
    void Init(Board* board);
    void PlayBonusAnim();
    void Updater(float deltaTime);
    void Reset();
    void UpdateBonusAnim(float deltaTime);
    void CalculateTimer();
    bool InitUI(NodeBase* parent);
    void FreeUI();
    virtual void HandleEvent(Event* event);

    ConRoundData* round;
    NodeBase* container;
    NodeBase* background;
    NodeBase* bonusContainer;
    PurblePlaceMovie* bonusMovie;
    NodeBase* glow;
    NodeBase* cover;
    unsigned int bonusFrame;
    Array<NodeBase*> greenSlices;
    Array<NodeBase*> redSlices;
    Board* board;
    unsigned int frameCount;
};

class ArcBehavior
{
  public:
    ArcBehavior();
    ~ArcBehavior();
    void Init(tagPOINT start, tagPOINT end, NodeBase* node, Jar* jar);
    void Update(float deltaTime);

    NodeEmitter* white;
    NodeEmitter* gold;
    unsigned int frame;
    Jar* jar;
    int arcHeight;
    NodeSprite* sprite;
    Array<POINT> points;
    Array<int> scales;
};

class CardBacks
{
  public:
    CardBacks();
    ~CardBacks();
    void Init(unsigned int index);
    XmlNode* root;
    wchar_t buttonPath[128];
    wchar_t imagePath[128];
    wchar_t animPath[128];
    wchar_t jarPath[128];
    wchar_t moviePath[128];
    wchar_t progPath[128];
    wchar_t desc[128];
};

// VTABLE: PURBLEPLACE 0x0101d23c
class FaceFeature
{
  public:
    enum Type
    {
        Hair,
        Eyes,
        Nose,
        Mouth,
        Accessory
    };
    FaceFeature(unsigned int featureType, unsigned int color, unsigned int version);
    virtual ~FaceFeature() {}

    int featureType;
    unsigned int color;
    int version;
};

// VTABLE: PURBLEPLACE 0x010298ec
class FaceFeatureCheckBox : public IEventListener
{
  public:
    FaceFeatureCheckBox();
    bool Init(const XmlNode* node, FaceFeatureButton* button);
    void SetHilight(bool hilight);
    virtual ~FaceFeatureCheckBox();
    void SetState(int state);
    __declspec(noinline) int GetState();
    void OnLeftClicked();
    void OnRightClicked();
    virtual void HandleEvent(Event* event);
    void Cleanup();

    FaceFeatureButton* owner;
    NodeBase* container;
    NodeBase* control;
    NodeBase* checkmark;
    NodeBase* cross;
    NodeBase* highlight;
    unsigned int highlightAnimation;
    int state;
    wchar_t name[128];
};

class PPSpriteDefinition : public Str
{
  public:
    PPSpriteDefinition(const wchar_t* name, NodeSprite* sprite);
    ~PPSpriteDefinition();

    NodeSprite* sprite;
};

class ResourceWav
{
  public:
    virtual unsigned int GetDeviceSize();
};

// VTABLE: PURBLEPLACE 0x0101f6bc
class GuessButton : public IEventListener
{
  public:
    GuessButton();
    virtual ~GuessButton();
    virtual bool Init(const XmlNode* node, NodeBase* parent);
    virtual void Cleanup();
    virtual void OnClicked();
    virtual void OnIdleTimerFired();
    virtual void OnIdleAnimationDone();
    virtual void HandleEvent(Event* event);
    void SetTimerEnabled(bool enabled);

    NodeSprite* graphic;
    NodeButton* button;
    unsigned int animation;
    unsigned int timerEvent;
    float idleDelay;
};

// VTABLE: PURBLEPLACE 0x0101dbb4
class FramedAnimation : public IEventListener
{
  public:
    FramedAnimation() throw();
    virtual void HandleEvent(Event* event);
    virtual ~FramedAnimation();
    void Show();
    void Hide();
    bool Init(const XmlNode* node, const wchar_t* name, FaceFeatureSprite* owner);
    void CompleteAnimation();
    void Cleanup();

  protected:
    bool BindTween(const XmlNode* node, const wchar_t* path, NodeSprite* sprite, unsigned int* animation);

  public:
    FaceFeatureSprite* owner;
    NodeSprite* node;
    unsigned int animation1;
    int soundId;
    unsigned int animation2;
    int counter;
};

// SYNTHETIC: PURBLEPLACE 0x01063ec2
// TimeBar::`scalar deleting destructor'
